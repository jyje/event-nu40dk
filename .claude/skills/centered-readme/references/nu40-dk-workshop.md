# NU-40 DK workshop README example

Use this example for a hardware session where participants prepare their laptops first, then connect a board and confirm a visible result. Describe the activity without naming a specific event.

## Purpose and header

| English `README.md` | Korean `README-ko.md` |
| --- | --- |
| Use Arduino IDE to build a Blink sketch for the NU-40 DK, then compare two onboard LED blink rates. | Arduino IDE에서 NU-40 DK용 Blink 스케치를 빌드하고, 내장 LED의 두 가지 점멸 속도를 비교합니다. |
| **English** / 한국어 | English / **한국어** |
| Setup guide · Blink sketch · Workshop log | 설치 가이드 · Blink 스케치 · 실습 기록 |

Center the [official Arduino mark](https://content.arduino.cc/brand/) and the [official NUCODE manufacturer mark](https://nucode.store/) as identifiers for the tool and hardware. Link the Arduino mark to the [Arduino IDE download page](https://www.arduino.cc/en/software) and the NUCODE mark to the [NU-40 DK guide](https://nucode.gitbook.io/nuseries/dks/nu-40-dk). Use alt text such as `Arduino IDE` and `NUCODE, maker of the NU-40 DK`, with Korean alt text in the Korean edition.

## Pre-session preparation / 사전 준비

Install the `NUBoards nRF52` board package in Arduino IDE 2.x. Open `demos/NU40DKBlink/NU40DKBlink.ino`, select **NU40DK nRF52840**, and click **Verify**. This check can run before the board is connected. Link to `docs/SETUP.md` and `docs/SETUP-ko.md` from the corresponding README.

## Hands-on exercise / 현장 실습

Connect the board with a USB data cable, select its port, and upload the Blink sketch. Check that the LED changes state about once per second. Change `kBlinkIntervalMs` to `250`, upload again, and compare the blink rates.

## Workshop log / 실습 기록

Link to a shared `WORKSHOP.md` and label its language if an edition is unavailable. Record the actual setup and compile results, fixes such as an Intel toolchain requiring Rosetta or a packaging tool missing execute permission, and any observations from the board. Keep board connection, port selection, upload, and LED observations unchecked until each has been confirmed.
