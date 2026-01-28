
#include "stdafx.h"
#include "SDCA3GrinderShort.h"
#include "FormViewTop.h"
#include "afxdialogex.h"
#include "afxwin.h"




IMPLEMENT_DYNCREATE(CFormViewBar, CRavidFormViewBase)

CFormViewBar::CFormViewBar()
	: CRavidFormViewBase(FORMVIEW_BAR)
{
}

CFormViewBar::~CFormViewBar()
{
}

void CFormViewBar::DoDataExchange(CDataExchange* pDX)
{
	CRavidFormViewBase::DoDataExchange(pDX);

	int nIndex = 0;

	DDX_Control(pDX, BTN_LIGHT, m_btn[nIndex++]);
}



BEGIN_MESSAGE_MAP(CFormViewBar, CRavidFormViewBase)
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CFormViewBar 진단

#ifdef _DEBUG
void CFormViewBar::AssertValid() const
{
	CRavidFormViewBase::AssertValid();
}

#ifndef _WIN32_WCE
void CFormViewBar::Dump(CDumpContext& dc) const
{
	CRavidFormViewBase::Dump(dc);
}
#endif
#endif //_DEBUG

void CFormViewBar::InitBtn()
{
	HICON hIcon;

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_LIGHT);
	m_btn[eBtn_Light].SetIcon(hIcon);
	m_btn[eBtn_Light].SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_btn[eBtn_Light].SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_btn[eBtn_Light].SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_btn[eBtn_Light].SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);
}

void CFormViewBar::OnInitialUpdate()
{
	CRavidFormViewBase::OnInitialUpdate();

	//CreateLightCtrl();
	InitBtn();
}

void CFormViewBar::OnDestroy()
{
	DestroyLightCtrl();

	CRavidFormViewBase::OnDestroy();
}

long CFormViewBar::GetCamID()
{
	long lObjID = 0;
	long lCamID = 0;

	lObjID = GetObjectID();

	switch (lObjID)
	{
	case eView_LeftBar:
	{
		lCamID = (long)ELineCamSel::LEFT_VISION;
		break;
	}
	case eView_RightBar:
	{
		lCamID = (long)ELineCamSel::RIGHT_VISION;
		break;
	}
	default:
		lCamID = -1;
		break;
	}

	return lCamID;
}

bool CFormViewBar::CreateLightCtrl()
{
	//long lObjID = 0;
	long lCamID = 0;
	bool bRet = false;
	long eCam = 0;

	do
	{
		lCamID = GetCamID();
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

bool CFormViewBar::DestroyLightCtrl()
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

void CFormViewBar::PopupLightCtrl()
{
	//Light Ctrl 생성
	if (CreateLightCtrl() == true)
	{
		if (!m_pDlgLightCtrl->IsWindowVisible())
		{
			m_pDlgLightCtrl->UpdateTitleString();
			m_pDlgLightCtrl->LoadLightValue((ELineCamSel)GetCamID());
			m_pDlgLightCtrl->CenterWindow();
			m_pDlgLightCtrl->ShowWindow(SW_SHOW);
		}

		//영상을 찍기 위해
		CEventHandlerMain *pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));

		pHandlerMain->SetInspectFlag(0, true);
		pHandlerMain->SetInspectFlag(1, true);

		pHandlerMain->SetSeqGrab(true);
	}
}

void CFormViewBar::OnSize(UINT nType, int cx, int cy)
{
	cx = 0;
	cy = 0;

	CRavidFormViewBase::OnSize(nType, cx, cy);
}



BOOL CFormViewBar::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	DWORD		cmdID, notiMsg;

	cmdID = LOWORD(wParam);
	notiMsg = HIWORD(wParam);

	if (notiMsg == BN_CLICKED)
	{
		switch (cmdID)
		{
		case BTN_LIGHT:
		{
			PopupLightCtrl();
			break;
		}
		}
	}

	return CRavidFormViewBase::OnCommand(wParam, lParam);
}
