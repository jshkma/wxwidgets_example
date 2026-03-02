#pragma once
#include <wx/wx.h>

// ============================================================
// TextEditorApp — wxWidgets 애플리케이션 객체
// ============================================================
// 일반 C++ 프로그램에서는 main()이 진입점이지만,
// wxWidgets 프로그램에서는 wxApp을 상속한 클래스가 그 역할을 대신한다.
//
// 실제 진입점(WinMain)은 wxIMPLEMENT_APP 매크로가 자동으로 생성하며,
// 내부에서 이 클래스의 인스턴스를 만들고 OnInit()을 호출한다.
//
// 프로그램 시작 흐름:
//   WinMain()  ← wxIMPLEMENT_APP 매크로가 생성 (App.cpp)
//     └─ TextEditorApp::OnInit()  ← 여기서 창을 만들고 이벤트 루프 진입
//           └─ new MainFrame()    ← 실제 UI 창 생성
// ============================================================
class TextEditorApp : public wxApp
{
public:
    // 프로그램 초기화 함수.
    // main()의 본문에 해당한다. true를 반환하면 이벤트 루프가 시작되고,
    // false를 반환하면 프로그램이 즉시 종료된다.
    virtual bool OnInit() override;
};
