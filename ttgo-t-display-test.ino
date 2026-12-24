// Kod powstal przy pomocy AI (Muse); testy na sprzecie i decyzje projektowe: FlyLokietek.
//
// Test klasycznej plytki TTGO/LilyGO T-Display (ESP32 + ST7789 135x240).
// Sprawdza wyswietlacz, podswietlenie i oba przyciski.
// Przyciski: GPIO0 (BOOT) oraz GPIO35, oba aktywne w stanie LOW.
//
// Do kompilacji w Arduino IDE potrzebna jest biblioteka TFT_eSPI
// z wybrana konfiguracja User_Setups/Setup25_TTGO_T_Display.h.
// Gotowy plik .bin mozna wgrac web flasherem jako merged binary pod 0x0.

#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

constexpr uint8_t BUTTON_GPIO0 = 0;
constexpr uint8_t BUTTON_GPIO35 = 35;
constexpr uint32_t DEBOUNCE_MS = 35;

struct ButtonState {
  uint8_t pin;
  const char *label;
  bool stablePressed;
  bool lastReadingPressed;
  uint32_t lastChangeMs;
  uint32_t pressCount;
  int16_t boxX;
};

ButtonState buttons[] = {
  {BUTTON_GPIO0,  "GPIO0",  false, false, 0, 0, 8},
  {BUTTON_GPIO35, "GPIO35", false, false, 0, 0, 128},
};

uint32_t lastUptimeSecond = UINT32_MAX;

void drawButtonBox(const ButtonState &button) {
  constexpr int16_t boxY = 43;
  constexpr int16_t boxW = 104;
  constexpr int16_t boxH = 61;

  const uint16_t fillColor = button.stablePressed ? TFT_DARKGREEN : 0x2104;
  const uint16_t borderColor = button.stablePressed ? TFT_GREEN : TFT_DARKGREY;

  tft.fillRoundRect(button.boxX, boxY, boxW, boxH, 6, fillColor);
  tft.drawRoundRect(button.boxX, boxY, boxW, boxH, 6, borderColor);

  tft.setTextDatum(TC_DATUM);
  tft.setTextColor(TFT_WHITE, fillColor);
  tft.drawString(button.label, button.boxX + boxW / 2, boxY + 5, 2);

  tft.setTextColor(TFT_YELLOW, fillColor);
  tft.drawNumber(button.pressCount, button.boxX + boxW / 2, boxY + 22, 4);

  tft.setTextColor(button.stablePressed ? TFT_WHITE : TFT_LIGHTGREY, fillColor);
  tft.drawString(button.stablePressed ? "WCISNIETY" : "PUSZCZONY",
                 button.boxX + boxW / 2, boxY + 47, 1);
}

void drawFooter(uint32_t uptimeSeconds) {
  tft.fillRect(0, 112, 240, 23, TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  char footer[48];
  snprintf(footer, sizeof(footer), "Naciskaj przyciski   %lu s",
           static_cast<unsigned long>(uptimeSeconds));
  tft.drawString(footer, 120, 123, 2);
}

void drawMainScreen() {
  tft.fillScreen(TFT_BLACK);

  tft.fillRect(0, 0, 240, 36, TFT_NAVY);
  tft.setTextDatum(TC_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_NAVY);
  tft.drawString("TTGO T-DISPLAY", 120, 3, 4);
  tft.setTextColor(TFT_CYAN, TFT_NAVY);
  tft.drawString("TEST: EKRAN + PRZYCISKI", 120, 24, 1);

  drawButtonBox(buttons[0]);
  drawButtonBox(buttons[1]);
  drawFooter(millis() / 1000);
}

void showColorTest() {
  // Cztery pionowe pasy: czerwony, zielony, niebieski i bialy.
  tft.fillRect(0,   0, 60, 135, TFT_RED);
  tft.fillRect(60,  0, 60, 135, TFT_GREEN);
  tft.fillRect(120, 0, 60, 135, TFT_BLUE);
  tft.fillRect(180, 0, 60, 135, TFT_WHITE);
  delay(900);
}

void updateButton(ButtonState &button, uint32_t nowMs) {
  const bool readingPressed = digitalRead(button.pin) == LOW;

  if (readingPressed != button.lastReadingPressed) {
    button.lastReadingPressed = readingPressed;
    button.lastChangeMs = nowMs;
  }

  if (readingPressed != button.stablePressed &&
      nowMs - button.lastChangeMs >= DEBOUNCE_MS) {
    button.stablePressed = readingPressed;

    if (button.stablePressed) {
      ++button.pressCount;
    }

    Serial.printf("%s: %s, liczba wcisniec=%lu\n",
                  button.label,
                  button.stablePressed ? "WCISNIETY" : "PUSZCZONY",
                  static_cast<unsigned long>(button.pressCount));
    drawButtonBox(button);
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println();
  Serial.println("TTGO T-Display: start testu ekranu i przyciskow");

  // GPIO0 ma wewnetrzny pull-up. GPIO35 jest tylko wejsciem i korzysta
  // z rezystora pull-up zamontowanego na plytce.
  pinMode(BUTTON_GPIO0, INPUT_PULLUP);
  pinMode(BUTTON_GPIO35, INPUT);

  tft.init();
  tft.setRotation(1);  // 240x135, orientacja pozioma

  showColorTest();
  drawMainScreen();

  Serial.println("Ekran zainicjalizowany. Naciskaj GPIO0 i GPIO35.");
}

void loop() {
  const uint32_t nowMs = millis();

  updateButton(buttons[0], nowMs);
  updateButton(buttons[1], nowMs);

  const uint32_t uptimeSeconds = nowMs / 1000;
  if (uptimeSeconds != lastUptimeSecond) {
    lastUptimeSecond = uptimeSeconds;
    drawFooter(uptimeSeconds);
  }

  delay(2);
}
