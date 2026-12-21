# Wokwi 선물상자 사전 데모

[English](WOKWI.md) / **한국어**

가상 Arduino Uno, 128×64 I²C SSD1306 OLED, 피에조 부저로 선물상자의 동작을 확인합니다. 시리얼 모니터를 휴대폰 메시지 입력 대신 사용합니다.

## 브라우저에서 실행

1. [Wokwi Arduino Uno 프로젝트](https://wokwi.com/projects/new/arduino-uno)를 열어 `sketch.ino`와 `diagram.json`을 [스케치](../demos/WokwiGiftBox/WokwiGiftBox.ino)와 [회로 파일](../demos/WokwiGiftBox/diagram.json) 내용으로 교체합니다.
2. Library Manager에서 **Adafruit SSD1306**, **Adafruit GFX Library**, **Adafruit BusIO**를 추가합니다. [라이브러리 목록](../demos/WokwiGiftBox/libraries.txt)
3. 시뮬레이션을 시작해 시리얼 모니터에 `Merry Christmas!`를 입력하고 Enter를 누릅니다. OLED에 메시지가 표시되고 부저가 한 번 울리며, 모니터에 `Delivered`가 출력됩니다. 다음 메시지를 보내면 화면이 갱신됩니다.

한 줄에 영문·숫자·기호 등 인쇄 가능한 ASCII 1~84자를 보낼 수 있습니다. 빈 줄, 길이 초과, 지원하지 않는 문자를 받으면 직전 메시지를 화면에 유지합니다.

## VS Code에서 실행

Arduino CLI, Arduino AVR 보드 패키지와 Wokwi 확장을 설치하고 [데모 폴더](../demos/WokwiGiftBox/)를 VS Code에서 엽니다. 해당 폴더에서 다음 명령을 실행합니다.

```sh
arduino-cli lib install "Adafruit SSD1306"
arduino-cli compile --fqbn arduino:avr:uno --build-path build .
```

명령 팔레트에서 **Wokwi: Start Simulator**를 실행합니다. [wokwi.toml](../demos/WokwiGiftBox/wokwi.toml)에 빌드 파일 경로가 설정되어 있습니다. [Wokwi 프로젝트 설정 문서](https://docs.wokwi.com/vscode/project-config)

## 현장에서 NU-40 DK BLE로 전환

1. **NU40DK nRF52840**을 빌드 대상으로 선택하고, `Serial.begin()`과 `pollSerialInput()`을 BLE 초기화와 수신 처리로 교체합니다.
2. 여러 BLE 쓰기에 나뉜 메시지는 휴대폰 앱의 메시지 규칙에 맞춰 조립합니다. 완성한 메시지를 버퍼 또는 큐에 보관하고 `loop()`에서 `showMessage(bytes, length)`에 넘깁니다. 이 함수가 OLED를 갱신하고 부저를 울립니다.
3. 실제 키트의 OLED 컨트롤러와 I²C 주소, 부저 종류와 보드 배선을 확인합니다. 같은 종류의 부품이라면 핀과 주소 상수를 맞추고, 종류가 다르면 해당 드라이버를 조정합니다.
