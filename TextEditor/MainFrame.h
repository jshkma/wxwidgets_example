#pragma once
#include <wx/wx.h>
#include <wx/listbox.h>

// ============================================================
// MainFrame — 프로그램의 주 창(Window)
// ============================================================
// wxFrame을 상속해 하나의 최상위 창을 표현한다.
// 이 창이 닫히면 앱의 이벤트 루프가 종료되어 프로그램이 끝난다.
//
// UI 구성 (생성자에서 Sizer로 배치):
//
//   +------------------------------------------+
//   | [Simple Text Editor]                      |
//   +---------------+--------------------------+
//   |               |                          |
//   | m_fileList    |  m_textCtrl              |
//   | (wxListBox)   |  (wxTextCtrl multiline)  |
//   |               |                          |
//   |               +--------------------------+
//   |               |  [Save]  [Clear]         |
//   +---------------+--------------------------+
//
// 이벤트 흐름:
//   사용자 조작 → OS 메시지 → wxWidgets 이벤트 테이블 조회
//     → 아래 핸들러 함수 중 하나가 호출됨
// ============================================================
class MainFrame : public wxFrame
{
public:
    // 생성자: 창 크기·제목 설정, 위젯 생성, 레이아웃(Sizer) 구성
    MainFrame();

private:
    // ---- UI 위젯 ----
    wxTextCtrl*   m_textCtrl;   // 텍스트 입력/표시 영역 (오른쪽 큰 박스)
    wxListBox*    m_fileList;   // 저장된 파일 목록 (왼쪽 박스)

    // 파일 전체 경로 목록. m_fileList와 인덱스가 1:1 대응된다.
    // 예) m_fileList 의 0번 항목 "note.txt" ↔ m_filePaths[0] "C:\Users\...\note.txt"
    wxArrayString m_filePaths;

    // ---- 이벤트 핸들러 ----
    // wxWidgets는 버튼 클릭·리스트 선택 등의 이벤트가 발생하면
    // 아래 함수들을 자동으로 호출한다 (이벤트 테이블에 등록, MainFrame.cpp 참조).

    void OnSave(wxCommandEvent& event);         // [Save] 버튼 클릭 시
    void OnClear(wxCommandEvent& event);        // [Clear] 버튼 클릭 시
    void OnFileSelected(wxCommandEvent& event); // 파일 목록 항목 클릭 시

    // 이벤트 테이블을 이 클래스에 연결하는 매크로.
    // 구현부(BEGIN/END_EVENT_TABLE)는 MainFrame.cpp에 있다.
    wxDECLARE_EVENT_TABLE();
};
