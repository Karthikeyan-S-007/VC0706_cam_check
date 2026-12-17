# ESP32 + VC0706 Wi-Fi Camera Server

A simple camera interface using the **Adafruit VC0706 camera module** and an **ESP32 development board**. The ESP32 communicates with the camera over UART, captures JPEG images, and hosts a lightweight HTTP web server through its Wi-Fi Access Point.

Users can connect to the ESP32's Wi-Fi network and view a captured image directly in a web browser without requiring an external router or internet connection.

## Features

- VC0706 camera communication through UART (Serial2).
- Camera initialization with baud-rate fallback.
- JPEG image capture at 640 × 480 resolution.
- ESP32 operates as a standalone Wi-Fi Access Point.
- Built-in HTTP server on port 80.
- Captured JPEG image delivered directly to a browser.
- No internet connection required.

## Hardware Requirements

| Component | Description |
|---|---|
| ESP32 | ESP32 development board |
| Camera | VC0706 Serial JPEG Camera |
| Connecting wires | Jumper wires |
| USB cable | Programming and power |

## Hardware Connections

### VC0706 to ESP32

| VC0706 Camera | ESP32 |
|---|---|
| TX | GPIO 16 (RX2) |
| RX | GPIO 17 (TX2) |
| GND | GND |
| VCC | Compatible regulated supply as specified by the camera board |

**Important:** Verify the camera board's operating voltage and UART logic levels before connecting it. Do not assume every VC0706 breakout accepts 5V or 3.3V on every pin.

## Software Requirements

- Arduino IDE
- ESP32 board package
- Adafruit VC0706 library
- ESP32 Arduino WiFi library
- ESP32 Arduino WebServer library

### Required Libraries

```cpp
#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_VC0706.h>
```

Install the Adafruit VC0706 library through:

Arduino IDE → Library Manager → Search for `Adafruit VC0706` → Install.

The WiFi and WebServer libraries are provided by the ESP32 Arduino core.

## Configuration

### Camera Settings

| Parameter | Value |
|---|---|
| Communication | UART |
| Interface | Serial2 |
| RX Pin | GPIO 16 |
| TX Pin | GPIO 17 |
| Primary baud rate | 38400 |
| Fallback baud rate | 115200 |
| Image format | JPEG |
| Resolution | 640 × 480 |

### Wi-Fi Access Point

| Parameter | Value |
|---|---|
| Network name | ESP32-CAM |
| Password | 12345678 |
| IP Address | 192.168.4.1 |
| HTTP Port | 80 |

## How It Works

1. The ESP32 initializes Serial communication for debugging.
2. Serial2 is configured using GPIO 16 and GPIO 17.
3. The VC0706 camera is initialized at 38400 baud.
4. If initialization fails, the code attempts 115200 baud.
5. The camera image resolution is configured to 640 × 480.
6. The ESP32 creates a Wi-Fi Access Point.
7. An HTTP server starts listening on port 80.
8. When a browser accesses the ESP32 IP address, the server executes the image capture function.
9. The camera captures a JPEG image.
10. The ESP32 reads and transmits the image data to the connected client in small chunks.
11. The browser displays the received JPEG image.

## How to Use

### 1. Upload the Code

- Connect the ESP32 to your computer.
- Open the `.ino` file in Arduino IDE.
- Select the correct ESP32 board and COM port.
- Compile and upload the sketch.

### 2. Open Serial Monitor

Set the baud rate to:

`115200`

After successful initialization, the ESP32 prints its Wi-Fi Access Point IP address.

### 3. Connect to Wi-Fi

Using a smartphone or laptop:

- Wi-Fi SSID: `ESP32-CAM`
- Password: `12345678`

### 4. View the Camera Image

Open a browser and enter:

`http://192.168.4.1/`

The ESP32 triggers a camera capture and sends the resulting JPEG image to the browser.

## Important Notes

- The camera must be properly powered for reliable operation.
- Ensure UART TX and RX connections are crossed correctly.
- The ESP32 and camera must share a common ground.
- The current implementation captures a new image when the root URL is requested.
- This is a snapshot-based web server, not a continuous live video streaming server.
- The current image transfer uses 32-byte chunks.
- The current Wi-Fi password is intended for testing and should be changed before deployment.

## Limitations

- No continuous video streaming.
- No image storage on an SD card.
- No authentication beyond the Wi-Fi password.
- No image processing or computer vision.
- Camera capture and transfer are handled synchronously.

## Project Structure

```text
VC0706_cam_check/
│
├── VC0706_cam_check.ino
└── README.md
```

## Future Improvements

- Increase JPEG transfer chunk size.
- Add image download functionality.
- Add a webpage with a capture button.
- Implement automatic image refresh.
- Add SD card image storage.
- Improve error handling and connection management.

## Project Summary

This project demonstrates the integration of a serial JPEG camera module with an ESP32-based Wi-Fi web server. It provides a simple standalone wireless image capture system that can be accessed from a smartphone or computer without an internet connection.

**Platform:** ESP32  
**Camera:** VC0706  
**Communication:** UART  
**Wireless Interface:** Wi-Fi Access Point  
**Application:** Wireless JPEG Image Capture
