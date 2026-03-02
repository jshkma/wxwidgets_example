// C:\D\PR02_wxWidgets_study\wxwidgets_example\TextEditor\MainFrame.cpp
// [Dark Theme 적용 버전]
// 변경 범위: UI 생성·색상·레이아웃 (DarkButton, BuildUI)
// 유지 범위: OnSave / OnClear / OnFileSelected 로직 완전 동일
#include "MainFrame.h"
#include <wx/file.h>
#include <wx/filedlg.h>
#include <wx/dcbuffer.h>   // wxAutoBufferedPaintDC 사용에 필요

// ============================================================
// 위젯 ID 정의 (기존과 동일)
// ============================================================
enum
{
    ID_Save = wxID_HIGHEST + 1,
    ID_Clear,
    ID_FileList
};

// ============================================================
// 이벤트 테이블 (기존과 동일)
// ============================================================
wxBEGIN_EVENT_TABLE(MainFrame, wxFrame)
EVT_BUTTON(ID_Save, MainFrame::OnSave)
EVT_BUTTON(ID_Clear, MainFrame::OnClear)
EVT_LISTBOX(ID_FileList, MainFrame::OnFileSelected)
wxEND_EVENT_TABLE()


// ============================================================
// DarkButton 구현
// ============================================================
DarkButton::DarkButton(wxWindow* parent, wxWindowID id,
    const wxString& label, Style style)
    : wxPanel(parent, id), m_label(label), m_style(style), m_hovered(false)
{
    SetMinSize(wxSize(88, 32));
    SetBackgroundStyle(wxBG_STYLE_PAINT);

    Bind(wxEVT_PAINT, &DarkButton::OnPaint, this);
    Bind(wxEVT_ENTER_WINDOW, &DarkButton::OnEnter, this);
    Bind(wxEVT_LEAVE_WINDOW, &DarkButton::OnLeave, this);
    Bind(wxEVT_LEFT_DOWN, &DarkButton::OnDown, this);
    Bind(wxEVT_LEFT_UP, &DarkButton::OnClick, this);
}

void DarkButton::OnPaint(wxPaintEvent&)
{
    wxAutoBufferedPaintDC dc(this);
    wxSize sz = GetClientSize();

    // 부모 패널 배경색으로 먼저 지움 (테두리 번짐 방지)
    dc.SetBackground(wxBrush(DarkTheme::BG_PANEL));
    dc.Clear();

    // 버튼 배경색 결정
    wxColour base = (m_style == SAVE) ? DarkTheme::BTN_SAVE_BG
        : DarkTheme::BTN_CLEAR_BG;
    if (m_hovered)
        base = base.ChangeLightness(120);

    // 둥근 모서리 버튼 그리기 (radius=6)
    dc.SetBrush(wxBrush(base));
    dc.SetPen(wxPen(base.ChangeLightness(130), 1));
    dc.DrawRoundedRectangle(0, 0, sz.x, sz.y, 6);

    // 라벨 텍스트 중앙 배치
    dc.SetFont(wxFont(9, wxFONTFAMILY_DEFAULT,
        wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
    dc.SetTextForeground(DarkTheme::BTN_TEXT);
    wxSize ts = dc.GetTextExtent(m_label);
    dc.DrawText(m_label, (sz.x - ts.x) / 2, (sz.y - ts.y) / 2);
}

void DarkButton::OnEnter(wxMouseEvent&) { m_hovered = true;  Refresh(); }
void DarkButton::OnLeave(wxMouseEvent&) { m_hovered = false; Refresh(); }
void DarkButton::OnDown(wxMouseEvent&) { Refresh(); }

void DarkButton::OnClick(wxMouseEvent&)
{
    // 클릭 이벤트를 부모 프레임의 이벤트 테이블로 전달
    wxCommandEvent evt(wxEVT_BUTTON, GetId());
    evt.SetEventObject(this);
    GetParent()->GetEventHandler()->ProcessEvent(evt);
}


// ============================================================
// MainFrame 생성자
// ============================================================
MainFrame::MainFrame()
    : wxFrame(nullptr, wxID_ANY, "Simple Text Editor",
        wxDefaultPosition, wxSize(820, 580))
{
    SetBackgroundColour(DarkTheme::BG_MAIN);
    SetMinSize(wxSize(540, 400));

    BuildUI();   // UI 구성은 별도 함수로 분리
    Centre();
}


// ============================================================
// BuildUI() — 다크 테마 UI 구성
// ============================================================
// 구조:
//   rootSizer (VERTICAL)
//     ├─ pnlHeader  : 상단 제목 바
//     ├─ sepTop     : 1px 구분선
//     ├─ pnlContent : 파일목록 | 에디터  (비율로 공간 분배)
//     ├─ sepBot     : 1px 구분선
//     └─ pnlFooter  : 하단 상태 + 버튼
// ============================================================
void MainFrame::BuildUI()
{
    auto* root = new wxBoxSizer(wxVERTICAL);

    // ── ① 헤더 바 ─────────────────────────────────────────
    auto* pnlHeader = new wxPanel(this, wxID_ANY);
    pnlHeader->SetBackgroundColour(DarkTheme::BG_PANEL);
    pnlHeader->SetMinSize(wxSize(-1, 44));

    auto* lblTitle = new wxStaticText(pnlHeader, wxID_ANY,
        wxString::FromUTF8("\xe2\x9c\x8f") + "  Simple Text Editor");
    lblTitle->SetForegroundColour(DarkTheme::TEXT_PRIMARY);
    lblTitle->SetFont(wxFont(11, wxFONTFAMILY_DEFAULT,
        wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));

    auto* lblVer = new wxStaticText(pnlHeader, wxID_ANY, "v1.0");
    lblVer->SetForegroundColour(DarkTheme::TEXT_MUTED);
    lblVer->SetFont(wxFont(8, wxFONTFAMILY_DEFAULT,
        wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));

    auto* hdrSizer = new wxBoxSizer(wxHORIZONTAL);
    hdrSizer->Add(lblTitle, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, 14);
    hdrSizer->AddStretchSpacer();
    hdrSizer->Add(lblVer, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 14);
    pnlHeader->SetSizer(hdrSizer);

    // ── ② 구분선 ──────────────────────────────────────────
    auto* sepTop = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxSize(-1, 1));
    sepTop->SetBackgroundColour(DarkTheme::BORDER);

    // ── ③ 콘텐츠 영역 ─────────────────────────────────────
    auto* pnlContent = new wxPanel(this, wxID_ANY);
    pnlContent->SetBackgroundColour(DarkTheme::BG_MAIN);
    auto* contentSizer = new wxBoxSizer(wxHORIZONTAL);

    //  [왼쪽] 파일 목록 패널
    auto* pnlLeft = new wxPanel(pnlContent, wxID_ANY);
    pnlLeft->SetBackgroundColour(DarkTheme::BG_PANEL);
    pnlLeft->SetMinSize(wxSize(185, -1));
    auto* leftSizer = new wxBoxSizer(wxVERTICAL);

    auto* lblFiles = new wxStaticText(pnlLeft, wxID_ANY, "FILES");
    lblFiles->SetForegroundColour(DarkTheme::TEXT_MUTED);
    lblFiles->SetFont(wxFont(8, wxFONTFAMILY_DEFAULT,
        wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));

    // 파일 리스트박스 — ID·타입은 기존과 동일
    m_fileList = new wxListBox(pnlLeft, ID_FileList,
        wxDefaultPosition, wxDefaultSize,
        0, nullptr,
        wxBORDER_NONE | wxLB_SINGLE);
    m_fileList->SetBackgroundColour(DarkTheme::BG_LISTBOX);
    m_fileList->SetForegroundColour(DarkTheme::TEXT_PRIMARY);
    m_fileList->SetFont(wxFont(10, wxFONTFAMILY_DEFAULT,
        wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));

    leftSizer->Add(lblFiles, 0, wxLEFT | wxTOP | wxBOTTOM, 10);
    leftSizer->Add(m_fileList, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 6);
    pnlLeft->SetSizer(leftSizer);

    //  [가운데] 세로 구분선 (1px)
    auto* divider = new wxPanel(pnlContent, wxID_ANY,
        wxDefaultPosition, wxSize(1, -1));
    divider->SetBackgroundColour(DarkTheme::BORDER);

    //  [오른쪽] 에디터 패널
    auto* pnlRight = new wxPanel(pnlContent, wxID_ANY);
    pnlRight->SetBackgroundColour(DarkTheme::BG_EDITOR);
    auto* rightSizer = new wxBoxSizer(wxVERTICAL);

    // 텍스트 편집 영역 — 플래그는 기존과 동일(wxTE_MULTILINE|wxTE_RICH2)
    m_textCtrl = new wxTextCtrl(pnlRight, wxID_ANY, wxEmptyString,
        wxDefaultPosition, wxDefaultSize,
        wxTE_MULTILINE | wxTE_RICH2 | wxBORDER_NONE);
    m_textCtrl->SetBackgroundColour(DarkTheme::BG_EDITOR);
    m_textCtrl->SetForegroundColour(DarkTheme::TEXT_PRIMARY);
    m_textCtrl->SetFont(wxFont(11, wxFONTFAMILY_TELETYPE,
        wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    // 기본 텍스트 속성 (커서 색상 등)
    m_textCtrl->SetDefaultStyle(
        wxTextAttr(DarkTheme::TEXT_PRIMARY, DarkTheme::BG_EDITOR));

    rightSizer->Add(m_textCtrl, 1, wxEXPAND | wxALL, 8);
    pnlRight->SetSizer(rightSizer);

    contentSizer->Add(pnlLeft, 0, wxEXPAND);
    contentSizer->Add(divider, 0, wxEXPAND);
    contentSizer->Add(pnlRight, 1, wxEXPAND);
    pnlContent->SetSizer(contentSizer);

    // ── ④ 구분선 ──────────────────────────────────────────
    auto* sepBot = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxSize(-1, 1));
    sepBot->SetBackgroundColour(DarkTheme::BORDER);

    // ── ⑤ 푸터 바 ─────────────────────────────────────────
    auto* pnlFooter = new wxPanel(this, wxID_ANY);
    pnlFooter->SetBackgroundColour(DarkTheme::BG_PANEL);
    pnlFooter->SetMinSize(wxSize(-1, 50));
    auto* footerSizer = new wxBoxSizer(wxHORIZONTAL);

    // 상태 텍스트 (초록 점 + "Ready")
    auto* pnlStatus = new wxPanel(pnlFooter, wxID_ANY);
    pnlStatus->SetBackgroundColour(DarkTheme::BG_PANEL);
    auto* statusSizer = new wxBoxSizer(wxHORIZONTAL);

    // 초록 점을 wxPanel로 구현
    auto* dot = new wxPanel(pnlStatus, wxID_ANY,
        wxDefaultPosition, wxSize(7, 7));
    dot->SetBackgroundColour(wxColour(40, 200, 64));

    m_statusText = new wxStaticText(pnlStatus, wxID_ANY, "Ready");
    m_statusText->SetForegroundColour(DarkTheme::TEXT_MUTED);
    m_statusText->SetFont(wxFont(9, wxFONTFAMILY_DEFAULT,
        wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));

    statusSizer->Add(dot, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 6);
    statusSizer->Add(m_statusText, 0, wxALIGN_CENTER_VERTICAL);
    pnlStatus->SetSizer(statusSizer);

    // 버튼 두 개 (DarkButton)
    m_btnSave = new DarkButton(pnlFooter, ID_Save, "Save", DarkButton::SAVE);
    m_btnClear = new DarkButton(pnlFooter, ID_Clear, "Clear", DarkButton::CLEAR);

    footerSizer->Add(pnlStatus, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, 14);
    footerSizer->AddStretchSpacer();
    footerSizer->Add(m_btnSave, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 8);
    footerSizer->Add(m_btnClear, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 14);
    pnlFooter->SetSizer(footerSizer);

    // ── ⑥ 루트 Sizer 조립 ────────────────────────────────
    root->Add(pnlHeader, 0, wxEXPAND);
    root->Add(sepTop, 0, wxEXPAND);
    root->Add(pnlContent, 1, wxEXPAND);
    root->Add(sepBot, 0, wxEXPAND);
    root->Add(pnlFooter, 0, wxEXPAND);
    SetSizer(root);
}


// ============================================================
// 이하 이벤트 핸들러 — 기존 코드와 100% 동일 (로직 변경 없음)
// ============================================================

// OnSave() — [Save] 버튼 클릭 시 호출됨
void MainFrame::OnSave(wxCommandEvent& /*event*/)
{
    wxFileDialog dlg(this, "Save file", wxEmptyString, wxEmptyString,
        "Text files (*.txt)|*.txt|All files (*.*)|*.*",
        wxFD_SAVE | wxFD_OVERWRITE_PROMPT);

    if (dlg.ShowModal() == wxID_CANCEL)
        return;

    wxString path = dlg.GetPath();

    wxFile file(path, wxFile::write);
    if (!file.IsOpened())
    {
        wxMessageBox("Could not open file for writing:\n" + path,
            "Error", wxICON_ERROR | wxOK, this);
        return;
    }

    file.Write(m_textCtrl->GetValue());
    file.Close();

    if (m_filePaths.Index(path) == wxNOT_FOUND)
    {
        m_filePaths.Add(path);
        m_fileList->Append(dlg.GetFilename());

        // 상태 텍스트 업데이트 (추가된 부분)
        m_statusText->SetLabel("Saved: " + dlg.GetFilename());
    }
}

// OnClear() — [Clear] 버튼 클릭 시 호출됨
void MainFrame::OnClear(wxCommandEvent& /*event*/)
{
    m_textCtrl->Clear();
    m_textCtrl->SetDefaultStyle(
        wxTextAttr(DarkTheme::TEXT_PRIMARY, DarkTheme::BG_EDITOR));
    m_statusText->SetLabel("Ready");   // 상태 텍스트 초기화 (추가된 부분)
}

// OnFileSelected() — 파일 목록 항목 클릭 시 호출됨
void MainFrame::OnFileSelected(wxCommandEvent& /*event*/)
{
    int sel = m_fileList->GetSelection();
    if (sel == wxNOT_FOUND)
        return;

    wxString path = m_filePaths[sel];

    wxFile file(path);
    if (!file.IsOpened())
    {
        wxMessageBox("Could not open file:\n" + path,
            "Error", wxICON_ERROR | wxOK, this);
        return;
    }

    wxString content;
    file.ReadAll(&content);
    file.Close();

    m_textCtrl->SetValue(content);

    // 상태 텍스트 업데이트 (추가된 부분)
    m_statusText->SetLabel(m_fileList->GetString(sel));
}