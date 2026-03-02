# Simple Text Editor (wxWidgets + Visual Studio 2022)

wxWidgets 라이브러리를 사용하는 간단한 GUI 텍스트 에디터 예제입니다.

## 기능

- 텍스트 입력 및 편집
- 파일 저장 (Save 버튼 → 파일 다이얼로그)
- 저장된 파일 목록에서 선택 시 내용 표시
- Clear 버튼으로 편집 영역 초기화

## 빌드 전 준비

### 1. wxWidgets 다운로드 및 설치

1. [wxWidgets 공식 사이트](https://www.wxwidgets.org/downloads/) 에서 **Windows source** 압축파일을 받습니다.
   - 권장 버전: wxWidgets 3.3.x (최신 안정)
2. `C:\wxWidgets-3.3.1` (또는 원하는 경로)에 압축을 해제합니다.

### 2. wxWidgets 빌드 (Visual Studio 2022)

1. `C:\wxWidgets-3.2.9\build\msw\` 폴더에서 `wx_vc17.sln`을 **Visual Studio 2022**로 엽니다.
2. 빌드 구성을 아래 순서로 각각 빌드합니다:
   - **Debug | x64**
   - **Release | x64**
3. 빌드가 완료되면 `C:\wxWidgets-3.2.9\lib\vc_x64_lib\` 폴더에 `.lib` 파일들이 생성됩니다.

### 3. 환경 변수 설정

시스템 환경 변수에 `WXWIN`을 추가합니다.

| 변수명 | 값 (예시) |
|--------|-----------|
| `WXWIN` | `C:\wxWidgets-3.3.1` |

설정 방법:
- **Windows 검색** → "시스템 환경 변수 편집" → 환경 변수 → 시스템 변수 → 새로 만들기
- 변수 이름: `WXWIN`
- 변수 값: `C:\wxWidgets-3.3.1`
- 확인 후 Visual Studio 재시작

> **중요:** 환경 변수 설정 후 Visual Studio를 완전히 종료하고 다시 열어야 적용됩니다.

---

## 빌드 방법

1. `TextEditor.sln`을 Visual Studio 2022로 엽니다.
2. 구성을 **Debug | x64** (또는 Release | x64)로 선택합니다.
3. **빌드 → 솔루션 빌드** (Ctrl+Shift+B)
4. 빌드 완료 후 `bin\x64\Debug\TextEditor.exe` 실행

---

## 프로젝트 구조

```
example/
├── TextEditor.sln                    ← Visual Studio Solution
├── README.md                         ← 이 파일
└── TextEditor/
    ├── TextEditor.vcxproj            ← VS2022 프로젝트 파일
    ├── TextEditor.vcxproj.filters    ← 소스 파일 그룹
    ├── App.h / App.cpp               ← wxApp 진입점
    └── MainFrame.h / MainFrame.cpp   ← 주 창 구현
```

---

## wxWidgets include 경로 설명

프로젝트의 `TextEditor.vcxproj`에는 `$(WXWIN)` 환경 변수가 사용됩니다:

| 설정 | 경로 |
|------|------|
| 추가 포함 디렉터리 (Debug) | `$(WXWIN)\include` , `$(WXWIN)\lib\vc_x64_lib\mswud` |
| 추가 포함 디렉터리 (Release) | `$(WXWIN)\include` , `$(WXWIN)\lib\vc_x64_lib\mswu` |
| 추가 라이브러리 디렉터리 | `$(WXWIN)\lib\vc_x64_lib` |

---

## 주요 라이브러리 (링크)

### Debug x64
```
wxmsw33ud_core.lib
wxbase33ud.lib
wxmsw33ud_adv.lib
comctl32.lib
rpcrt4.lib
shlwapi.lib
version.lib
winmm.lib
```

### Release x64
```
wxmsw33u_core.lib
wxbase33u.lib
wxmsw33u_adv.lib
comctl32.lib
rpcrt4.lib
shlwapi.lib
version.lib
winmm.lib
```

---

## 자주 발생하는 오류

### `WXWIN` 환경 변수를 찾을 수 없음
- 환경 변수가 제대로 설정되었는지 확인
- Visual Studio 재시작 필요

### `wxmsw32ud_core.lib` 파일 없음
- wxWidgets를 Debug x64로 빌드하지 않은 경우
- `build\msw\wx_vc17.sln`을 열고 Debug|x64 빌드 후 재시도

### `wx/wx.h` 파일을 열 수 없음
- `$(WXWIN)\include` 경로가 올바른지 확인
- `WXWIN` 환경 변수 경로 끝에 `\`가 없는지 확인 (있으면 제거)
