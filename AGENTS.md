# 프로젝트 작업 지침

문서와 응답에서 긴 대시 대신 하이픈이나 콜론을 사용한다.

## NU-40 DK Core 프롬프트

[NU-40 DK AI 지식 가이드](docs/NU40_DK_AI_Knowledge_Guide_ko.md)는 이 워크숍에서 사용하는 NUCODE NU-40 DK(nRF52840)의 개발 환경, 보드 자원, 주변 장치와 문제 해결을 다룬다. 요청에 필요한 섹션을 참고한다. 자동 설정 절차는 사용자가 해당 설치, 검증 또는 업로드를 요청한 범위에서 사용한다.

[배포 원본](https://stnucodepublic.blob.core.windows.net/public/2026%ED%95%B4%EC%BB%A4%ED%86%A4/NU40_DK_AI_Knowledge_Guide_ko.md)

### 개발 환경과 검증

| 작업 | 가이드 섹션 |
| --- | --- |
| 자동 설정 절차 확인 | [사용 규칙](docs/NU40_DK_AI_Knowledge_Guide_ko.md#0-문서-목적과-사용-규칙) · [자동 설정 프롬프트](docs/NU40_DK_AI_Knowledge_Guide_ko.md#0-a-자동-설정-프롬프트-원문) |
| Arduino와 보드 설정 | [시스템과 USB 연결](docs/NU40_DK_AI_Knowledge_Guide_ko.md#4-시스템과-usb-연결-상태-확인) · [개발 도구 설치](docs/NU40_DK_AI_Knowledge_Guide_ko.md#5-arduino-개발-도구-설치) · [보드 패키지](docs/NU40_DK_AI_Knowledge_Guide_ko.md#6-nucode-보드-패키지-설정) |
| 테스트 코드와 컴파일 | [순차 LED 테스트 스케치](docs/NU40_DK_AI_Knowledge_Guide_ko.md#7-테스트-스케치-생성) · [컴파일 검증](docs/NU40_DK_AI_Knowledge_Guide_ko.md#8-컴파일-검증) |
| 펌웨어 업로드와 복구 | [업로드](docs/NU40_DK_AI_Knowledge_Guide_ko.md#9-테스트-펌웨어-업로드) · [업로드 실패 복구](docs/NU40_DK_AI_Knowledge_Guide_ko.md#10-업로드-실패-복구) · [동작 확인](docs/NU40_DK_AI_Knowledge_Guide_ko.md#11-최종-동작-확인) |
| 추가 개발 환경과 오류 | [전원·인코딩·IDE 문제](docs/NU40_DK_AI_Knowledge_Guide_ko.md#4-프롬프트-외-추가-문제-해결) · [VS Code와 nRF Connect SDK](docs/NU40_DK_AI_Knowledge_Guide_ko.md#5-vs-code와-nrf-connect-sdk-설정) · [패키지 인덱스](docs/NU40_DK_AI_Knowledge_Guide_ko.md#6-nucode-package-index-요약) |

### 하드웨어와 응용

| 작업 | 가이드 섹션 |
| --- | --- |
| 보드 사양과 배선 확인 | [핵심 사양](docs/NU40_DK_AI_Knowledge_Guide_ko.md#보드-핵심-사양) · [온보드 자원과 핀](docs/NU40_DK_AI_Knowledge_Guide_ko.md#온보드-자원과-핀) · [핀 헤더 순서](docs/NU40_DK_AI_Knowledge_Guide_ko.md#21-핀-헤더-전체-순서) · [전기적 주의사항](docs/NU40_DK_AI_Knowledge_Guide_ko.md#주의사항) |
| 센서와 확장 장치 연결 | [키트 제공 부품](docs/NU40_DK_AI_Knowledge_Guide_ko.md#1-프롬프트-외-추가-보드-및-제공-부품-정보) · [I²C와 Qwiic 등 확장 장치](docs/NU40_DK_AI_Knowledge_Guide_ko.md#3-센서와-확장-장치) |
| 기능과 프로젝트 탐색 | [GPIO·BLE·USB 등 기능별 사례](docs/NU40_DK_AI_Knowledge_Guide_ko.md#13-기능별-설명과-응용-사례) · [난이도별 프로젝트](docs/NU40_DK_AI_Knowledge_Guide_ko.md#14-다음-프로젝트-추천) · [외부 자료](docs/NU40_DK_AI_Knowledge_Guide_ko.md#7-링크-자료-목록과-반영-범위) |

## 프로젝트 스킬

- [`centered-readme`](.claude/skills/centered-readme/SKILL.md)는 README 헤더를 편집할 때 참고한다. [`jyje/skills`의 `1cfcc84` 버전](https://github.com/jyje/skills/tree/1cfcc84ba733356fa6d7d72e6dc497267eb63650/centered-readme)에서 가져왔다.
- [`git-commit-helper`](.claude/skills/git-commit-helper/SKILL.md)는 커밋 메시지를 작성하거나 검증할 때 참고한다. [`jyje/skills`의 `431c5cc` 버전](https://github.com/jyje/skills/tree/431c5cc/git-commit-helper)에서 가져왔다.
