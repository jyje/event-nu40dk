<div align="center">

# jyje/event-nu40dk

Das Numinous와 NUCODE가 함께 진행한 피지컬 AI 크리스마스 워크숍의 NU-40 DK 예제와 실습 기록입니다.

<a href="https://www.arduino.cc/en/software"><img height="72" src="docs/assets/arduino-logo.svg" alt="Arduino IDE" /></a>
<a href="https://nucode.gitbook.io/nuseries/dks/nu-40-dk"><img height="72" src="docs/assets/nucode-logo-christmas.png" alt="캐릭터가 산타 모자를 쓴 NUCODE 로고" /></a>

[English](README.md) / **한국어**

</div>

## 목차

- [NU-40 DK 보드 기능](docs/BOARD-ko.md)
- [워크숍 기록](WORKSHOP.md)
- [Arduino 설치](docs/SETUP-ko.md)
- [Wokwi 선물상자 사전 데모](docs/WOKWI-ko.md)
- [Santa Cat Radio](#santa-cat-radio)
- [NUCODE 보드 가이드](docs/NU40_DK_AI_Knowledge_Guide_ko.md)

## Santa Cat Radio

블루투스로 NU-40 DK의 곡 재생과 부저 음량을 조절합니다.

[크리스마스 노래방 스케치](src/ChristmasKaraoke/ChristmasKaraoke.ino)를 업로드하고 저장소 루트에서 `python3 -m http.server 8765 --bind 127.0.0.1 --directory web`을 실행합니다. [Chrome에서 리모컨을 열고](http://127.0.0.1:8765/) **Santa Cat**에 연결하세요.

<img src="web/santa-cat.svg" width="420" alt="산타 고양이 대기 화면" />

## 라이선스

이 프로젝트의 자체 코드는 [MIT 라이선스](LICENSE)를 따릅니다. 외부 문서, 로고, 음악, 라이브러리에는 각각의 조건이 적용됩니다.
