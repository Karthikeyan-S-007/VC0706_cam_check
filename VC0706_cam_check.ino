#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_VC0706.h>

Adafruit_VC0706 cam(&Serial2);
WebServer server(80);

void sendPhoto() {
  cam.resumeVideo();
  delay(200);
  if (!cam.takePicture()) {
    server.send(500, "text/plain", "Capture failed");
    return;
  }

  uint32_t len = cam.frameLength();
  server.setContentLength(len);
  server.send(200, "image/jpeg", "");

  while (len > 0) {
    uint8_t n = len < 32 ? len : 32;
    uint8_t *buf = cam.readPicture(n);
    if (!buf) break;
    server.client().write(buf, n);
    len -= n;
  }
  cam.resumeVideo();
}

void setup() {
  Serial.begin(115200);
  Serial2.setPins(16, 17);

  if (!cam.begin(38400) && !cam.begin(115200)) {
    Serial.println("Camera not found");
    return;
  }
  cam.setImageSize(VC0706_640x480);   // was VC0706_320x240  cam.reset();          // applies the new size
  delay(1000);

  WiFi.softAP("ESP32-CAM", "12345678");
  server.on("/", sendPhoto);
  server.begin();
  Serial.println(WiFi.softAPIP());
}

void loop() {
  server.handleClient();
}