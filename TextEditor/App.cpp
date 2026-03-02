// C:\D\PR02_wxWidgets_study\wxwidgets_example\TextEditor\App.cpp
#include "App.h"
#include "MainFrame.h"

// ============================================================
// 진입점 매크로
// ============================================================
// 이 한 줄이 일반 C++ 의 main() / WinMain() 을 대신한다.
//
// 내부적으로 다음 두 가지를 자동 생성한다:
//   1) WinMain() 함수 — Windows 실행 파일의 실제 진입점
//   2) TextEditorApp 인스턴스 — 전역 앱 객체 (wxGetApp()으로 접근 가능)
//
// WinMain이 호출되면 wxWidgets가 초기화되고,
// 곧이어 아래의 TextEditorApp::OnInit()이 호출된다.
// ============================================================
wxIMPLEMENT_APP(TextEditorApp);


// ============================================================
// Windows 메시지 루프란?
// ============================================================
// Windows GUI 프로그램은 "메시지 루프"를 중심으로 동작한다.
// OS는 마우스 클릭·키보드·창 이동 등 모든 사용자 입력을
// "메시지(MSG)"라는 구조체로 만들어 각 창의 메시지 큐에 쌓는다.
//
// 메시지 루프의 의사(pseudo) 코드:
//
//   MSG msg;
//   while (GetMessage(&msg, NULL, 0, 0))  // 큐에서 메시지를 꺼냄
//   {                                     // WM_QUIT이 오면 0을 반환 → 루프 종료
//       TranslateMessage(&msg);           // WM_KEYDOWN → WM_CHAR 변환 (문자 입력)
//       DispatchMessage(&msg);            // 해당 창의 WNDPROC으로 메시지 전달
//   }
//   // 루프를 빠져나오면 프로그램 종료
//
// wxWidgets는 이 루프를 OnInit()이 true를 반환한 직후
// wxApp::OnRun() → wxEventLoop::Run() 안에서 자동으로 실행한다.
// 개발자가 직접 while/GetMessage를 작성할 필요가 없다.
//
// DispatchMessage가 창의 WNDPROC(윈도우 프로시저)를 호출하면
// wxWidgets의 내부 WNDPROC이 Windows 메시지(WM_*)를
// wxWidgets 이벤트(wxEvent)로 변환해 이벤트 테이블을 탐색한다.
// (자세한 변환 과정은 MainFrame.cpp 이벤트 테이블 주석 참조)
// ============================================================


// ------------------------------------------------------------
// TextEditorApp::OnInit()
// ------------------------------------------------------------
// main()의 본문에 해당하는 함수.
// 창을 생성하고 화면에 표시한 뒤 true를 반환하면
// wxWidgets가 메시지 루프를 시작한다.
// ------------------------------------------------------------
bool TextEditorApp::OnInit()
{
    // 부모 클래스의 OnInit()을 먼저 호출해 커맨드라인 파싱 등 기본 초기화 수행.
    // 실패하면 false를 반환해 프로그램을 종료한다.
    if (!wxApp::OnInit())
        return false;

    // 주 창(MainFrame)을 힙에 생성한다.
    // wxWidgets의 창 객체는 delete를 직접 호출하지 않는다.
    // 창이 닫힐 때 wxWidgets가 스스로 메모리를 해제한다.
    MainFrame* frame = new MainFrame();

    // 창을 화면에 표시한다 (기본값은 숨김 상태).
    frame->Show(true);

    // true를 반환하면 wxWidgets가 메시지 루프(wxApp::OnRun)를 시작한다.
    // OnInit()은 여기서 끝나고, 이후 프로그램의 흐름은
    // 메시지 루프 → WNDPROC → 이벤트 핸들러 순으로 이어진다.
    // 창이 닫혀 WM_QUIT 메시지가 오면 루프가 종료되고 프로그램이 끝난다.
    return true;
}
