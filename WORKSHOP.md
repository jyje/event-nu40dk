# 피지컬 AI 워크숍 실습 기록

2026년 12월 21일 서울 삼성역 인근에서 열린 피지컬 AI 크리스마스 선물 워크숍의 기록입니다. [행사 페이지](https://luma.com/das-u4cy)

| 시간 (KST) | 행사 프로그램 |
| --- | --- |
| 19:00 | 오프닝 |
| 19:15 | 블루투스 텍스트 선물상자 만들기 |
| 21:15 | 작품 공유 |
| 21:45 | 단체 사진 및 종료 |

워크숍의 선물상자 과제는 휴대폰에서 보낸 메시지를 외장 OLED에 표시하고 부저로 알리는 작품이었습니다. [Wokwi 사전 데모](docs/WOKWI-ko.md)에서 시리얼 입력으로 이 동작을 재현할 수 있습니다.

## Santa Cat Radio

- [크리스마스 노래방](src/ChristmasKaraoke/ChristmasKaraoke.ino)의 BLE 리모컨 연결을 확인했습니다.
- 부저 주파수를 조정한 펌웨어를 다시 업로드한 뒤, USB 시리얼의 `karaoke alive` 메시지로 실행을 확인했습니다. 실제 음압은 측정하지 않았습니다.
- 사용한 보드 패키지는 NUBoards nRF52 1.0.2였습니다. [보드 기능과 배선](docs/BOARD-ko.md)

## 사전 준비 및 Blink 검증

- [x] Rosetta 2 설치 후 Apple Silicon Mac에서 Intel 실행 파일이 정상 실행되는 것을 확인했다. 설치 전에는 NUCODE 컴파일러가 `bad CPU type in executable` 오류로 실행되지 않았다.
- [x] `adafruit-nrfutil`의 `permission denied` 오류를 해결했다. NUCODE 패키지에 포함된 macOS용 파일에 `chmod u+x`로 사용자 실행 권한을 추가했다.
- [x] Arduino IDE에 포함된 Arduino CLI 1.6.0으로 [기존 Blink 스케치](demos/NU40DKBlink/NU40DKBlink.ino)의 Verify에 해당하는 컴파일을 완료했다. 대상 보드는 NU40DK nRF52840(`nucode:nrf52:nu40dk`)이며, Flash 21,316바이트(2%)와 RAM 3,096바이트(1%)를 사용했다.

## 현장 체크리스트

- [ ] USB 데이터 케이블로 보드 연결
- [ ] 보드 포트 확인
- [ ] Upload 성공
- [ ] 기본 1초 간격 점멸 확인
- [ ] 250ms로 바꾼 뒤 점멸 속도 비교

관찰 결과, 오류 메시지와 해결 방법을 아래에 남깁니다.

## 블루투스 텍스트 선물상자

- [ ] 휴대폰에서 보낸 테스트 메시지가 OLED에 표시되는지 확인
- [ ] 메시지 수신 시 부저 알림이 울리는지 확인
- [ ] 리본 또는 루돌프 케이스에 조립한 뒤 표시와 소리를 다시 확인
- [ ] 완성한 작품과 사용한 프롬프트를 기록

## AI 실험

| 사용 도구 / 모델 | 요청 또는 가설 | 적용한 변경 | 보드에서 관찰한 결과 |
| --- | --- | --- | --- |
| | | | |

## 사진과 참고 자료

-
