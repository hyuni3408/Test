// CDlgEasyTool.cpp: 구현 파일
//
#include "stdafx.h"
#include "resource.h"
#include "CDlgEasyTool.h"


// CDlgEasyTool 대화 상자

IMPLEMENT_DYNAMIC(CDlgEasyTool, CDialog)

CDlgEasyTool::CDlgEasyTool(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_EASY_TOOL, pParent)
{
	m_lCamID = (long)ELineCamSel::LEFT_VISION;
}

CDlgEasyTool::~CDlgEasyTool()
{
}

void CDlgEasyTool::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);


	DDX_Control(pDX, IDC_BTN_CAMERA, m_Btn_Camera);
	DDX_Control(pDX, IDC_BTN_LIGHT, m_Btn_Light);
	DDX_Control(pDX, IDC_BTN_SETTING, m_Btn_Setting);

	HICON hIcon;
	
	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_EASY_CAMERA);

	m_Btn_Camera.SetIcon(hIcon);
	m_Btn_Camera.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, RGB(127, 127, 127), TRUE);
	m_Btn_Camera.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, RGB(200, 200, 200), TRUE);
	m_Btn_Camera.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT,RGB(127, 127, 127), TRUE);
	m_Btn_Camera.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, RGB(200, 200, 200), TRUE);
	m_Btn_Camera.DrawBorder(true);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_EASY_LIGHT);

	m_Btn_Light.SetIcon(hIcon);
	m_Btn_Light.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT,RGB(127, 127, 127), TRUE);
	m_Btn_Light.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, RGB(200, 200, 200), TRUE);
	m_Btn_Light.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT,RGB(127, 127, 127), TRUE);
	m_Btn_Light.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, RGB(200, 200, 200), TRUE);
	m_Btn_Light.DrawBorder(true);
	
	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_EASY_SETTING);

	m_Btn_Setting.SetIcon(hIcon);
	m_Btn_Setting.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT,RGB(127, 127, 127), TRUE);
	m_Btn_Setting.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, RGB(200, 200, 200), TRUE);
	m_Btn_Setting.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT,RGB(127, 127, 127), TRUE);
	m_Btn_Setting.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, RGB(200, 200, 200), TRUE);
	m_Btn_Setting.DrawBorder(true);

}

BEGIN_MESSAGE_MAP(CDlgEasyTool, CDialog)
	ON_BN_CLICKED(IDC_BTN_CAMERA, &CDlgEasyTool::OnBnClickedBtnCamera)
	ON_BN_CLICKED(IDC_BTN_LIGHT, &CDlgEasyTool::OnBnClickedBtnLight)
	ON_BN_CLICKED(IDC_BTN_SETTING, &CDlgEasyTool::OnBnClickedBtnSetting)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

// CDlgEasyTool 메시지 처리기
void CDlgEasyTool::OnBnClickedBtnCamera()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//::SendMessage()
	if (CSequenceManager::IsRunning())
	{
		CUIManager::RunRavidNotification(_T("자동 운전 중에는 사용 할수 없습니다."), ERavidNotificationType_Error, ERavidModalType_Modeless);
		return;
	}

	int nChekc = 0;

	nChekc = GetObjectID();


	m_pParentWnd->GetParentFrame()->ActivateFrame();
	m_pParentWnd->SendMessage(UM_EASYTOOL_CAMERA);

	//PopupLiveWnd();
}

void CDlgEasyTool::OnBnClickedBtnLight()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	PopupLightCtrl();
}

void CDlgEasyTool::OnBnClickedBtnSetting()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//::SendMessage()
	PopupPropertyWnd();
}

BOOL CDlgEasyTool::OnEraseBkgnd(CDC* pDC)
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

HBRUSH CDlgEasyTool::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}

bool CDlgEasyTool::CreateLightCtrl()
{
	//long lObjID = 0;
	long lCamID = 0;
	bool bRet = false;
	long eCam = 0;

	do
	{
		lCamID = GetObjectID();
		if (lCamID != -1)
		{
			if (!m_pDlgLightCtrl)
				m_pDlgLightCtrl = new CDlgLightCtrl();

			if (m_pDlgLightCtrl->GetSafeHwnd() == NULL)
				m_pDlgLightCtrl->Create(IDD_DLG_LIGHT_CTRL, this);

			m_pDlgLightCtrl->SetDeviceCamID((ELineCamSel)lCamID);
			bRet = true;
		}
	} while (false);

	return bRet;
}

bool CDlgEasyTool::DestroyLightCtrl()
{
	if (m_pDlgLightCtrl)
	{
		m_pDlgLightCtrl->DestroyWindow();
		delete m_pDlgLightCtrl;
		m_pDlgLightCtrl = nullptr;

		return true;
	}

	return false;
}

void CDlgEasyTool::PopupLightCtrl()
{
	//Light Ctrl 생성
	if (CSequenceManager::IsRunning())
	{
		CUIManager::RunRavidNotification(_T("자동 운전 중에는 사용 할수 없습니다."), ERavidNotificationType_Error, ERavidModalType_Modeless);
		return;
	}

	if (CreateLightCtrl() == true)
	{
		if (!m_pDlgLightCtrl->IsWindowVisible())
		{
			m_pDlgLightCtrl->UpdateTitleString();
			m_pDlgLightCtrl->LoadLightValue((ELineCamSel)GetObjectID());
			m_pDlgLightCtrl->CenterWindow();
			m_pDlgLightCtrl->ShowWindow(SW_SHOW);
		}

		//영상을 찍기 위해
		CEventHandlerMain* pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));

		pHandlerMain->SetInspectFlag(0, true);
		pHandlerMain->SetInspectFlag(1, true);

		pHandlerMain->SetSeqGrab(true);
	}
}

bool CDlgEasyTool::CreatePropertyWnd()
{
	long lCamID = 0;
	bool bRet = false;
	long eCam = 0;

	do
	{
		lCamID = GetObjectID();
		if (lCamID != -1)
		{
			if (!m_pDlgPropertWnd)
				m_pDlgPropertWnd = new CDlgPropertyWnd();

			if (m_pDlgPropertWnd->GetSafeHwnd() == NULL)
				m_pDlgPropertWnd->Create(DLG_PROPERTY_WND, this);
			m_pDlgPropertWnd->SetObjectID(lCamID);
#ifdef DF_PG_SHORT
			m_pDlgPropertWnd->SetObjectID(lCamID);
#endif

			bRet = true;
		}
	} while (false);

	return bRet;
}

bool CDlgEasyTool::DestroyPropertyWnd()
{
	if (m_pDlgPropertWnd)
	{
		m_pDlgPropertWnd->DestroyWindow();
		delete m_pDlgPropertWnd;
		m_pDlgPropertWnd = nullptr;

		return true;
	}
	return false;
}

void CDlgEasyTool::PopupPropertyWnd()
{
	if (CreatePropertyWnd() == true)
	{
		if (!m_pDlgPropertWnd->IsWindowVisible())
		{
			//m_pDlgPropertWnd->UpdateTitleString();

			m_pDlgPropertWnd->CenterWindow();
			m_pDlgPropertWnd->UpdateTitle();
			m_pDlgPropertWnd->UpdateParameter();
			m_pDlgPropertWnd->ShowWindow(SW_SHOW);
		}
	}
}

void CDlgEasyTool::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	DestroyLightCtrl();
	DestroyPropertyWnd();
}
