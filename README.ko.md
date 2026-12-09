# Resident Evil HD Remaster — UI Speed Tweaks

바이오하자드 HD REMASTER의 "불러오는 중"·"저장 중" 메시지와 "불러왔습니다"·"저장했습니다" 안내를 짧게 하고, 메뉴와 타이틀 화면의 화면 페이드를 빠르게 하며, 데이터 접근 아이콘 안내를 자동으로 확인하고, 시작 로고·오프닝 영상·"아무 키나 누르세요" 화면을 건너뛰며, 타자기를 조사하면 잉크 리본 사용 질문만 보여 주는 ASI 모드입니다. UI 시간을 조절하며, 렌더링 FPS나 디스크 처리 속도를 높이는 모드는 아닙니다.

[English](README.md)

## 지원 환경

Steam판 바이오하자드 HD REMASTER의 현재 버전(`bhd.exe`, 2026년 업데이트)과 `scripts` 폴더를 읽는 32비트 ASI 로더가 필요합니다. 이전 Steam 빌드와 GOG판을 포함한 다른 빌드는 지원하지 않습니다. 모드가 먼저 게임 코드를 확인하고, 일치하지 않으면 아무것도 바꾸지 않습니다.

## 설치

1. 게임을 종료하고 기존 `scripts` 폴더를 백업합니다.
2. `bhd.exe`가 있는 게임 폴더를 엽니다. Steam에서는 게임을 마우스 오른쪽 버튼으로 누르고 **관리 → 로컬 파일 보기**를 선택합니다.
3. 패키지의 `scripts/RE1HD.UISpeedTweaks.asi`와 `scripts/RE1HD.UISpeedTweaks.ini`를 게임의 `scripts` 폴더에 복사합니다. 폴더가 없으면 만듭니다. 기존 ASI 로더와 다른 모드 파일은 유지합니다.
4. 게임을 실행합니다. 업데이트할 때 직접 수정한 INI가 있다면 기존 설정을 유지합니다.

패키지에는 ASI 로더가 포함되지 않습니다. 로더를 사용하지 않는다면(예: Fusion Fix나 RE1 HD Annotated Map에 포함된 로더) [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader)의 **Win32** `dinput8.dll`을 `bhd.exe` 옆에 넣은 뒤 실행하세요. 기존 `dinput8.dll`이 있다면 덮어쓰기 전에 백업하세요.

## 설정

`scripts/RE1HD.UISpeedTweaks.ini`를 수정한 뒤 게임을 다시 실행합니다.

```ini
[Timing]
WaitSeconds=0.3
FadeSpeed=2.0
EventFadeSpeed=1.0

[Notices]
NoticeSeconds=0.3
AutoConfirm=1
AutoConfirmSeconds=0.2

[Startup]
SkipIntro=1
SkipPressStart=1

[Typewriter]
SkipTypewriterMessage=1
```

- `WaitSeconds`: "불러오는 중"·"저장 중" 메시지가 최소한 화면에 남는 시간입니다. 범위 `0`–`30`초, 기본값 `0.3`이며 `2`가 원래 값입니다. 저장과 불러오기가 끝나야 게임이 진행되는 것은 그대로입니다.
- `FadeSpeed`: 메뉴와 타이틀 화면의 화면 페이드 속도 배율입니다. 범위 `0.1`–`20`, 기본값 `2`입니다. `1`은 원래 속도, `2`는 절반 시간, `3`은 3분의 1 시간입니다. 즉시 전환은 그대로 즉시 전환됩니다.
- `EventFadeSpeed`: 방 이벤트(예: 적이 등장하기 전 페이드)와 문 전환의 화면 페이드 속도 배율입니다. 범위 `0.1`–`8`, 기본값 `1`(원래 속도)입니다. 이보다 빠르면 일부 적이 등장하지 않는다는 보고가 있었습니다.
- `NoticeSeconds`(`[Notices]` 섹션): "불러왔습니다"·"저장했습니다" 안내가 화면에 남는 시간입니다. 범위 `0`–`30`초, 기본값 `0.3`이며 `2`가 원래 값입니다. 오류 메시지는 바뀌지 않습니다.
- `AutoConfirm`(`[Notices]` 섹션): `1`(기본값)이면 시작할 때 나오는 데이터 접근 아이콘 안내를 결정 버튼을 누른 것처럼 자동으로 확인합니다. 여유 공간 부족 같은 오류 메시지는 계속 직접 확인해야 합니다. `0`은 원래 동작입니다.
- `AutoConfirmSeconds`(`[Notices]` 섹션): 그 안내가 확인되기 전까지 화면에 남는 시간입니다. 범위 `0`–`3`초, 기본값 `0.2`입니다.
- `SkipIntro`(`[Startup]` 섹션): `1`(기본값)이면 게임을 시작할 때 로고와 오프닝 영상을 건너뜁니다. `0`이면 보여 줍니다.
- `SkipPressStart`(`[Startup]` 섹션): `1`(기본값)이면 "아무 키나 누르세요" 화면에서 바로 타이틀 메뉴로 들어갑니다. 타이틀로 돌아올 때도 같습니다. `0`이면 키 입력을 기다리며, 기다리면 타이틀 데모 영상이 재생됩니다.
- `SkipTypewriterMessage`(`[Typewriter]` 섹션): `1`(기본값)이면 타자기를 조사할 때 마지막 문장만 보여 줍니다. 잉크 리본을 사용할지 묻는 질문이며 답은 직접 고릅니다. 잉크 리본이 없으면 잉크 리본이 필요하다는 문장만 보입니다. `0`은 원래 메시지를 보여 줍니다.

범위를 벗어난 숫자는 가장 가까운 최소·최대값으로 맞춥니다(예: `EventFadeSpeed=20`은 `8`). 값이 없거나 숫자가 아니면 기본값을 사용합니다. 게임 폴더의 `RE1HD.UISpeedTweaks.log`에 변경 적용 여부와 읽은 값이 기록됩니다.

## 적용 범위와 제거

`FadeSpeed`는 메뉴와 타이틀 화면에, `EventFadeSpeed`는 방 이벤트와 문 전환에 적용됩니다. 컷신과 사망 장면 같은 그 밖의 페이드는 원래 속도를 유지합니다. 문 열림 연출 자체와 그 밖의 애니메이션은 바뀌지 않습니다. 저장 등 실제 작업은 설정한 UI 대기보다 오래 걸릴 수 있습니다.

원래 동작으로 되돌리려면 게임을 종료하고 `scripts/RE1HD.UISpeedTweaks.asi`를 삭제한 뒤 다시 실행합니다. INI와 로그도 삭제할 수 있습니다. 이 모드는 게임 실행 파일이나 저장 파일을 수정하지 않습니다.

## 빌드

빌드 환경에 Python 3.10 이상과 `i686-w64-mingw32-gcc`가 필요합니다.

```sh
python3 build.py
```

패키지는 `dist/RE1-HD-UI-Speed-Tweaks-1.0.0.zip`으로 생성됩니다. 빌드는 게임을 설치하거나 실행하지 않습니다. 빌드에 게임 실행 파일이나 게임 데이터는 필요하지 않습니다.

## 라이선스

[MIT](LICENSE). Resident Evil은 Capcom의 소유이며, 이 모드는 비공식 모드입니다.
