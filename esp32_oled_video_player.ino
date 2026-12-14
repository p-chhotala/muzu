// ESP32 + SSD1306 (128x64 I2C) + microSD video player. Untested on hardware.
// Plays /video.bin (raw 1-bit frames, 1024 bytes each, 10 fps).
// If /video.bin is missing, it creates a short demo animation first.
// Wiring: OLED SDA 21, SCL 22 | SD CS 5, MOSI 23, MISO 19, SCK 18
// Libraries: Adafruit SSD1306, Adafruit GFX Library
#include <SPI.h>
#include <SD.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int SD_CS = 5;
const uint32_t FRAME_MS = 100;   // 10 fps

Adafruit_SSD1306 display(128, 64, &Wire, -1);
GFXcanvas1 canvas(128, 64);
File video;

void fail(const char *msg) {
  Serial.println(msg);
  while (true) delay(1000);
}

void makeDemo() {
  File f = SD.open("/video.bin", FILE_WRITE);
  if (!f) fail("Cannot create video.bin");
  int x = 20, y = 20, dx = 7, dy = 5;

  for (int i = 0; i < 50; i++) {
    canvas.fillScreen(0);
    canvas.drawRect(0, 0, 128, 64, 1);
    canvas.fillCircle(x, y, 8, 1);
    canvas.fillCircle(x - 2, y - 3, 2, 0);
    canvas.fillRect(4, 57, 119 * (i + 1) / 50, 3, 1);
    f.write(canvas.getBuffer(), 1024);

    x += dx;
    y += dy;
    if (x < 10 || x > 117) { dx = -dx; x += 2 * dx; }
    if (y < 10 || y > 46)  { dy = -dy; y += 2 * dy; }
  }
  f.close();
}

void setup() {
  Serial.begin(115200);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) fail("OLED failed");
  if (!SD.begin(SD_CS)) fail("SD failed");
  if (!SD.exists("/video.bin")) makeDemo();
  video = SD.open("/video.bin");
  if (!video || video.size() < 1024) fail("video.bin missing or too small");
}

void loop() {
  static uint8_t frame[1024];
  uint32_t start = millis();

  if (video.read(frame, sizeof(frame)) != sizeof(frame)) {
    video.seek(0);   // loop
    return;
  }
  display.clearDisplay();
  display.drawBitmap(0, 0, frame, 128, 64, SSD1306_WHITE);
  display.display();
  while (millis() - start < FRAME_MS) delay(1);
}
