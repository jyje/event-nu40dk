<div align="center">

# jyje/event-nu40dk

Das Numinous와 NUCODE가 함께하는 피지컬 AI 크리스마스 선물 만들기

<a href="https://www.arduino.cc/en/software"><img height="72" src="docs/assets/arduino-logo.svg" alt="Arduino IDE" /></a>
<a href="https://nucode.gitbook.io/nuseries/dks/nu-40-dk"><img height="72" src="docs/assets/nucode-logo-christmas.png" alt="캐릭터가 산타 모자를 쓴 NUCODE 로고" /></a>

[English](README.md) / **한국어**

</div>

## 목차

- [행사 일정](#행사-일정)
- [Arduino 설치](docs/SETUP-ko.md)
- [Wokwi 선물상자 사전 데모](docs/WOKWI-ko.md)
- [Santa Cat Radio](#santa-cat-radio)
- [NUCODE 보드 가이드](docs/NU40_DK_AI_Knowledge_Guide_ko.md)

[행사 페이지](https://luma.com/das-u4cy) · [실습 기록](WORKSHOP.md)

## Santa Cat Radio

블루투스로 NU-40 DK의 곡 재생과 부저 음량을 조절합니다.

[크리스마스 노래방 스케치](src/ChristmasKaraoke/ChristmasKaraoke.ino)를 업로드하고 저장소 루트에서 `python3 -m http.server 8765 --bind 127.0.0.1 --directory web`을 실행합니다. [Chrome에서 리모컨을 열고](http://127.0.0.1:8765/) **Santa Cat**에 연결하세요.

<img src="docs/assets/santa-cat-radio.png" width="420" alt="Santa Cat Radio의 블루투스 연결 버튼, Joy to the World 곡 버튼, 음량 슬라이더" />

## 만들 작품

NUCODE NU-40 DK와 AI로 블루투스 선물상자를 만듭니다. 휴대폰에서 보낸 메시지가 OLED에 뜨고 부저로 알림이 울립니다. 리본 또는 루돌프 케이스에 조립한 선물은 가져갈 수 있습니다. 실습은 한국어로 진행하며, 누코드 담당자가 처음 만드는 참가자를 돕습니다.

## 사전 준비

- 노트북과 충전기를 가져오고, 사용할 AI 도구에 미리 로그인합니다. 노트북에 USB-A 포트만 있다면 데이터 케이블이나 어댑터를 가져옵니다.
- [설치 가이드](docs/SETUP-ko.md#보드-받기-전)에 따라 보드 패키지를 설치하고 [Blink 스케치](demos/NU40DKBlink/NU40DKBlink.ino)를 **Verify**로 컴파일합니다.
- 키트를 받기 전에는 [Wokwi 선물상자 데모](docs/WOKWI-ko.md)에서 메시지를 보내 OLED와 부저 동작을 확인할 수 있습니다.
- 키트에는 NU-40 DK, OLED, 부저, 케이스, USB C-to-C 데이터 케이블이 들어 있습니다. 현장에서 Blink를 업로드해 보드를 확인한 뒤 선물상자를 만듭니다. [현장 체크리스트](WORKSHOP.md#현장-체크리스트)

## 행사 일정

2026년 12월 21일(월) 19:00~21:45 KST, 서울 삼성역 인근

| 시간 (KST) | 진행 |
| --- | --- |
| 19:00 | 오프닝 |
| 19:15 | 블루투스 텍스트 선물상자 만들기 |
| 21:15 | 완성 작품 공유 |
| 21:45 | 단체 사진 및 종료 |
