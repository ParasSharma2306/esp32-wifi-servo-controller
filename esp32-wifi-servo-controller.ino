#include <WiFi.h>
#include <ESP32Servo.h>

const char* ssid = "ESP32";
const char* password = "12345678";

Servo myServo;
int servoPin = 18;
int currentAngle = 90;

WiFiServer server(80);

void setup() {
  Serial.begin(115200);

  myServo.attach(servoPin);
  myServo.write(currentAngle);

  // Start Access Point
  WiFi.softAP(ssid, password);

  Serial.println("Access Point Started");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP()); // usually 192.168.4.1

  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  String request = client.readStringUntil('\r');
  client.flush();

  // Extract angle
  if (request.indexOf("/?angle=") != -1) {
    int start = request.indexOf("=") + 1;
    int end = request.indexOf(" ", start);
    String angleStr = request.substring(start, end);
    int angle = angleStr.toInt();

    angle = constrain(angle, 0, 180);

    // Smooth movement (important for no external power)
    while (currentAngle != angle) {
      if (currentAngle < angle) currentAngle++;
      else currentAngle--;

      myServo.write(currentAngle);
      delay(10);
    }
  }

  // Web UI
  client.println("HTTP/1.1 200 OK");
  client.println("Content-type:text/html");
  client.println();

  client.println("<!DOCTYPE html><html>");
  client.println("<head><meta name='viewport' content='width=device-width, initial-scale=1'>");
  client.println("<style>body{text-align:center;font-family:sans-serif;} input{width:80%;}</style>");
  client.println("</head><body>");

  client.println("<h2>ESP32 Servo Control</h2>");
  client.println("<input type='range' min='0' max='180' value='90' id='slider' onchange='update(this.value)'>");
  client.println("<p>Angle: <span id='val'>90</span></p>");

  client.println("<script>");
  client.println("function update(val){");
  client.println("document.getElementById('val').innerText = val;");
  client.println("fetch('/?angle=' + val);");
  client.println("}");
  client.println("</script>");

  client.println("</body></html>");

  client.stop();
}
