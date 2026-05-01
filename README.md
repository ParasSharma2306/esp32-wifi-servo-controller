# ESP32 Servo Controller

A simple ESP32 Wi-Fi servo controller built with an `SG90` micro servo and a browser-based slider.

The ESP32 creates its own Wi-Fi network, serves a small web page, and lets you move the servo from `0` to `180` degrees from a phone, tablet, or computer. No router or internet connection is required.

## Features

- Controls an `SG90` servo from a web browser
- Creates a standalone ESP32 Wi-Fi access point
- Serves a simple slider UI from the ESP32
- Moves the servo smoothly one degree at a time
- Limits servo commands to `0-180` degrees
- Beginner-friendly Arduino code

## Demo Build

The base version of this project uses:

- an ESP32 development board
- an `SG90` micro servo
- jumper wires
- USB power for the ESP32

For my test build, I powered the `SG90` from the ESP32 `5V` pin. This worked for quick testing, but it is not recommended for a permanent or loaded setup.

The ESP32 creates a Wi-Fi network named:

`ESP32`

The password is:

`12345678`

After connecting to that network, open:

`http://192.168.4.1`

## Parts Required

### Core Build

- 1 x ESP32 development board
- 1 x `SG90` micro servo
- jumper wires
- breadboard or temporary wiring setup
- USB cable for uploading code

### Optional External Servo Power Build

- 1 x regulated `5V` power supply
- jumper wires
- optional switch
- optional `470uF-1000uF` capacitor across servo power

The `SG90` may work from the ESP32 `5V` pin during light testing, which is what I used for this build. A separate regulated `5V` servo supply is still recommended for a safer and more reliable setup.

## Wiring

### SG90 to ESP32

- `SG90` orange/yellow signal wire -> GPIO `18`
- `SG90` red VCC wire -> ESP32 `5V` for quick testing only
- `SG90` brown GND wire -> `GND`

### With External Servo Power

- external `5V` positive -> `SG90` red VCC wire
- external `GND` -> `SG90` brown GND wire
- ESP32 `GND` -> external power supply `GND`
- ESP32 GPIO `18` -> `SG90` orange/yellow signal wire

All grounds must be common, or the servo signal will not have a shared reference.

## Software Requirements

Install this library from the Arduino IDE Library Manager:

- `ESP32Servo`

The sketch also uses `WiFi.h`, which comes with ESP32 board support for Arduino IDE.

## Project Files

- [`esp32-wifi-servo-controller.ino`](./esp32-wifi-servo-controller.ino) - main Arduino sketch
- [`README.md`](./README.md) - project documentation
- [`LICENSE`](./LICENSE) - MIT license

## Technical Details

- Board: ESP32 development board
- Servo: `SG90` micro servo
- Servo control pin: GPIO `18`
- Initial angle: `90`
- Angle range: `0-180`
- Wi-Fi mode: soft access point
- Wi-Fi name: `ESP32`
- Wi-Fi password: `12345678`
- Web server port: `80`
- Default ESP32 AP address: `192.168.4.1`
- Serial Monitor baud rate: `115200`

The `SG90` usually runs at `4.8V-6V` and uses a standard hobby servo PWM signal. The `ESP32Servo` library handles the PWM output.

## How the Code Works

The sketch has four main parts:

### 1. Wi-Fi Access Point

The ESP32 starts its own Wi-Fi network:

`WiFi.softAP(ssid, password);`

For ESP32 soft access point mode, the IP address is usually:

`192.168.4.1`

### 2. Web Control Page

The ESP32 runs a small web server on port `80` and sends a basic HTML page with a slider.

The slider range is:

- minimum: `0`
- maximum: `180`

### 3. Servo Angle Request

When the slider changes, the browser sends a request like:

`/?angle=90`

The code extracts the angle, converts it to a number, and constrains it:

`angle = constrain(angle, 0, 180);`

### 4. Smooth Servo Movement

Instead of jumping instantly, the servo moves one degree at a time with a short delay.

This makes the movement smoother and helps reduce sudden power spikes.

## How to Build

### 1. Assemble the Circuit

Connect the ESP32 and `SG90` using the wiring above.

For the simplest test version, I used the ESP32 `5V` pin to power the `SG90`. This is okay for a quick no-load test, but it is not recommended for continuous use. If the servo behaves badly, or if you attach any load, move the servo to a separate `5V` supply.

### 2. Install the Library

In Arduino IDE:

1. Open Library Manager.
2. Install `ESP32Servo`.

### 3. Open the Sketch

Open:

[`esp32-wifi-servo-controller.ino`](./esp32-wifi-servo-controller.ino)

### 4. Select Your Board and Port

In Arduino IDE, choose the correct:

- `Board`
- `Port`

### 5. Upload the Code

1. Click `Verify`.
2. Click `Upload`.
3. Open Serial Monitor at `115200` baud.

## How to Use

1. Power the ESP32.
2. Connect your phone or computer to the `ESP32` Wi-Fi network.
3. Enter password `12345678`.
4. Open `http://192.168.4.1`.
5. Move the slider to control the `SG90`.

## SG90 Notes and Warnings

- Do not power the `SG90` from the ESP32 `3.3V` pin.
- Do not power the servo from a GPIO pin.
- Powering the `SG90` from the ESP32 `5V` pin is only suitable for quick light testing.
- Use a separate `5V` supply if the ESP32 resets or the servo jitters.
- Keep ESP32 `GND` and external servo power `GND` connected together.
- Some `SG90` clones may not safely reach the full `0-180` range.
- Avoid forcing the servo into its mechanical end stops.
- Start at `90` degrees before attaching the servo horn.
- Check polarity before powering the servo.

## Troubleshooting

### Page Does Not Open

- Make sure you are connected to the `ESP32` Wi-Fi network.
- Open `http://192.168.4.1` manually.
- Check Serial Monitor for the ESP32 IP address.
- Press the ESP32 reset button and try again.

### Servo Does Not Move

- Check the signal wire is connected to GPIO `18`.
- Check `VCC` and `GND`.
- Make sure all grounds are common.
- Confirm the sketch uploaded successfully.

### ESP32 Resets or Servo Jitters

- Use a separate `5V` power supply for the `SG90`.
- Keep wires short.
- Remove heavy load from the servo.
- Make sure the servo is not stuck against a physical stop.

## Possible Improvements

- add preset angle buttons
- update the angle live while dragging the slider
- remember the last angle after page refresh
- use a stronger custom Wi-Fi password
- add a nicer mobile-friendly web UI
- limit the angle range if your `SG90` hits its end stops

## Contact

- Website: [parassharma.com](https://parassharma.com)
- Instagram: [@paras.shx](https://instagram.com/paras.shx)
- Email: [hello@parassharma.com](mailto:hello@parassharma.com)

## License

This project is licensed under the MIT License. See [`LICENSE`](./LICENSE).
