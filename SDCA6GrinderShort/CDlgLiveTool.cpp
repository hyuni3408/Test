// CDlgLiveTool.cpp: 구현 파일
//
#include "stdafx.h"
#include "resource.h"
#include "CDlgLiveTool.h"


// CDlgLiveTool 대화 상자

IMPLEMENT_DYNAMIC(CDlgLiveTool, CDialog)

CDlgLiveTool::CDlgLiveTool(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_EASY_TOOL, pParent)
{
	m_lCamID = (long)ELineCamSel::LEFT_VISION;
}

CDlgLiveTool::~CDlgLiveTool()
{
}

void CDlgLiveTool::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);


	DDX_Control(pDX, IDC_BTN_LIVE, m_Btn_Live);
	DDX_Control(pDX, IDC_BTN_STOP, m_Btn_Stop);

	HICON hIcon;
	
	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_EASY_CAMERA);

	m_Btn_Live.SetIcon(hIcon);
	m_Btn_Live.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, RGB(127, 127, 127), TRUE);
	m_Btn_Live.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, RGB(200, 200, 200), TRUE);
	m_Btn_Live.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT,RGB(127, 127, 127), TRUE);
	m_Btn_Live.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, RGB(200, 200, 200), TRUE);
	m_Btn_Live.DrawBorder(true);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON1);

	m_Btn_Stop.SetIcon(hIcon);
	m_Btn_Stop.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT,RGB(127, 127, 127), TRUE);
	m_Btn_Stop.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, RGB(200, 200, 200), TRUE);
	m_Btn_Stop.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT,RGB(127, 127, 127), TRUE);
	m_Btn_Stop.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, RGB(200, 200, 200), TRUE);
	m_Btn_Stop.DrawBorder(true);

}

BEGIN_MESSAGE_MAP(CDlgLiveTool, CDialog)
	ON_BN_CLICKED(IDC_BTN_LIVE, &CDlgLiveTool::OnBnClickedBtnLive)
	ON_BN_CLICKED(IDC_BTN_STOP, &CDlgLiveTool::OnBnClickedBtnStop)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

// CDlgLiveTool 메시지 처리기
void CDlgLiveTool::OnBnClickedBtnLive()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//::SendMessage()
}

void CDlgLiveTool::OnBnClickedBtnStop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

BOOL CDlgLiveTool::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CRect rect;
	GetClientRect(&rect);
	CBrush myBrush(RGB(127, 127, 127));

	CBrush* pOld = pDC->SelectObject(&myBrush);
	BOOL bRes = pDC->PatBlt(0, 0, rect.Width(), rect.Height(), PATCOPY);
	pDC->SelectObject(pOld);
	return bRes;
	
}

HBRUSH CDlgLiveTool::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}

void CDlgLiveTool::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}
