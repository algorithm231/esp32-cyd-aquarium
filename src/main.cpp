#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

// ===== 按实际接线改这 6 个引脚 =====
#define TFT_SCLK 4
#define TFT_MOSI 6
#define TFT_CS   7
#define TFT_DC   3
#define TFT_RST  10
#define TFT_BL   1

// 1.54寸 240x240 -> 240, 240
// 1.69寸 240x280 -> 240, 280
#define SCREEN_W 240
#define SCREEN_H 240

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

struct Fish {
  float x, y, vx, phase;
  int size;
  uint16_t color;
  bool dir;
};

Fish fishes[8];
float bubbles[12];

void setupFish() {
  uint16_t colors[] = {
    ST77XX_CYAN, ST77XX_YELLOW, ST77XX_ORANGE,
    ST77XX_MAGENTA, ST77XX_GREEN, ST77XX_WHITE,
    ST77XX_BLUE, ST77XX_RED
  };

  int shortSide = (SCREEN_W < SCREEN_H) ? SCREEN_W : SCREEN_H;

  for (int i = 0; i < 8; i++) {
    fishes[i].x = random(20, SCREEN_W - 20);
    fishes[i].y = random(25, SCREEN_H - 25);
    fishes[i].vx = random(4, 15) / 10.0f;
    fishes[i].phase = random(0, 628) / 100.0f;
    fishes[i].size = random(shortSide / 24, shortSide / 14);
    fishes[i].color = colors[i];
    fishes[i].dir = random(0, 2);
  }

  for (int i = 0; i < 12; i++) {
    bubbles[i] = random(0, SCREEN_H);
  }
}

void drawFish(const Fish &f) {
  int x = (int)f.x;
  int y = (int)f.y + (int)(sinf(f.phase) * 2.0f);
  int s = f.size;

  tft.fillRoundRect(x - s, y - s / 2, s * 2, s, s / 2, f.color);

  if (f.dir) {
    tft.fillTriangle(x - s, y,
                     x - s - s / 2, y - s / 2,
                     x - s - s / 2, y + s / 2, f.color);
    tft.fillCircle(x + s / 2, y - s / 6, 1, ST77XX_BLACK);
  } else {
    tft.fillTriangle(x + s, y,
                     x + s + s / 2, y - s / 2,
                     x + s + s / 2, y + s / 2, f.color);
    tft.fillCircle(x - s / 2, y - s / 6, 1, ST77XX_BLACK);
  }
}

void updateFish() {
  for (int i = 0; i < 8; i++) {
    if (fishes[i].dir) fishes[i].x -= fishes[i].vx;
    else fishes[i].x += fishes[i].vx;

    fishes[i].phase += 0.18f;

    if (fishes[i].x < -25) {
      fishes[i].x = SCREEN_W + 25;
      fishes[i].y = random(25, SCREEN_H - 25);
    }
    if (fishes[i].x > SCREEN_W + 25) {
      fishes[i].x = -25;
      fishes[i].y = random(25, SCREEN_H - 25);
    }
  }

  for (int i = 0; i < 12; i++) {
    bubbles[i] -= 0.8f;
    if (bubbles[i] < 0) bubbles[i] = SCREEN_H;
  }
}

void drawBubbles() {
  for (int i = 0; i < 12; i++) {
    int bx = 15 + (i * 19) % (SCREEN_W - 30);
    int by = (int)bubbles[i];
    tft.drawCircle(bx, by, 2, ST77XX_BLUE);
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);

  tft.init(SCREEN_W, SCREEN_H);
  tft.setRotation(2);   // 画面倒/镜像就改 0 或 2
  tft.fillScreen(ST77XX_BLACK);

  randomSeed(analogRead(0));
  setupFish();
}

void loop() {
  static uint32_t last = 0;
  if (millis() - last < 33) return;
  last = millis();

  tft.fillScreen(ST77XX_BLACK);

  drawBubbles();

  for (int i = 0; i < 8; i++) {
    drawFish(fishes[i]);
  }

  updateFish();
}
