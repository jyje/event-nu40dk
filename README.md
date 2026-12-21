<div align="center">

# jyje/event-nu40dk

Physical AI Christmas Gift workshop with Das Numinous and NUCODE

<a href="https://www.arduino.cc/en/software"><img height="72" src="docs/assets/arduino-logo.svg" alt="Arduino IDE" /></a>
<a href="https://nucode.gitbook.io/nuseries/dks/nu-40-dk"><img height="72" src="docs/assets/nucode-logo-christmas.png" alt="NUCODE logo with a Santa hat on its mascot" /></a>

**English** / [한국어](README-ko.md)

</div>

## Contents

- [Workshop schedule](#workshop-schedule)
- [Arduino setup](docs/SETUP.md)
- [Wokwi gift box preflight](docs/WOKWI.md)
- [Santa Cat Radio](#santa-cat-radio)
- [NUCODE board guide (Korean)](docs/NU40_DK_AI_Knowledge_Guide_ko.md)

[Event page](https://luma.com/das-u4cy) · [Workshop log (Korean)](WORKSHOP.md)

## Santa Cat Radio

Control song playback and buzzer volume on the NU-40 DK over Bluetooth.

Upload the [Christmas Karaoke sketch](src/ChristmasKaraoke/ChristmasKaraoke.ino), run `python3 -m http.server 8765 --bind 127.0.0.1 --directory web` from the repository root, then [open the remote in Chrome](http://127.0.0.1:8765/) and connect to **Santa Cat**.

<img src="docs/assets/santa-cat-radio.png" width="420" alt="Santa Cat Radio showing the Bluetooth connection button, Joy to the World, and the volume slider" />

## What you'll build

Build a Bluetooth gift box with AI and the NUCODE NU-40 DK. Send a message from your phone to the OLED, play a buzzer alert, and take home your gift in a ribbon or Rudolph case. The workshop runs in Korean, with NUCODE staff helping beginners.

## Before the workshop

- Bring a laptop and charger, and sign in to your AI coding tool. If your laptop only has USB-A, bring a data cable or adapter.
- Follow the [setup guide](docs/SETUP.md#before-connecting-the-board) to install the board package and run **Verify** on the [Blink sketch](demos/NU40DKBlink/NU40DKBlink.ino).
- Try the [Wokwi gift box demo](docs/WOKWI.md) to see the OLED and buzzer respond to a message before you have the kit.
- The kit includes the NU-40 DK, OLED, buzzer, case, and USB C-to-C data cable. At the workshop, upload Blink to check the board before building the gift box. [Workshop checklist (Korean)](WORKSHOP.md#현장-체크리스트)

## Workshop schedule

Monday, December 21, 2026, 19:00 to 21:45 KST, near Samseong Station in Seoul.

| Time (KST) | Activity |
| --- | --- |
| 19:00 | Opening |
| 19:15 | Build the Bluetooth text gift box |
| 21:15 | Project showcase |
| 21:45 | Group photo and close |
