// C:\D\PR02_wxWidgets_study\wxwidgets_example\TextEditor\MainFrame.cpp
#include "MainFrame.h"
#include <wx/file.h>
#include <wx/filedlg.h> 

// ============================================================
// 위젯 ID 정의
// ============================================================
// wxWidgets는 각 위젯을 숫자 ID로 구분한다.
// 이벤트 테이블에서 "어떤 버튼이 눌렸는지"를 ID로 판별한다.
// wxID_HIGHEST보다 큰 값을 사용하면 wxWidgets 내부 ID와 충돌하지 않는다.
// ============================================================
enum
{
    ID_Save     = wxID_HIGHEST + 1,  // Save 버튼용 ID
    ID_Clear,                        // Clear 버튼용 ID  (= wxID_HIGHEST + 2)
    ID_FileList                      // ListBox용 ID     (= wxID_HIGHEST + 3)
};

// ============================================================
// 이벤트 테이블 — Windows 메시지가 핸들러에 도달하는 경로
// ============================================================
//
// [전체 흐름]
//
//   사용자가 Save 버튼 클릭
//     │
//     ▼
//   OS가 WM_COMMAND 메시지를 생성해 메시지 큐에 넣음
//     │
//     ▼
//   메시지 루프: GetMessage() → DispatchMessage()
//     │
//     ▼
//   wxWidgets 내부 WNDPROC이 WM_COMMAND를 받음
//   → 컨트롤 ID(ID_Save)와 알림 코드(BN_CLICKED)를 읽어
//     wxCommandEvent(wxEVT_BUTTON) 객체를 생성
//     │
//     ▼
//   이벤트 테이블을 위→아래로 순서대로 탐색
//   → EVT_BUTTON(ID_Save, ...) 항목과 일치
//     │
//     ▼
//   MainFrame::OnSave() 호출  ← 우리가 작성한 코드
//     │
//     ▼
//   OnSave() 반환 → 메시지 루프로 복귀 → 다음 메시지 대기
//
// [주요 Windows 메시지 → wxWidgets 이벤트 변환 대응표]
//
//   WM_COMMAND  (버튼 BN_CLICKED)  → wxEVT_BUTTON   → EVT_BUTTON
//   WM_COMMAND  (리스트 LBN_SELCHANGE) → wxEVT_LISTBOX → EVT_LISTBOX
//   WM_CHAR                        → wxEVT_CHAR
//   WM_KEYDOWN                     → wxEVT_KEY_DOWN
//   WM_PAINT                       → wxEVT_PAINT
//   WM_SIZE                        → wxEVT_SIZE
//   WM_CLOSE                       → wxEVT_CLOSE_WINDOW
//   WM_QUIT                        → 메시지 루프 종료 → 프로그램 종료
//
// ============================================================
wxBEGIN_EVENT_TABLE(MainFrame, wxFrame)
    EVT_BUTTON   (ID_Save,     MainFrame::OnSave)
    EVT_BUTTON   (ID_Clear,    MainFrame::OnClear)
    EVT_LISTBOX  (ID_FileList, MainFrame::OnFileSelected)
wxEND_EVENT_TABLE()


// ============================================================
// MainFrame 생성자
// ============================================================
// OnInit()에서 "new MainFrame()"으로 호출된다.
// 창 자체의 속성 설정 + 내부 위젯 생성 + 레이아웃 배치를 담당한다.
// ============================================================
MainFrame::MainFrame()
    : wxFrame(nullptr,          // 부모 창 없음 (최상위 창)
              wxID_ANY,         // ID는 wxWidgets가 자동 할당
              "Simple Text Editor",
              wxDefaultPosition,
              wxSize(800, 600))
{
    // ----------------------------------------------------------
    // 위젯 생성
    // ----------------------------------------------------------
    // 모든 위젯의 첫 번째 인자 'this'는 부모 창을 뜻한다.
    // 부모가 소멸할 때 자식 위젯도 자동으로 소멸되므로
    // delete를 직접 호출할 필요가 없다.

    // 왼쪽: 파일 목록 리스트박스 (너비 200px 고정, 높이는 창에 맞게 늘어남)
    m_fileList = new wxListBox(this, ID_FileList,
                               wxDefaultPosition, wxSize(200, -1));

    // 오른쪽 상단: 텍스트 편집 영역
    //   wxTE_MULTILINE : 여러 줄 입력 허용
    //   wxTE_RICH2     : 윈도우 RichEdit 컨트롤 사용 (대용량 텍스트 지원)
    m_textCtrl = new wxTextCtrl(this, wxID_ANY, wxEmptyString,
                                wxDefaultPosition, wxDefaultSize,
                                wxTE_MULTILINE | wxTE_RICH2);

    // 오른쪽 하단: 버튼 두 개
    wxButton* btnSave  = new wxButton(this, ID_Save,  "Save");
    wxButton* btnClear = new wxButton(this, ID_Clear, "Clear");

    // ----------------------------------------------------------
    // 레이아웃 (Sizer)
    // ----------------------------------------------------------
    // Sizer는 위젯들의 위치·크기를 창 크기에 맞게 자동으로 조정한다.
    // 직접 좌표를 지정하지 않아도 창을 늘리면 위젯도 같이 늘어난다.
    //
    // 최종 구조:
    //   outerSizer (HORIZONTAL, 여백 8px)
    //     └─ rootSizer (HORIZONTAL)
    //           ├─ m_fileList  (너비 고정)
    //           └─ rightSizer (VERTICAL, 나머지 공간 차지)
    //                 ├─ m_textCtrl (남은 세로 공간 모두 차지)
    //                 └─ btnSizer  (HORIZONTAL, 버튼 두 개)
    //                       ├─ btnSave
    //                       └─ btnClear

    // 버튼 두 개를 가로로 배치
    wxBoxSizer* btnSizer = new wxBoxSizer(wxHORIZONTAL);
    btnSizer->Add(btnSave,  0, wxRIGHT, 8);  // 오른쪽 여백 8px
    btnSizer->Add(btnClear, 0);

    // 텍스트영역 + 버튼행을 세로로 배치
    wxBoxSizer* rightSizer = new wxBoxSizer(wxVERTICAL);
    rightSizer->Add(m_textCtrl, 1, wxEXPAND | wxBOTTOM, 4); // proportion=1: 남은 세로 공간 모두 차지
    rightSizer->Add(btnSizer,   0, wxALIGN_LEFT);            // proportion=0: 버튼 크기만큼만

    // 파일목록 + 오른쪽 영역을 가로로 배치
    wxBoxSizer* rootSizer = new wxBoxSizer(wxHORIZONTAL);
    rootSizer->Add(m_fileList,  0, wxEXPAND | wxRIGHT, 4);  // proportion=0: 너비 고정(200px)
    rootSizer->Add(rightSizer,  1, wxEXPAND);                // proportion=1: 나머지 공간 모두 차지

    // 바깥 여백(8px)을 추가한 최종 Sizer를 창에 적용
    wxBoxSizer* outerSizer = new wxBoxSizer(wxHORIZONTAL);
    outerSizer->Add(rootSizer, 1, wxEXPAND | wxALL, 8);
    SetSizerAndFit(outerSizer);
    SetSize(wxSize(800, 600));  // SetSizerAndFit이 창 크기를 최소화하므로 원래대로 복원

    Centre();  // 모니터 중앙에 창을 배치
}


// ============================================================
// OnSave() — [Save] 버튼 클릭 시 호출됨
// ============================================================
// 흐름:
//   1. 파일 저장 다이얼로그 표시
//   2. 사용자가 경로를 선택하면 텍스트 영역 내용을 그 파일에 기록
//   3. 파일이 목록에 없으면 왼쪽 리스트박스에 추가
// ============================================================
void MainFrame::OnSave(wxCommandEvent& /*event*/)
{
    // OS 기본 "파일 저장" 다이얼로그를 생성한다.
    wxFileDialog dlg(this, "Save file", wxEmptyString, wxEmptyString,
                     "Text files (*.txt)|*.txt|All files (*.*)|*.*",
                     wxFD_SAVE | wxFD_OVERWRITE_PROMPT);  // 덮어쓰기 경고 포함

    // ShowModal(): 사용자가 OK 또는 취소를 누를 때까지 여기서 블로킹된다.
    if (dlg.ShowModal() == wxID_CANCEL)
        return;  // 취소 → 아무것도 하지 않음

    wxString path = dlg.GetPath();  // 선택한 전체 경로 (예: C:\Users\...\note.txt)

    // 파일을 쓰기 모드로 열기
    wxFile file(path, wxFile::write);
    if (!file.IsOpened())
    {
        wxMessageBox("Could not open file for writing:\n" + path,
                     "Error", wxICON_ERROR | wxOK, this);
        return;
    }

    // 텍스트 영역의 전체 내용을 파일에 기록
    file.Write(m_textCtrl->GetValue());
    file.Close();

    // 같은 파일을 두 번 저장해도 목록에 중복 추가되지 않도록 검사
    if (m_filePaths.Index(path) == wxNOT_FOUND)
    {
        m_filePaths.Add(path);                   // 전체 경로를 내부 배열에 저장
        m_fileList->Append(dlg.GetFilename());   // 화면에는 파일명만 표시
    }
}


// ============================================================
// OnClear() — [Clear] 버튼 클릭 시 호출됨
// ============================================================
// 텍스트 입력 영역을 비운다. 파일 목록이나 실제 파일에는 영향 없음.
// ============================================================
void MainFrame::OnClear(wxCommandEvent& /*event*/)
{
    m_textCtrl->Clear();
}


// ============================================================
// OnFileSelected() — 파일 목록에서 항목 클릭 시 호출됨
// ============================================================
// 흐름:
//   1. 선택된 항목의 인덱스로 m_filePaths에서 전체 경로를 얻음
//   2. 해당 파일을 읽어 텍스트 영역에 표시
// ============================================================
void MainFrame::OnFileSelected(wxCommandEvent& /*event*/)
{
    int sel = m_fileList->GetSelection();  // 선택된 항목의 인덱스 (없으면 wxNOT_FOUND)
    if (sel == wxNOT_FOUND)
        return;

    // m_fileList와 m_filePaths는 인덱스가 1:1 대응된다.
    wxString path = m_filePaths[sel];

    // 파일을 읽기 모드로 열기 (기본값이 read)
    wxFile file(path);
    if (!file.IsOpened())
    {
        wxMessageBox("Could not open file:\n" + path,
                     "Error", wxICON_ERROR | wxOK, this);
        return;
    }

    // 파일 전체 내용을 문자열로 읽기
    wxString content;
    file.ReadAll(&content);
    file.Close();

    // 텍스트 영역에 내용을 표시 (기존 내용은 교체됨)
    m_textCtrl->SetValue(content);
}
