# NU-40 DK 보드 기능

[English](BOARD.md) / **한국어**

| 기능 | 보드 자원 | 활용 예 |
| --- | --- | --- |
| 프로세서와 메모리 | Nordic nRF52840, 64 MHz Arm Cortex-M4F, 플래시 1 MB, RAM 256 KB. Arduino에서는 블루투스 스택과 부트로더가 일부 공간을 사용합니다. | [Nordic nRF52840 사양](https://www.nordicsemi.com/products/nrf52840) |
| 온보드 LED와 버튼 | P0.13~P0.16에 LED 4개, P0.11·P0.12·P0.24·P0.25에 사용자 버튼 4개가 있습니다. | [Blink](../demos/NU40DKBlink/NU40DKBlink.ino)로 LED를 확인합니다. Santa Cat Radio는 버튼 4개를 곡 제어에 사용합니다. |
| USB와 디버깅 | USB 데이터 연결로 펌웨어를 올리고 시리얼 로그를 읽을 수 있습니다. SWD 헤더에 디버거를 연결할 수 있습니다. | [Arduino 설정](SETUP-ko.md)과 [NUCODE 보드 안내](https://nucode.gitbook.io/nuseries/dks/nu-40-dk) |
| 블루투스 저전력 | BLE 주변 장치로 동작하면서 연결한 기기와 명령과 상태를 주고받을 수 있습니다. | [Santa Cat Radio](../README-ko.md#santa-cat-radio)는 BLE를 통해 곡을 선택하거나 정지하고, 재생 상태를 확인하고 부저 음량을 조절합니다. |
| 센서·디스플레이 연결 | GPIO, 12비트 ADC, PWM, I²C, SPI, UART를 제공합니다. 기본 I²C/Qwiic 핀은 P0.26(SDA), P0.27(SCL)입니다. | I²C 센서나 디스플레이를 붙일 수 있습니다. 노래방 스케치는 별도 핀에 소프트웨어 I²C를 구성합니다. |
| 기타 무선 기능 | nRF52840은 Bluetooth Mesh, IEEE 802.15.4, Thread, Zigbee, NFC-A를 지원합니다. 기능별 스택이나 하드웨어가 필요합니다. | 이 저장소의 무선 예제는 BLE를 사용합니다. [Nordic 무선 기능 안내](https://www.nordicsemi.com/products/nrf52840) |

## 워크숍 프로젝트

- [Wokwi 선물상자](WOKWI-ko.md)는 시리얼로 입력한 메시지에 외장 OLED와 부저가 반응하는 모습을 시뮬레이션합니다.
- [크리스마스 노래방](../src/ChristmasKaraoke/ChristmasKaraoke.ino)은 외장 SSD1306 OLED를 I²C 주소 `0x3C`로 P0.28(SDA)과 P0.03(SCL)에 연결하고, P0.04에서 PWM으로 수동 피에조 부저를 구동합니다. 업로드할 스케치에 맞춰 배선하세요.
- [산타 고양이 시계](../src/SantaCatClock/SantaCatClock.ino)는 `millis()`로 경과 시간을 계산하는 별도의 OLED 시계 프로토타입입니다.

GPIO는 3.3 V 로직을 사용합니다. 주변 장치를 연결하기 전에 보드 리비전에 맞는 [공식 핀 배치도](https://nucode.gitbook.io/nuseries/dks/nu-40-dk#pin-layout)를 확인하세요. 더 자세한 핀 정보와 문제 해결 절차는 [NU-40 DK 지식 가이드](NU40_DK_AI_Knowledge_Guide_ko.md)에 있습니다.
