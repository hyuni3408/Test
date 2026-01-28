// CDlgLightCtrl.cpp: 구현 파일
//

#include "stdafx.h"
#include "DlgLightCtrl.h"
#include "CustomException.h"
IMPLEMENT_DYNAMIC(CDlgLightCtrl, CDialogEx)

CDlgLightCtrl::CDlgLightCtrl(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_LIGHT_CTRL, pParent)
{

	
}

CDlgLightCtrl::~CDlgLightCtrl()
{
}

void CDlgLightCtrl::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	int nIndex = 0;
	//DDX_Control(pDX, IDC_STATIC_SELECT_CAMERA, m_Label[nIndex++]);
	DDX_Control(pDX, IDC_STATIC_FRONT_LIGHT_VALUE, m_Label[nIndex++]);
	DDX_Control(pDX, IDC_STATIC_FRONT_LIGHT_VALUE_LIMIT, m_Label[nIndex++]);
	DDX_Control(pDX, IDC_STATIC_BACK_LIGHT_VALUE, m_Label[nIndex++]);
	DDX_Control(pDX, IDC_STATIC_BACK_LIGHT_VALUE_LIMIT, m_Label[nIndex++]);

	nIndex = 0;
	DDX_Control(pDX, IDC_BUTTON_LIGHT_MINUS10_FRONT, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BUTTON_LIGHT_MINUS1_FRONT, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BUTTON_LIGHT_PLUS1_FRONT, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BUTTON_LIGHT_PLUS10_FRONT, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BUTTON_LIGHT_MINUS10_BACK, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BUTTON_LIGHT_MINUS1_BACK, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BUTTON_LIGHT_PLUS1_BACK, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BUTTON_LIGHT_PLUS10_BACK, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BTN_LIGHT_ON, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BTN_LIGHT_OFF, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BTN_LIGHT_ON2, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BTN_LIGHT_OFF2, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BTN_VIEW_LIGHT_LOAD, m_Button[nIndex++]);
	DDX_Control(pDX, IDC_BTN_VIEW_LIGHT_SAVE, m_Button[nIndex++]);

	nIndex = 0;
	DDX_Control(pDX, IDC_EDIT_VIEW_LIGHT_TOP, m_EditBox[nIndex++]);
	DDX_Control(pDX, IDC_EDIT_VIEW_LIGHT_BOT, m_EditBox[nIndex++]);

	nIndex = 0;
	DDX_Control(pDX, IDC_SLIDER_VIEW_LIGHT_TOP, m_SliderCtrl[nIndex++]);
	DDX_Control(pDX, IDC_SLIDER_VIEW_LIGHT_BOT, m_SliderCtrl[nIndex++]);

}


BEGIN_MESSAGE_MAP(CDlgLightCtrl, CDialogEx)
	//ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_VIEW_LIGHT_TOP, &CDlgLightCtrl::OnNMCustomdrawSliderViewLightTop)
	//ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_VIEW_LIGHT_BOT, &CDlgLightCtrl::OnNMCustomdrawSliderViewLightBot)
	ON_WM_SYSCOMMAND()

	ON_WM_DESTROY()
	ON_WM_HSCROLL()
END_MESSAGE_MAP()

void CDlgLightCtrl::InitLabel()
{
	for (int nType = 0; nType < eLabel_Count; nType++)
	{
		switch (nType)
		{
			// 		case ELabel_Name:
			// 			m_Label[nType].SetFontBold(true);
			// 			m_Label[nType].SetFontSize(25);
			// 			m_Label[nType].SetBkColor(BLACK);
			// 			m_Label[nType].SetTextColor(WHITE);
			// 			break;7
		case eLabel_Front_Light:
		case eLabel_Front_Light_Limit:
		case eLabel_Back_Light:
		case eLabel_Back_Light_Limit:
			m_Label[nType].SetBkColor(BLACK);
			m_Label[nType].SetTextColor(WHITE);
			break;
		default:
			break;
		}
	}
}

void CDlgLightCtrl::InitButton()
{
	for (int i = 0; i < eButton_Count; i++)
	{
		m_Button[i].SetColorText(WHITE);
		m_Button[i].SetNormalGradient(DARKGRAY);
	}
}

void CDlgLightCtrl::InitEditBox()
{
	m_EditBox[eEditBox_ValueTOP].SetFont(&m_font);
	m_EditBox[eEditBox_ValueTOP].Invalidate();
	m_EditBox[eEditBox_ValueBOT].SetFont(&m_font);
	m_EditBox[eEditBox_ValueBOT].Invalidate();
}

void CDlgLightCtrl::InitSliderCtrl()
{
	m_SliderCtrl[eSliderCtrl_ValueTop].SetRange(0, 255, true);
	m_SliderCtrl[eSliderCtrl_ValueTop].Invalidate();
	m_SliderCtrl[eSliderCtrl_ValueBot].SetRange(0, 255, true);
	m_SliderCtrl[eSliderCtrl_ValueBot].Invalidate();
}

void CDlgLightCtrl::InitFont()
{
	m_font.CreateFont(
		35,						// 글자높이
		17,						// 글자너비
		0,						// 출력각도
		0,						// 기준 선에서의각도
		FW_BOLD,				// 글자굵기
		FALSE,					// Italic 적용여부
		FALSE,                  // 밑줄적용여부
		FALSE,					// 취소선적용여부
		DEFAULT_CHARSET,		// 문자셋종류
		OUT_DEFAULT_PRECIS,		// 출력정밀도
		CLIP_DEFAULT_PRECIS,	// 클리핑정밀도
		DEFAULT_QUALITY,		// 출력문자품질
		DEFAULT_PITCH,			// 글꼴Pitch
		_T("맑은 고딕")			// 글꼴
	);
}

bool CDlgLightCtrl::LoadLightValue(ELineCamSel eIndex)
{
	CEventHandlerMain* pEventMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	SParameterModelParam sModel;// = pEventMain->GetModelParam();
	
	if (!pEventMain)
		return false;

	if (!RANGE_IN(eIndex, ELineCamSel::RIGHT_VISION, ELineCamSel::LEFT_VISION))
		return false;

	pEventMain->GetModelCtrl().GetModelParam(sModel);
	int nValue[eSliderCtrl_Count] = { 0, };

	switch (eIndex)
	{
	case ELineCamSel::LEFT_VISION:
		nValue[eSliderCtrl_ValueTop] = sModel.nLightValue[eLightPos_LeftFront];
		nValue[eSliderCtrl_ValueBot] = sModel.nLightValue[eLightPos_LeftBack];
		break;
	case ELineCamSel::RIGHT_VISION:
		nValue[eSliderCtrl_ValueTop] = sModel.nLightValue[eLightPos_RightFront];
		nValue[eSliderCtrl_ValueBot] = sModel.nLightValue[eLightPos_RightBack];
		break;
	}

	m_SliderCtrl[eSliderCtrl_ValueTop].SetPos(nValue[0]);
	m_SliderCtrl[eSliderCtrl_ValueBot].SetPos(nValue[1]);

	SendLightValue(eSliderCtrl_ValueTop);
	SendLightValue(eSliderCtrl_ValueBot);

	return false;
}

bool CDlgLightCtrl::SaveLightValue(ELineCamSel eIndex)
{
	bool bRet = false;
	CEventHandlerMain* pEventMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	SParameterModelParam sParam;// = pEventMain->GetModelParam();

	do
	{
		if (!pEventMain)
			return false;
		if (!RANGE_IN(eIndex, ELineCamSel::RIGHT_VISION, ELineCamSel::LEFT_VISION) || !pEventMain)
			return bRet;

		pEventMain->GetModelCtrl().GetModelParam(sParam);

		const int nTopValue = m_SliderCtrl[eSliderCtrl_ValueTop].GetPos();
		const int nBotValue = m_SliderCtrl[eSliderCtrl_ValueBot].GetPos();

		switch (eIndex)
		{
		case ELineCamSel::LEFT_VISION:
			sParam.nLightValue[eLightPos_LeftFront] = nTopValue;
			sParam.nLightValue[eLightPos_LeftBack] = nBotValue;

			break;
		case ELineCamSel::RIGHT_VISION:
			sParam.nLightValue[eLightPos_RightFront] = nTopValue;
			sParam.nLightValue[eLightPos_RightBack] = nBotValue;

			break;
		}

		pEventMain->GetModelCtrl().SaveModelParam(sParam);

	} while (false);

	return bRet;
}

int CDlgLightCtrl::GetEditValue(eEditBox eSelect)
{
	int nValue = 0;
	CString strValue = _T("");

	m_EditBox[eSelect].GetWindowTextW(strValue);
	nValue = _ttoi(strValue);

	return nValue;
}

bool CDlgLightCtrl::SetSlideCtrl(eSliderCtrl eSelect, int nValue)
{
	m_SliderCtrl[eSelect].SetPos(nValue);
	m_SliderCtrl[eSelect].Invalidate();


	
	return true;
}

BOOL CDlgLightCtrl::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	InitFont();
	InitLabel();
	InitButton();
	InitEditBox();
	InitSliderCtrl();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

int CDlgLightCtrl::ComputeLightValue(int& nValue, bool bPlus, bool bTenOperation)
{
	if (bPlus)
	{
		nValue = bTenOperation ? nValue += 10 : ++nValue;

		if (RANGE_IN(nValue, 0, 255) == false)
		{
			nValue = 255;
		}
	}
	else
	{
		nValue = bTenOperation ? nValue -= 10 : --nValue;

		if (RANGE_IN(nValue, 0, 255) == false)
		{
			nValue = 0;
		}
	}

	return nValue;
}

void CDlgLightCtrl::GetLightResourceID(eEditBox& eResEdtID, eSliderCtrl& eResSldID, const eLightUnit& eUnit)
{
	switch (eUnit)
	{
	case eLightUnit_Top:
	{
		eResEdtID = eEditBox_ValueTOP;
		eResSldID = eSliderCtrl_ValueTop;
		break;
	}
	case eLightUnit_Bot:
	{
		eResEdtID = eEditBox_ValueBOT;
		eResSldID = eSliderCtrl_ValueBot;
		break;
	}
	}
}

void CDlgLightCtrl::ChangeLightValue(const DWORD cmdID)
{
	eEditBox	eResEdtID = eEditBox_ValueTOP;
	eSliderCtrl eResSldID = eSliderCtrl_ValueTop;
	eLightUnit	eUnit;
	bool bPlus = false;
	bool bTen = false;
	int nValue = 0;

	do
	{
		eUnit = GetLightUnit(cmdID);
		bPlus = IsPlusOperation(cmdID);
		bTen = IsTenOperation(cmdID);

		GetLightResourceID(eResEdtID, eResSldID, eUnit);

		nValue = GetEditValue(eResEdtID);

		ComputeLightValue(nValue, bPlus, bTen);

		SetSlideCtrl(eResSldID, nValue);
		SendLightValue(eUnit);

	} while (false);
}

int CDlgLightCtrl::GetLightChannel(ELineCamSel eIndex, eLightUnit eUnit)
{
	int nChNum = -1;

	do
	{
		if (!RANGE_IN(eIndex, ELineCamSel::RIGHT_VISION, ELineCamSel::LEFT_VISION))
			return nChNum;

		switch (eIndex)
		{
		case ELineCamSel::LEFT_VISION:
		{
			if (eUnit == eLightUnit_Top)
				nChNum = eLightPos_LeftFront;
			else
				nChNum = eLightPos_LeftBack;
			break;
		}
		case ELineCamSel::RIGHT_VISION:
		{
			if (eUnit == eLightUnit_Top)
				nChNum = eLightPos_RightFront;
			else
				nChNum = eLightPos_RightBack;
			break;
		}
		}

	} while (false);

	return nChNum;
}

CString CDlgLightCtrl::GetChennelName(int nCh)
{
	CString stName = _T("");

	switch (nCh)
	{
	case eLightPos_LeftFront:
	{
		stName = _T("Left Front");
		break;
	}
	case eLightPos_LeftBack:
	{
		stName = _T("Left Back");
		break;
	}
	case eLightPos_RightFront:
	{
		stName = _T("Right Front");
		break;
	}
	case eLightPos_RightBack:
	{
		stName = _T("Right Back");
		break;
	}
	}

	return stName;
}

void CDlgLightCtrl::LightOn(ELineCamSel eCam, eLightUnit eUnit, bool bOn)
{
	int nChNum = 0;
	CEventHandlerMain* pHandlerMain = nullptr;
	CString stChennelName = _T("");

	try
	{
		pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));

		if (!RANGE_IN(eCam, ELineCamSel::RIGHT_VISION, ELineCamSel::LEFT_VISION) || !pHandlerMain)
			throw eEventHandler_Main;

		nChNum = GetLightChannel(eCam, eUnit);

		if (nChNum == -1)
		{
			DBGPRINT(_T("[CDlgLightCtrl] Unknow Channer Num"));
			throw eEventHandler_Main;
		}

		if (bOn)
		{
			pHandlerMain->m_Light.SetLightOn(nChNum);
			DBGPRINT(_T("%s Light On\r\n"), GetChennelName(nChNum));
		}
		else
		{
			pHandlerMain->m_Light.SetLightOff(nChNum);
			DBGPRINT(_T("%s Light Off\r\n"), GetChennelName(nChNum));
		}
	}
	catch (const eError &e)
	{
		//CCustomException::ReportError(e);
	}
}

void CDlgLightCtrl::OnNMCustomdrawSliderViewLightTop(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);


	CEventHandlerMain* pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	const int nSliderValue = m_SliderCtrl[eSliderCtrl_ValueTop].GetPos();
	CString strValue;

	if (!pHandlerMain)
		return;

	strValue.Format(_T("%d"), nSliderValue);

	m_EditBox[eEditBox_ValueTOP].SetWindowTextW(strValue);
	m_EditBox[eEditBox_ValueTOP].Invalidate();

	switch (m_eCurrentDevice)
	{
	case ELineCamSel::LEFT_VISION:
		pHandlerMain->m_Light.SetLightBright(eLightPos_LeftFront, nSliderValue);
		DBGPRINT(_T("Left Front Light Value Send : %d\r\n"), nSliderValue);
		break;
	case ELineCamSel::RIGHT_VISION:
		pHandlerMain->m_Light.SetLightBright(eLightPos_RightFront, nSliderValue);
		DBGPRINT(_T("Right Front Light Value Send : %d\r\n"), nSliderValue);
		break;
	}


	*pResult = 0;
}

void CDlgLightCtrl::OnNMCustomdrawSliderViewLightBot(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

	const int nSliderValue = m_SliderCtrl[eSliderCtrl_ValueBot].GetPos();
	CString strValue;

	strValue.Format(_T("%d"), nSliderValue);

	m_EditBox[eEditBox_ValueBOT].SetWindowTextW(strValue);
	m_EditBox[eEditBox_ValueBOT].Invalidate();


	CEventHandlerMain* pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	if (!pHandlerMain)
		return;

	switch (m_eCurrentDevice)
	{
	case ELineCamSel::LEFT_VISION:
		pHandlerMain->m_Light.SetLightBright(eLightPos_LeftBack, nSliderValue);
		DBGPRINT(_T("Left Back Light Value Send : %d\r\n"), nSliderValue);
		break;
	case ELineCamSel::RIGHT_VISION:
		pHandlerMain->m_Light.SetLightBright(eLightPos_RightBack, nSliderValue);
		DBGPRINT(_T("Right Back Light Value Send : %d\r\n"), nSliderValue);
		break;
	}

	*pResult = 0;
}

BOOL CDlgLightCtrl::PreTranslateMessage(MSG* pMsg)
{

	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->message == WM_LBUTTONDOWN)
		{
			CString strValueTop, strValueBot;

			const int nValueTop = GetEditValue(eEditBox_ValueTOP);
			const int nValueBot = GetEditValue(eEditBox_ValueBOT);

			SetSlideCtrl(eSliderCtrl_ValueTop, nValueTop);
			SetSlideCtrl(eSliderCtrl_ValueBot, nValueBot);

			return TRUE;
		}
	}

	return CDialogEx::PreTranslateMessage(pMsg);
}

void CDlgLightCtrl::OnSysCommand(UINT nID, LPARAM lParam)
{


	CDialogEx::OnSysCommand(nID, lParam);
}

void CDlgLightCtrl::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

eLightUnit CDlgLightCtrl::GetLightUnit(DWORD cmdID)
{
	eLightUnit eUnit = eLightUnit_Top;

	switch (cmdID)
	{
	case IDC_BUTTON_LIGHT_MINUS10_FRONT:
	case IDC_BUTTON_LIGHT_MINUS1_FRONT:
	case IDC_BUTTON_LIGHT_PLUS10_FRONT:
	case IDC_BUTTON_LIGHT_PLUS1_FRONT:
	case IDC_BTN_LIGHT_ON:
	case IDC_BTN_LIGHT_OFF:
	{
		eUnit = eLightUnit_Top;
		break;
	}
	case IDC_BUTTON_LIGHT_MINUS10_BACK:
	case IDC_BUTTON_LIGHT_MINUS1_BACK:
	case IDC_BUTTON_LIGHT_PLUS10_BACK:
	case IDC_BUTTON_LIGHT_PLUS1_BACK:
	case IDC_BTN_LIGHT_ON2:
	case IDC_BTN_LIGHT_OFF2:
	{
		eUnit = eLightUnit_Bot;
		break;
	}
	}
	
	return eUnit;
}

bool CDlgLightCtrl::IsPlusOperation(DWORD cmdID)
{
	bool bPlus = false;

	switch (cmdID)
	{
	case IDC_BUTTON_LIGHT_MINUS10_FRONT:
	case IDC_BUTTON_LIGHT_MINUS1_FRONT:
	case IDC_BUTTON_LIGHT_MINUS10_BACK:
	case IDC_BUTTON_LIGHT_MINUS1_BACK:
	{
		bPlus = false;
		break;
	}
	case IDC_BUTTON_LIGHT_PLUS10_FRONT:
	case IDC_BUTTON_LIGHT_PLUS1_FRONT:
	case IDC_BUTTON_LIGHT_PLUS10_BACK:
	case IDC_BUTTON_LIGHT_PLUS1_BACK:
	{
		bPlus = true;
		break;
	}
	}

	return bPlus;
}

bool CDlgLightCtrl::IsTenOperation(DWORD cmdID)
{
	bool bTen = false;

	switch (cmdID)
	{
	case IDC_BUTTON_LIGHT_MINUS10_FRONT:
	case IDC_BUTTON_LIGHT_MINUS10_BACK:
	case IDC_BUTTON_LIGHT_PLUS10_FRONT:
	case IDC_BUTTON_LIGHT_PLUS10_BACK:
	{
		bTen = true;
		break;
	}
	case IDC_BUTTON_LIGHT_MINUS1_FRONT:
	case IDC_BUTTON_LIGHT_MINUS1_BACK:
	case IDC_BUTTON_LIGHT_PLUS1_FRONT:
	case IDC_BUTTON_LIGHT_PLUS1_BACK:
	{
		bTen = false;
		break;
	}
	}

	return bTen;
}

BOOL CDlgLightCtrl::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	DWORD		cmdID, notiMsg;

	cmdID = LOWORD(wParam);
	notiMsg = HIWORD(wParam);

	if (notiMsg == BN_CLICKED)
	{
		switch (cmdID)
		{
		case IDC_BTN_VIEW_LIGHT_LOAD:
		{
			LoadLightValue(m_eCurrentDevice);
			break;
		}
		case IDC_BTN_VIEW_LIGHT_SAVE:
		{
			SaveLightValue(m_eCurrentDevice);
			break;
		}
		case IDC_BTN_LIGHT_ON:
		case IDC_BTN_LIGHT_ON2:
		{
			LightOn(m_eCurrentDevice, GetLightUnit(cmdID), true);
			break;
		}
		case IDC_BTN_LIGHT_OFF:
		case IDC_BTN_LIGHT_OFF2:
		{
			LightOn(m_eCurrentDevice, GetLightUnit(cmdID), false);
			break;
		}
		case IDC_BUTTON_LIGHT_MINUS10_FRONT:
		case IDC_BUTTON_LIGHT_MINUS1_FRONT:
		case IDC_BUTTON_LIGHT_PLUS10_FRONT:
		case IDC_BUTTON_LIGHT_PLUS1_FRONT:
		case IDC_BUTTON_LIGHT_MINUS10_BACK:
		case IDC_BUTTON_LIGHT_MINUS1_BACK:
		case IDC_BUTTON_LIGHT_PLUS10_BACK:
		case IDC_BUTTON_LIGHT_PLUS1_BACK:
		{
			ChangeLightValue(cmdID);
			break;
		}
		}
	}


	return CDialogEx::OnCommand(wParam, lParam);
}

void CDlgLightCtrl::UpdateTitleString()
{
	switch (m_eCurrentDevice)
	{
	case ELineCamSel::LEFT_VISION:
	{
		SetWindowText(_T("Left Camera 조명 설정"));
		break;
	}
	case ELineCamSel::RIGHT_VISION:
	{
		SetWindowText(_T("Right Camera 조명 설정"));
		break;
	}
	}
}

eSliderCtrl CDlgLightCtrl::GetSliderCtrlIndex(CScrollBar* pScrollBar)
{
	eSliderCtrl eIndex = eSliderCtrl_None;

	for (int i = 0; i < eSliderCtrl_Count; i++)
	{
		if (pScrollBar == (CScrollBar*)&m_SliderCtrl[i])
		{
			eIndex = (eSliderCtrl)i;
			break;
		}
	}

	return eIndex;
}

void CDlgLightCtrl::SendLightValue(int nIndex)
{
	CEventHandlerMain* pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	int nSliderValue = 0; 
	CString strValue;

	if (!pHandlerMain)
		return;

	nSliderValue = m_SliderCtrl[eSliderCtrl_ValueTop + nIndex].GetPos();
	strValue.Format(_T("%d"), nSliderValue);
	m_EditBox[eEditBox_ValueTOP + nIndex].SetWindowTextW(strValue);
	m_EditBox[eEditBox_ValueTOP + nIndex].Invalidate();

	switch (m_eCurrentDevice)
	{
	case ELineCamSel::LEFT_VISION:
		pHandlerMain->m_Light.SetLightBright(eLightPos_LeftFront + nIndex, nSliderValue);
		if(nIndex == eLightUnit_Top)
			DBGPRINT(_T("Left Front Light Value Send : %d\r\n"), nSliderValue);
		else
			DBGPRINT(_T("Left Back Light Value Send : %d\r\n"), nSliderValue);

		break;
	case ELineCamSel::RIGHT_VISION:
		pHandlerMain->m_Light.SetLightBright(eLightPos_RightFront + nIndex, nSliderValue);
		if (nIndex == eLightUnit_Top)
			DBGPRINT(_T("Right Front Light Value Send : %d\r\n"), nSliderValue);
		else
			DBGPRINT(_T("Right Back Light Value Send : %d\r\n"), nSliderValue);

		break;
	}
}

void CDlgLightCtrl::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	//Slider 변화에 따른 UI 값 변경.

	eSliderCtrl eIndex = eSliderCtrl_None;
	CString strValue;
	int nSliderValue = 0;

	eIndex = GetSliderCtrlIndex(pScrollBar);

	if(eIndex != eSliderCtrl_None)
	{
		//////////////////////////////////////////////////////////////////////////
		nSliderValue = m_SliderCtrl[eSliderCtrl_ValueTop + eIndex].GetPos();
		strValue.Format(_T("%d"), nSliderValue);
		m_EditBox[eEditBox_ValueTOP + eIndex].SetWindowTextW(strValue);
		m_EditBox[eEditBox_ValueTOP + eIndex].Invalidate();

		switch (nSBCode)
		{
		case SB_LEFT:
			TRACE(_T("\nScroll to far left"));
			break;
		case SB_RIGHT:
			TRACE(_T("\nScroll to far right"));
			break;
		case SB_LINELEFT:
			TRACE(_T("\nScroll left"));
			break;
		case SB_LINERIGHT:
			TRACE(_T("\nScroll right"));
			break;
		case SB_PAGELEFT:
			TRACE(_T("\nScroll one page left"));
			break;
		case SB_PAGERIGHT:
			TRACE(_T("\nScroll one page right"));
			break;
		case SB_THUMBPOSITION:
			TRACE(_T("\nScroll to absolute position.")
				_T("Current position is specified by nPos."));
			break;
		case SB_THUMBTRACK:
			TRACE(_T("\nDrag scroll box to specified position.")
				_T("Current position is specified by nPos."));
			break;
		case SB_ENDSCROLL:
			TRACE(_T("\nEnd scroll"));
			SendLightValue((int)eIndex);
			//fn_led_apply(nID);
			break;
		default:
			TRACE(_T("\nUnknown (yet) value!!!"));
		}
		//////////////////////////////////////////////////////////////////////////
	}
	else
	{
	}
	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}
