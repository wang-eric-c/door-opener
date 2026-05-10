# door-opener

An ESP32-based door opener that exposes a Wi-Fi access point with a captive-portal landing page. Entering the daily code unlocks the door by driving a servo. Written for the Arduino IDE with FreeRTOS task structure.

## How it works

The ESP32 boots into AP mode (no internet required) and serves a small web page over HTTP. A DNS server is also run so that any hostname resolves back to the device, producing a captive-portal redirect on most phones the moment they connect. Submitting the correct code on the page posts to the server, which queues a request to the servo task to actuate the door.

Three FreeRTOS tasks run concurrently:

- **`networkTask`** — runs the `WebServer` (HTTP request handling, page rendering, code verification)
- **`dnsTask`** — runs the captive-portal DNS server
- **`servoTask`** — consumes a queue of commands and drives the servo to the open/close angle

Synchronization uses a mutex (`doorMutex`) for shared door state and a 5-deep queue (`servoQueue`) to pass actuation commands from the HTTP handler to the servo task.

## Hardware

- ESP32 dev board (Arduino-IDE-compatible)
- Standard hobby servo on `SERVO_PIN` (default GPIO 18)
- 5 V supply for the servo (do not power from the ESP32 3.3 V rail)

## File layout

| File                | Description                                              |
|---------------------|----------------------------------------------------------|
| `main.ino`          | Setup: creates mutex/queue and starts the three tasks    |
| `config.h`          | Wi-Fi SSID/password, daily code, servo pin, PWM endpoints, HTTP port |
| `wifi_ap.cpp / .h`  | AP bring-up, HTTP routes, DNS captive-portal task        |
| `servo_control.cpp / .h` | Servo task — consumes `servoQueue` and drives the servo |
| `shared.cpp / .h`   | Globals shared across tasks (`doorMutex`, `servoQueue`)  |

## Configuration

Edit `config.h` before flashing:

```c
#define WIFI_SSID      "Servo Servo"
#define WIFI_PASSWORD  "Ian Shmian"
#define DAILY_CODE     "Sova"
#define SERVO_PIN      18
#define LOWEST_MICRO   500    // servo pulse for 0°
#define HIGHEST_MICRO  2500   // servo pulse for 270°
#define HTTP_PORT      80
```

The servo here is a 270° unit with the calibration: 0°→500 µs, 90°→1166 µs, 180°→1833 µs, 270°→2500 µs.

## Build

1. Install the **ESP32** board package in the Arduino IDE.
2. Install the **ESP32Servo** library.
3. Open `main.ino`, select an ESP32 board, and upload.

## Usage

1. On a phone or laptop, connect to the Wi-Fi network defined by `WIFI_SSID` / `WIFI_PASSWORD`.
2. The captive-portal page should appear automatically; if not, browse to any URL.
3. Enter the daily code to actuate the door.
