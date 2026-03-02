#pragma once
#include <wx/wx.h>
#include <wx/listbox.h>

// ============================================================
// MainFrame — 프로그램의 주 창(Window)  [Dark Theme]
// ============================================================
// wxFrame을 상속해 하나의 최상위 창을 표현한다.
// 이 창이 닫히면 앱의 이벤트 루프가 종료되어 프로그램이 끝난다.
//
// UI 구성 (Dark Theme):
//
//   +------------------------------------------+
//   | ✏ Simple Text Editor             [v1.0]  |  ← 헤더 바
//   +--────────────────────────────────────────+
//   |           |  [MMMM.txt]                  |  ← 탭 바
//   |  FILES    +──────────────────────────────+
//   |           |                              |
//   |  📄 file1 |  m_textCtrl (다크 에디터)     |
//   |  📄 file2 |                              |
//   |           |                              |
//   +───────────+──────────────────────────────+
//   | ● Ready   |            [Save] [Clear]    |  ← 푸터 바
//   +──────────────────────────────────────────+
//
// ============================================================

// ============================================================
// 다크 테마 색상 팔레트
// ============================================================
namespace DarkTheme
{
    const wxColour BG_MAIN(28, 28, 32);   // 메인 배경
    const wxColour BG_PANEL(36, 36, 42);   // 패널 배경 (헤더·푸터·파일목록)
    const wxColour BG_EDITOR(22, 22, 26);   // 에디터 배경
    const wxColour BG_LISTBOX(32, 32, 38);   // 파일 목록 배경
    const wxColour BORDER(60, 60, 72);   // 구분선 색
    const wxColour TEXT_PRIMARY(255, 255, 255);   // 주 텍스트 (흰색)
    const wxColour TEXT_MUTED(120, 120, 140);   // 보조 텍스트 (라벨·상태)
    const wxColour ACCENT(82, 139, 255);   // 강조색
    const wxColour BTN_SAVE_BG(50, 100, 200);   // Save 버튼 배경
    const wxColour BTN_CLEAR_BG(70, 70, 85);   // Clear 버튼 배경
    const wxColour BTN_TEXT(255, 255, 255);   // 버튼 글자색
}

// ============================================================
// DarkButton — 다크 테마용 커스텀 버튼 (둥근 모서리)
// ============================================================
class DarkButton : public wxPanel
{
public:
    enum Style { SAVE, CLEAR };

    DarkButton(wxWindow* parent, wxWindowID id,
        const wxString& label, Style style);

private:
    wxString m_label;
    Style    m_style;
    bool     m_hovered;

    void OnPaint(wxPaintEvent&);
    void OnEnter(wxMouseEvent&);
    void OnLeave(wxMouseEvent&);
    void OnDown(wxMouseEvent&);
    void OnClick(wxMouseEvent&);
};

// ============================================================
// MainFrame
// ============================================================
class MainFrame : public wxFrame
{
public:
    MainFrame();

private:
    // ---- UI 위젯 ----
    wxTextCtrl* m_textCtrl;       // 텍스트 편집 영역
    wxListBox* m_fileList;       // 파일 목록
    wxStaticText* m_statusText;     // 하단 상태 텍스트
    DarkButton* m_btnSave;        // Save 버튼
    DarkButton* m_btnClear;       // Clear 버튼

    // 파일 전체 경로 목록 (m_fileList 와 인덱스 1:1 대응)
    wxArrayString m_filePaths;

    // ---- 내부 헬퍼 ----
    void BuildUI();                 // UI 구성 분리

    // ---- 이벤트 핸들러 (로직 변경 없음) ----
    void OnSave(wxCommandEvent& event);
    void OnClear(wxCommandEvent& event);
    void OnFileSelected(wxCommandEvent& event);

    wxDECLARE_EVENT_TABLE();
};