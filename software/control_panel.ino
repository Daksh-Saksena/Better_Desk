#include <SPI.h>
#include <U8g2lib.h>
#include <Adafruit_TSC2046.h>

U8G2_ST7920_128X64_1_SW_SPI lcd(
  U8G2_R0, 7, 8, 9, 6
);

#define TCS 10
Adafruit_TSC2046 ts;

const int RES = 400;
const unsigned long PING = 1000;
const unsigned long TIMEOUT = 3500;

bool fx = false;
bool fy = true;

bool con = false;
bool oldCon = false;
bool pressed = false;

unsigned long lp = 0;
unsigned long lr = 0;

void draw() {
  lcd.firstPage();

  do {
    lcd.drawFrame(0, 0, 128, 64);
    lcd.drawLine(64, 0, 64, 63);
    lcd.drawLine(0, 32, 127, 32);

    lcd.setFont(u8g2_font_8x13B_tf);
    lcd.drawStr(12, 21, "START");
    lcd.drawStr(76, 21, "STOP");
    lcd.drawStr(12, 53, "HOME");

    lcd.setFont(u8g2_font_5x8_tf);
    lcd.drawStr(70, 43, "CONNECTION");

    if (con) {
      lcd.drawStr(70, 56, "CONNECTED");
    } else {
      lcd.drawStr(70, 56, "OFFLINE");
    }

  } while (lcd.nextPage());
}

void touchCheck() {
  if (!ts.isTouched()) {
    pressed = false;
    return;
  }

  if (pressed) return;

  pressed = true;

  TSPoint p = ts.getPoint();

  float x = p.xPercent();
  float y = p.yPercent();

  if (fx) x = 100 - x;
  if (fy) y = 100 - y;

  if (x < 50 && y < 50) {
    Serial.println("START");
  }
  else if (x >= 50 && y < 50) {
    Serial.println("STOP");
  }
  else if (x < 50 && y >= 50) {
    Serial.println("HOME");
  }
}

void conCheck() {
  if (millis() - lp >= PING) {
    Serial.println("PING");
    lp = millis();
  }

    if (msg == "PONG") {
      lr = millis();
    }
  }

  con = (lr != 0 && millis() - lr < TIMEOUT);

  if (con != oldCon) {
    draw();
    oldCon = con;
  }
}

void setup() {
  Serial.begin(115200);

  lcd.begin();

  SPI.begin();
  ts.begin(TCS, &SPI, RES);

  draw();
}

void loop() {
  touchCheck();
  conCheck();
}
