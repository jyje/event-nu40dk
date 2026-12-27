<div align="center">

# jyje/event-nu40dk

NU-40 DK projects and notes from the Physical AI Christmas Gift workshop with Das Numinous and NUCODE.

<a href="https://www.arduino.cc/en/software"><img height="72" src="docs/assets/arduino-logo.svg" alt="Arduino IDE" /></a>
<a href="https://nucode.gitbook.io/nuseries/dks/nu-40-dk"><img height="72" src="docs/assets/nucode-logo-christmas.png" alt="NUCODE logo with a Santa hat on its mascot" /></a>

**English** / [한국어](README-ko.md)

</div>

## Contents

- [NU-40 DK board features](docs/BOARD.md)
- [Workshop archive (Korean)](WORKSHOP.md)
- [Arduino setup](docs/SETUP.md)
- [Wokwi gift box preflight](docs/WOKWI.md)
- [Santa Cat Radio](#santa-cat-radio)
- [NUCODE board guide (Korean)](docs/NU40_DK_AI_Knowledge_Guide_ko.md)

## Santa Cat Radio

Control song playback and buzzer volume on the NU-40 DK over Bluetooth.

Upload the [Christmas Karaoke sketch](src/ChristmasKaraoke/ChristmasKaraoke.ino), run `python3 -m http.server 8765 --bind 127.0.0.1 --directory web` from the repository root, then [open the remote in Chrome](http://127.0.0.1:8765/) and connect to **Santa Cat**.

<img src="web/santa-cat.svg" width="420" alt="Santa Cat Radio idle animation" />

## License

Original project code is available under the [MIT License](LICENSE). Third-party documentation, logos, music, and dependencies retain their respective terms.
