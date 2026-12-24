# TTGO T-Display — test ekranu i przycisków

Program testowy dla klasycznej płytki **TTGO/LilyGO T-Display** z ESP32
i wyświetlaczem ST7789 135×240. Nie jest przeznaczony dla T-Display-S3.

Status: potwierdzone na sprzęcie 23.12.2026 — wyświetlacz i oba przyciski działają.

Hardware test for the classic **TTGO/LilyGO T-Display** board with an ESP32
and a 135×240 ST7789 display. It checks the display, backlight and both
on-board buttons. This is not intended for the T-Display-S3.

Status: hardware-verified on 2026-12-23 — the display and both buttons work.

## Zdjęcia / Photos

Test kolorów po starcie / Colour bars shown at startup:

![Test kolorów na TTGO T-Display](images/01-color-bars.jpg)

Liczniki przycisków GPIO0 i GPIO35 / GPIO0 and GPIO35 button counters:

![Test przycisków na TTGO T-Display](images/02-button-test.jpg)

Tył płytki / Back of the board:

![Tył płytki TTGO T-Display](images/03-board-back.jpg)

## Pliki

- `ttgo-t-display-test.ino` — kod źródłowy Arduino.
- Gotowy firmware `.bin` znajduje się w zakładce **Releases** jako załącznik
  `ttgo-t-display-test-firmware-v0.1.0.zip`.

## Wgrywanie

Rozpakuj załącznik z Releases, a następnie w web flasherze wybierz plik
`TTGO-T-Display-test-merged.bin` jako **merged binary** i wgraj go pod
adres **0x0**.

Nie trzymaj przycisku GPIO0/BOOT podczas resetu ani podłączania zasilania,
bo płytka może wejść w tryb wgrywania zamiast uruchomić program.

## Co powinien pokazać test

1. Po starcie przez około 0,9 s widać cztery pionowe pasy:
   czerwony, zielony, niebieski i biały.
2. Następnie pojawia się ekran `TTGO T-DISPLAY`.
3. Dwa pola pokazują osobne liczniki dla przycisków **GPIO0** i **GPIO35**.
4. Po wciśnięciu przycisku jego pole robi się zielone, napis zmienia się
   na `WCISNIETY`, a licznik zwiększa się o 1.
5. Na dole ekranu liczy się czas pracy programu w sekundach.
6. Te same zdarzenia są wypisywane na Serial Monitorze 115200 baud.

## Kompilacja źródła

- Płytka: **LilyGo T-Display** (`esp32:esp32:lilygo_t_display`)
- Biblioteka: **TFT_eSPI**
- Konfiguracja TFT_eSPI: `User_Setups/Setup25_TTGO_T_Display.h`

Piny wyświetlacza: MOSI GPIO19, SCLK GPIO18, CS GPIO5, DC GPIO16,
RST GPIO23, podświetlenie GPIO4. Przyciski: GPIO0 i GPIO35.

## Autor / Author

FlyLokietek — paramotoholik 🪂

Kod powstał przy pomocy AI (Muse); testy na sprzęcie i decyzje projektowe: FlyLokietek.

The code was created with the help of AI (Muse); hardware testing and design decisions: FlyLokietek.

## Licencja / License

MIT — zobacz plik [`LICENSE`](LICENSE).
