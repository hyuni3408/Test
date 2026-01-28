
#include "stdafx.h"
#include "SDCA6GrinderShort.h"
#include "FormViewTop.h"
#include "afxdialogex.h"
#include "afxwin.h"

IMPLEMENT_DYNCREATE(CFormViewTop, CRavidFormViewBase)

CFormViewTop::CFormViewTop()
	: CRavidFormViewBase(IDD_FORM_VIEW_TOP)
{
}

CFormViewTop::~CFormViewTop()
{
}

void CFormViewTop::DoDataExchange(CDataExchange* pDX)
{
	CRavidFormViewBase::DoDataExchange(pDX);

	int nIndex = 0;

	DDX_Control(pDX, IDC_BTN_TOP_START, m_btn[nIndex++]);
	DDX_Control(pDX, IDC_BTN_TOP_STOP, m_btn[nIndex++]);
	DDX_Control(pDX, IDC_BTN_TOP_MODEL, m_btn[nIndex++]);
	DDX_Control(pDX, IDC_BTN_TOP_LOGIN, m_btn[nIndex++]);
	DDX_Control(pDX, IDC_BTN_TOP_LOG, m_btn[nIndex++]);
	DDX_Control(pDX, IDC_BTN_TOP_DEVICE, m_btn[nIndex++]);
	DDX_Control(pDX, IDC_BTN_TOP_LIGHT, m_btn[nIndex++]);

	nIndex = 0;
	DDX_Control(pDX, IDC_STATIC_PROGRAM_NAME, m_lbTitle[nIndex++]);
	DDX_Control(pDX, IDC_STATIC_PROGRAM_VER, m_lbTitle[nIndex++]);

	nIndex = 0;
	DDX_Control(pDX, IDC_LIST_STATUS_CAMERA, m_lCtrl[nIndex++]);
	DDX_Control(pDX, IDC_LIST_STATUS_LIGHT, m_lCtrl[nIndex++]);
	DDX_Control(pDX, IDC_LIST_STATUS_DEVICE, m_lCtrl[nIndex++]);

	DDX_Control(pDX, IDC_GIF, m_gif);

	DDX_Control(pDX, IDC_PROGRESS_CPU, m_ctrlProgress[eProgressPcStatus_CPU]);
	DDX_Control(pDX, IDC_PROGRESS_RAM, m_ctrlProgress[eProgressPcStatus_RAM]);
	DDX_Control(pDX, IDC_PROGRESS_C, m_ctrlProgress[eProgressPcStatus_C]);
	DDX_Control(pDX, IDC_PROGRESS_D, m_ctrlProgress[eProgressPcStatus_D]);
}



BEGIN_MESSAGE_MAP(CFormViewTop, CRavidFormViewBase)
	ON_WM_TIMER()
	ON_WM_DESTROY()

	ON_BN_CLICKED(IDC_BTN_TOP_START, &CFormViewTop::OnBtnClickedStart)
	ON_BN_CLICKED(IDC_BTN_TOP_STOP, &CFormViewTop::OnBtnClickedStop)
	ON_BN_CLICKED(IDC_BTN_TOP_MODEL, &CFormViewTop::OnBtnClickedModel)
	ON_BN_CLICKED(IDC_BTN_TOP_LOGIN, &CFormViewTop::OnBtnClickedLogin)
	ON_BN_CLICKED(IDC_BTN_TOP_LOG, &CFormViewTop::OnBtnClickedLog)
	ON_BN_CLICKED(IDC_BTN_TOP_DEVICE, &CFormViewTop::OnBtnClickedDevice)
	ON_BN_CLICKED(IDC_BTN_TOP_LIGHT, &CFormViewTop::OnBtnClickedLight)

	//ON_STN_DBLCLK(IDC_STATIC_PROGRAM_VER, &CFormViewTop::OnClickedStaticVersion)

	ON_WM_LBUTTONDBLCLK()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BUTTON_LOAD_IMAGE, &CFormViewTop::OnBnClickedButtonLoadImage)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_IMAGE2, &CFormViewTop::OnBnClickedButtonLoadImage2)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_IMAGE3, &CFormViewTop::OnBnClickedButtonLoadImage3)
END_MESSAGE_MAP()


// CFormViewTop 진단

#ifdef _DEBUG
void CFormViewTop::AssertValid() const
{
	CRavidFormViewBase::AssertValid();
}

#ifndef _WIN32_WCE
void CFormViewTop::Dump(CDumpContext& dc) const
{
	CRavidFormViewBase::Dump(dc);
}
#endif
#endif //_DEBUG




void CFormViewTop::InitDeviceList()
{
	m_imgListSatus.Create(20, 20, ILC_COLOR8 | ILC_MASK, 4, 0);
	m_imgListSatus.Add(AfxGetApp()->LoadIcon(IDI_ICON_OFF));
	m_imgListSatus.Add(AfxGetApp()->LoadIcon(IDI_ICON_ON));

	CRect cRect;

	m_lCtrl[eList_Camera].SetImageList(&m_imgListSatus, LVSIL_SMALL);
	m_lCtrl[eList_Light].SetImageList(&m_imgListSatus, LVSIL_SMALL);
	m_lCtrl[eList_TcpIp].SetImageList(&m_imgListSatus, LVSIL_SMALL);

	m_lCtrl[eList_Camera].ShowScrollBar(0, FALSE);
	m_lCtrl[eList_Camera].ShowScrollBar(1, FALSE);

}

void CFormViewTop::InitBtn()
{
	HICON hIcon;

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON2);
	m_btn[eBtn_Start].SetFont(&m_fontLabel);
	m_btn[eBtn_Start].SetIcon(hIcon);
	m_btn[eBtn_Start].SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_btn[eBtn_Start].SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_btn[eBtn_Start].SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_btn[eBtn_Start].SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON1);
	m_btn[eBtn_Stop].SetFont(&m_fontLabel);
	m_btn[eBtn_Stop].SetIcon(hIcon);
	m_btn[eBtn_Stop].SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_btn[eBtn_Stop].SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_btn[eBtn_Stop].SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_btn[eBtn_Stop].SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_RECIPE);
	m_btn[eBtn_Model].SetFont(&m_fontLabel);
	m_btn[eBtn_Model].SetIcon(hIcon);
	m_btn[eBtn_Model].SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_btn[eBtn_Model].SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_btn[eBtn_Model].SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_btn[eBtn_Model].SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_LOGIN);
	m_btn[eBtn_Login].SetFont(&m_fontLabel);
	m_btn[eBtn_Login].SetIcon(hIcon);
	m_btn[eBtn_Login].SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_btn[eBtn_Login].SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_btn[eBtn_Login].SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_btn[eBtn_Login].SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_MAGAZINE);
	m_btn[eBtn_Log].SetFont(&m_fontLabel);
	m_btn[eBtn_Log].SetIcon(hIcon);
	m_btn[eBtn_Log].SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_btn[eBtn_Log].SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_btn[eBtn_Log].SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_btn[eBtn_Log].SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_SETTING);
	m_btn[eBtn_Device].SetFont(&m_fontLabel);
	m_btn[eBtn_Device].SetIcon(hIcon);
	m_btn[eBtn_Device].SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_btn[eBtn_Device].SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_btn[eBtn_Device].SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_btn[eBtn_Device].SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_LIGHT);
	m_btn[eBtn_Light].SetFont(&m_fontLabel);
	m_btn[eBtn_Light].SetIcon(hIcon);
	m_btn[eBtn_Light].SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_btn[eBtn_Light].SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_btn[eBtn_Light].SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_btn[eBtn_Light].SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

}

void CFormViewTop::InitProgress()
{
	for (int i = 0; i < eProgressPcStatus_Count; i++)
	{
		m_ctrlProgress[i].SetRange(0, 100);
		m_ctrlProgress[i].SetBarColor(RGB(29, 219, 22));
		m_ctrlProgress[i].SetPos(0);
	}
}

void CFormViewTop::InitTitle()
{
	for (int i = 0; i < eTitle_Count; i++)
	{
		m_lbTitle[i].SetTextColor(BLACK);
		m_lbTitle[i].SetBkColor(WHITE);

		if (i == eTitle_Name)
		{
			m_lbTitle[i].SetFont(&m_fontLabel);
			//m_lbTitle[i].SetFontSize(18);
			m_lbTitle[i].SetText(_T("SDC A6 E-I Short"));
		}
		else
		{
			CString strVer;
			m_lbTitle[i].SetFont(&m_fontData);
			//m_lbTitle[i].SetFontSize(15);
#ifdef _DEBUG
			strVer.Format(_T("Ver: %s_d"), &(*theApp.GetVerStr()));
#else
			strVer.Format(_T("Ver: %s"), &(*theApp.GetVerStr()));
#endif
			m_lbTitle[i].SetWindowText(strVer);
		}
	}
}

void CFormViewTop::GetProgressColor(double dblUsage, COLORREF& ForeColour, COLORREF& BkColour, COLORREF& TextForeColour, COLORREF& TextBkColour)
{
	if (dblUsage > 80)
	{
		ForeColour = RGB(255, 0, 0);
		BkColour = RGB(255, 255, 255);
		TextBkColour = RGB(255, 255, 255);
		TextForeColour = RGB(0, 0, 0);
	}
	else
	{
		ForeColour = RGB(0, 255, 0);
		BkColour = RGB(255, 255, 255);
		TextBkColour = RGB(0, 0, 0);
		TextForeColour = RGB(0, 0, 0);
	}
}

void CFormViewTop::UpdateProgress(int nID, double dblUsage, CString strHeader)
{
	CString strUsage = _T("");
	COLORREF ForeColour;
	COLORREF BkColour;
	COLORREF TextForeColour;
	COLORREF TextBkColour;

	GetProgressColor(dblUsage, ForeColour, BkColour, TextForeColour, TextBkColour);
	strUsage.Format(_T("%s : %02.1f%%"), strHeader, dblUsage);

	m_ctrlProgress[nID].SetForeColour(ForeColour);
	m_ctrlProgress[nID].SetBkColour(BkColour);
	m_ctrlProgress[nID].SetTextForeColour(TextForeColour);
	m_ctrlProgress[nID].SetTextBkColour(TextBkColour);
	m_ctrlProgress[nID].SetPos((int)dblUsage);
	m_ctrlProgress[nID].SetText(strUsage);
	m_ctrlProgress[nID].Invalidate();
}

void CFormViewTop::UpdatePcStatus()
{
	MakeViewThreadDisplayer(pDisp)
	{
		double dblUsage = 0. ;

		dblUsage = m_pcStats.GetCPUUsage();
		UpdateProgress(eProgressPcStatus_CPU, dblUsage, _T("CPU"));

		dblUsage = m_pcStats.GetMemoryUsage();
		UpdateProgress(eProgressPcStatus_RAM, dblUsage, _T("RAM"));

		dblUsage = m_pcStats.GetDriveUsage(_T("C:"));
		UpdateProgress(eProgressPcStatus_C, dblUsage, _T("C"));

		dblUsage = m_pcStats.GetDriveUsage(_T("D:"));
		UpdateProgress(eProgressPcStatus_D, dblUsage, _T("D"));
	};
	AddThreadDisplayer(pDisp);
}

void CFormViewTop::UpdateDeviceStatus()
{

	bool bStatus = false;
	bool bStatus2 = false;
	bool bDiff = false;
	CString strDevice;

	//check
	for (int i = 0; i < (int)ELineCamSel::LINE_VISONCOUNT; i++)
	{
		CDeviceEuresysGrablinkFull* pCamera = dynamic_cast<CDeviceEuresysGrablinkFull*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceEuresysGrablinkFull), i));
		strDevice.Format(_T("%s"), GetCameraName(i));

		if (pCamera)
		{
			bStatus = pCamera->IsInitialized();
			if (bStatus != m_bCamStatus[i])
			{
				bDiff = true;
				if (m_bFirst == false)
				{
					if (bStatus == false)
						SetAlarm(EErrorPart_Hardware, EErrorHardwareNo_00);
					else
						SetAlarm(EErrorPart_Hardware, EErrorHardwareNo_01);

				}

				break;
			}
		}
	}

	//change
	if (bDiff == true)
	{
		m_lCtrl[eList_Camera].DeleteAllItems();
		for (int i = 0; i < (int)ELineCamSel::LINE_VISONCOUNT; i++)
		{
			CDeviceEuresysGrablinkFull* pCamera = dynamic_cast<CDeviceEuresysGrablinkFull*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceEuresysGrablinkFull), i));
			strDevice.Format(_T("%s"), GetCameraName(i));

			if (pCamera)
			{
				bStatus = pCamera->IsInitialized();
				m_bCamStatus[i] = bStatus;
				m_lCtrl[eList_Camera].InsertItem(i, strDevice, bStatus);
				m_lCtrl[eList_Camera].Invalidate();
			}
		}
		bDiff = false;
	}

	CDeviceRS232C* pLightCtrl = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), 0));
	if (pLightCtrl)
	{
		strDevice.Format(_T("%s"), GetLightCtrlName(0));
		bStatus = pLightCtrl->IsInitialized();
		if (bStatus != m_bDeviceStatus[eDevice_LightCtrl])
		{
			if (m_bFirst == false)
			{
				if (bStatus == false)
					SetAlarm(EErrorPart_Hardware, EErrorHardwareNo_02);
				else
					SetAlarm(EErrorPart_Hardware, EErrorHardwareNo_03);

			}
			m_bDeviceStatus[eDevice_LightCtrl] = bStatus;

			m_lCtrl[eList_Light].DeleteItem(eDevice_LightCtrl);
			m_lCtrl[eList_Light].InsertItem(eDevice_LightCtrl, strDevice, bStatus);
			m_lCtrl[eList_Light].Invalidate();

		}
	}

	//check
	for (int i = 0; i < 4; i++)
	{
		CDeviceTcpClient* pClient = dynamic_cast<CDeviceTcpClient*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceTcpClient), i));
		strDevice.Format(_T("%s"), GetTcpIpName(i));

		if (pClient)
		{
			bStatus = pClient->IsInitialized();

			if (bStatus != m_bDeviceStatus[eDevice_TCP1 + i])
			{
				bDiff = true;
				if (m_bFirst == false)
				{
					if (bStatus == false)
						SetAlarm(EErrorPart_Hardware, EErrorHardwareNo_06);
					else
						SetAlarm(EErrorPart_Hardware, EErrorHardwareNo_07);
				}
				break;
			}
		}
	}

	//Change
	if (bDiff == true)
	{
		m_lCtrl[eList_TcpIp].DeleteAllItems();
		for (int i = 0; i < 4; i++)
		{
			CDeviceTcpClient* pClient = dynamic_cast<CDeviceTcpClient*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceTcpClient), i));
			strDevice.Format(_T("%s"), GetTcpIpName(i));

			if (pClient)
			{
				bStatus = pClient->IsInitialized();
				m_bDeviceStatus[eDevice_TCP1 + i] = bStatus;
				m_lCtrl[eList_TcpIp].InsertItem(i, strDevice, bStatus);
				m_lCtrl[eList_TcpIp].Invalidate();
			}
		}
		bDiff = false;
	}

	if (m_bFirst == true)
		m_bFirst = false;
}

void CFormViewTop::UpdateUserStatus()
{

	HICON hIcon;
	EUserType UserType = CAuthorityManager::GetCurrentUserType();

	switch (UserType)
	{
	case Ravid::Framework::EUserType_NotLoggedOn:
		hIcon = AfxGetApp()->LoadIcon(IDI_ICON_LOGIN);
		m_btn[eBtn_Login].SetIcon(hIcon);
		break;
	case Ravid::Framework::EUserType_Normal:
		hIcon = AfxGetApp()->LoadIcon(IDI_ICON_USER);
		m_btn[eBtn_Login].SetIcon(hIcon);

		break;
	case Ravid::Framework::EUserType_PowerUser:
		hIcon = AfxGetApp()->LoadIcon(IDI_ICON_USER_OP);
		m_btn[eBtn_Login].SetIcon(hIcon);
		break;
	case Ravid::Framework::EUserType_Administrator:
		hIcon = AfxGetApp()->LoadIcon(IDI_ICON_USER_ENG);
		m_btn[eBtn_Login].SetIcon(hIcon);
		break;

	case Ravid::Framework::EUserType_Developer:
	case Ravid::Framework::EUserType_Root:
		hIcon = AfxGetApp()->LoadIcon(IDI_ICON_USER_DEV);
		m_btn[eBtn_Login].SetIcon(hIcon);
		break;

	default:
		break;
	}
}

void CFormViewTop::SequenceCheck()
{
	CUIManager::ShowMainFrameToolBar(CUIManager::IsVisibleImageProcessingTool());
	
	if (m_bGIFFlag)
	{
		HICON hIcon;

		if (CSequenceManager::IsRunning())
		{
			hIcon = AfxGetApp()->LoadIcon(IDI_ICON_START);
			m_btn[eBtn_Start].SetIcon(hIcon);

			hIcon = AfxGetApp()->LoadIcon(IDI_ICON1);
			m_btn[eBtn_Stop].SetIcon(hIcon);

			m_gif.Load(_T("res\\icon\\PROGRESS_2.gif"));
			m_gif.SetBkColor(WHITE);
			m_gif.Draw();

			m_btn[eBtn_Stop].SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
			m_btn[eBtn_Stop].SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
			m_btn[eBtn_Stop].SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
			m_btn[eBtn_Stop].SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

			m_btn[eBtn_Start].SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, LIME, TRUE);
			m_btn[eBtn_Start].SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, LIME, TRUE);
			m_btn[eBtn_Start].SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
			m_btn[eBtn_Start].SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

		}
		else
		{

			hIcon = AfxGetApp()->LoadIcon(IDI_ICON2);
			m_btn[eBtn_Start].SetIcon(hIcon);

			hIcon = AfxGetApp()->LoadIcon(IDI_ICON_STOP);
			m_btn[eBtn_Stop].SetIcon(hIcon);

			m_gif.Load(_T("res\\icon\\PROGRESS_3.gif"));
			m_gif.SetBkColor(WHITE);
			m_gif.Draw();

			m_btn[eBtn_Start].SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
			m_btn[eBtn_Start].SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
			m_btn[eBtn_Start].SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
			m_btn[eBtn_Start].SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

			m_btn[eBtn_Stop].SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, LIGHTRED, TRUE);
			m_btn[eBtn_Stop].SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, LIGHTRED, TRUE);
			m_btn[eBtn_Stop].SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, WHITE, TRUE);
			m_btn[eBtn_Stop].SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, WHITE, TRUE);
		}

		m_bGIFFlag = false;
	}
}


void CFormViewTop::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch (nIDEvent)
	{
	case eTimer_PC_Status:
		UpdatePcStatus();
		UpdateDeviceStatus();
		break;

	case eTimer_Btn_Status:
		UpdateUserStatus();
		break;
	case eTimer_Seq_Status:
		SequenceCheck();
		break;
	}
	CRavidFormViewBase::OnTimer(nIDEvent);
}


void CFormViewTop::OnInitialUpdate()
{
	CRavidFormViewBase::OnInitialUpdate();

#pragma region Create Font
	m_fontLabel.CreateFont(
		18,						// 글자높이
		9,						// 글자너비
		0,						// 출력각도
		0,						// 기준 선에서의각도
		FW_HEAVY,				// 글자굵기
		FALSE,					// Italic 적용여부
		FALSE,                  // 밑줄적용여부
		FALSE,					// 취소선적용여부
		DEFAULT_CHARSET,		// 문자셋종류
		OUT_DEFAULT_PRECIS,		// 출력정밀도
		CLIP_DEFAULT_PRECIS,	// 클리핑정밀도
		DEFAULT_QUALITY,		// 출력문자품질
		DEFAULT_PITCH,			// 글꼴Pitch
		_T("Century Gothic")		// 글꼴
	);

	m_fontValue.CreateFont(
		15,						// 글자높이
		7,						// 글자너비
		0,						// 출력각도
		0,						// 기준 선에서의각도
		FW_SEMIBOLD,				// 글자굵기
		FALSE,					// Italic 적용여부
		FALSE,                  // 밑줄적용여부
		FALSE,					// 취소선적용여부
		DEFAULT_CHARSET,		// 문자셋종류
		OUT_DEFAULT_PRECIS,		// 출력정밀도
		CLIP_DEFAULT_PRECIS,	// 클리핑정밀도
		DEFAULT_QUALITY,		// 출력문자품질
		DEFAULT_PITCH,			// 글꼴Pitch
		_T("Century Gothic")		// 글꼴
	);


	m_fontData.CreateFont(
		15,						// 글자높이
		7,						// 글자너비
		0,						// 출력각도
		0,						// 기준 선에서의각도
		FW_NORMAL,				// 글자굵기
		FALSE,					// Italic 적용여부
		FALSE,                  // 밑줄적용여부
		FALSE,					// 취소선적용여부
		DEFAULT_CHARSET,		// 문자셋종류
		OUT_DEFAULT_PRECIS,		// 출력정밀도
		CLIP_DEFAULT_PRECIS,	// 클리핑정밀도
		DEFAULT_QUALITY,		// 출력문자품질
		DEFAULT_PITCH,			// 글꼴Pitch
		_T("Century Gothic")		// 글꼴
	);
#pragma endregion

	InitTitle();
	InitBtn();
	InitProgress();
	InitDeviceList();

	SetTimer(eTimer_PC_Status, 500, nullptr);
	SetTimer(eTimer_Btn_Status, 500, nullptr);
	SetTimer(eTimer_Seq_Status, 1000, nullptr);

	m_gif.Load(GIF_PATH);
	m_gif.SetBkColor(WHITE);
	m_gif.Draw();

}


void CFormViewTop::OnDestroy()
{
	m_imgListSatus.DeleteImageList();

	KillTimer(eTimer_PC_Status);
	KillTimer(eTimer_Btn_Status);

	CRavidFormViewBase::OnDestroy();
}

void CFormViewTop::OnClickedStaticVersion()
{
	if (!CUIManager::IsShowMainFrameToolBar())
		CUIManager::ShowMainFrameToolBar(true);
	else
		CUIManager::ShowMainFrameToolBar(false);
}

void CFormViewTop::OnBtnClickedStart()
{
	CSequenceManager::Run();

	m_bGIFFlag = true;
}

void CFormViewTop::RunStart()
{
	CSequenceManager::Run();
	
	m_bGIFFlag = true;
}

void CFormViewTop::OnBtnClickedStop()
{
	CSequenceManager::Stop();

	m_bGIFFlag = true;
}

void CFormViewTop::RunStop()
{
	CSequenceManager::Stop();

	m_bGIFFlag = true;
}


void CFormViewTop::OnBtnClickedModel()
{
	CRavidMainFrameToolBarHandler toolbar;

	toolbar.OpenModelManager();
}

void CFormViewTop::OnBtnClickedLogin()
{
	CRavidMainFrameToolBarHandler* pRavidMainFrame = dynamic_cast<CRavidMainFrameToolBarHandler*>(AfxGetMainWnd());

	CAuthorityManager::GetCurrentUserType() == EUserType_NotLoggedOn ? pRavidMainFrame->LogIn() : pRavidMainFrame->LogOut();
}

void CFormViewTop::OnBtnClickedLog()
{
	CRavidMainFrame tool;
	CRavidMainFrameToolBarHandler toolbar;

	if (!tool.IsVisibleLogViewer())
		toolbar.OpenLogViewer();
	else
		toolbar.CloseLogViewer();

}

void CFormViewTop::OnBtnClickedDevice()
{
	CRavidMainFrameToolBarHandler toolbar;
	toolbar.OpenDeviceManager();
}

void CFormViewTop::OnBtnClickedLight()
{

}

CString CFormViewTop::LoadFoldInfo()
{
	CString strPath;

	PIDLIST_ABSOLUTE pidlBrowse;
	TCHAR       pszPathname[MAX_PATH];
	BROWSEINFO  BrInfo;

	BrInfo.hwndOwner = GetSafeHwnd();
	BrInfo.pidlRoot = NULL;

	memset(&BrInfo, 0, sizeof(BrInfo));
	BrInfo.pszDisplayName = pszPathname;
	BrInfo.lpszTitle = _T("Select Directory");
	BrInfo.ulFlags = BIF_RETURNONLYFSDIRS;
	pidlBrowse = ::SHBrowseForFolder(&BrInfo);
	if (pidlBrowse != NULL)
	{
		SHGetPathFromIDList(pidlBrowse, pszPathname);
	}

	strPath.Format(_T("%s"), pszPathname);

	return strPath;
}

void CFormViewTop::OnSize(UINT nType, int cx, int cy)
{
	cx = 0;
	cy = 0;

	CRavidFormViewBase::OnSize(nType, cx, cy);
}

void CFormViewTop::OnBnClickedButtonLoadImage()
{
	CEventHandlerMain* pEventMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	if (!pEventMain)
		return;

	CString strPath = LoadFoldInfo();
	pEventMain->LoadImageInfo(0, strPath);
}


void CFormViewTop::OnBnClickedButtonLoadImage2()
{
	CEventHandlerMain* pEventMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	if (!pEventMain)
		return;

	CString strPath = LoadFoldInfo();
	pEventMain->LoadImageInfo(1, strPath);
}


void CFormViewTop::OnBnClickedButtonLoadImage3()
{
	CEventHandlerMain* pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));

	if(CAuthorityManager::GetCurrentUserType() == EUserType_Root)
		pHandlerMain->WriteInterface(EInterface::EInterface_CurvedStart, true);
	else
		CUIManager::RunRavidNotification(_T("root로 Login 후 사용할수 있습니다."), ERavidNotificationType_Information, ERavidModalType_Modeless);

	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
HBRUSH CFormViewTop::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);

	return hbr;
}
BOOL CFormViewTop::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CRect rect;
	GetClientRect(&rect);
	CBrush myBrush(RGB(255, 255, 255));

	CBrush* pOld = pDC->SelectObject(&myBrush);
	BOOL bRes = pDC->PatBlt(0, 0, rect.Width(), rect.Height(), PATCOPY);
	pDC->SelectObject(pOld);
	return bRes;
}