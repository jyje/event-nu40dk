# NU-40 DK 설치와 실행

[English](SETUP.md) / **한국어**

## 보드 받기 전

1. Arduino IDE 2.x의 **Settings** 또는 **Preferences**에서 **Additional Boards Manager URLs**에 아래 주소를 추가합니다. [NU-40 DK 공식 설정 가이드](https://nucode.gitbook.io/nuseries/dks/nu-40-dk#arduino-ide-setup)

   ```text
   https://raw.githubusercontent.com/Nucode01/Adafruit_nRF52_Arduino/refs/heads/master/package_nuduino_index.json
   ```

2. **Boards Manager**에서 `NUCODE`를 검색해 **NUBoards nRF52 by NUCODE** 1.0.1 이상을 설치합니다. 이 프로젝트는 1.0.2로 검증했습니다.
3. [NU40DKBlink.ino](../demos/NU40DKBlink/NU40DKBlink.ino)를 엽니다. **도구 > 보드 > NUBoards nRF52 > NU40DK nRF52840**을 선택하고 **Verify**를 누릅니다. 보드나 포트 없이 컴파일할 수 있습니다.

## OLED 스케치 라이브러리 설치

Arduino IDE의 **Library Manager**에서 Verify할 스케치에 필요한 라이브러리를 설치합니다.

| 스케치 | 라이브러리 |
| --- | --- |
| [크리스마스 노래방](../src/ChristmasKaraoke/ChristmasKaraoke.ino) | **U8g2**. Bluefruit BLE 라이브러리는 NUBoards nRF52 패키지에 포함되어 있습니다. |
| [산타 고양이 시계](../src/SantaCatClock/SantaCatClock.ino) | **Adafruit SSD1306**, **Adafruit GFX Library**, **Adafruit BusIO**. |

Blink는 보드 패키지만 사용합니다. Arduino Uno 시뮬레이션에서 Wokwi는 [선물상자 라이브러리 목록](../demos/WokwiGiftBox/libraries.txt)을 읽습니다.

## 현장에서 실행

1. USB 데이터 케이블을 연결하고 **도구 > 포트**에서 보드 포트를 선택합니다.
2. **Upload**를 누르고 내장 LED가 약 1초마다 상태를 바꾸는지 확인합니다.
3. `kBlinkIntervalMs`를 `250`으로 바꿔 다시 업로드하고 차이를 관찰합니다. [실습 기록](../WORKSHOP.md#현장-체크리스트)

## 문제 해결

- Apple Silicon Mac에서 `bad CPU type in executable`이 발생하면 Rosetta 설치 여부를 확인합니다. NUBoards nRF52 1.0.2의 macOS용 컴파일러는 Intel용입니다. [Apple의 Rosetta 안내](https://support.apple.com/ko-kr/102527)
- macOS에서 `adafruit-nrfutil`이 `permission denied`를 출력하면 설치된 패키지 안의 해당 파일에 `chmod u+x`로 사용자 실행 권한을 추가한 뒤 Verify를 다시 실행합니다. [사전 검증 기록](../WORKSHOP.md#사전-준비-및-blink-검증)
- 포트가 표시되지 않으면 USB 데이터 케이블인지 확인합니다. 그래도 나타나지 않으면 RESET을 빠르게 두 번 눌러 부트로더 모드에 들어간 뒤 포트 목록을 다시 확인합니다. 업로드가 실패하면 보드와 포트 선택을 확인합니다. [NU-40 DK 공식 문제 해결](https://nucode.gitbook.io/nuseries/dks/nu-40-dk#troubleshooting)

## 행사 참고 자료

- [누코드 20분 설치 튜토리얼](https://www.hackster.io/nucode_korea/start-here-get-your-nu40-dk-running-in-20-minutes-d99f22)
