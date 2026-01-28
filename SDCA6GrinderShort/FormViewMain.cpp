#include "stdafx.h"
#include "resource.h"
#include "FormViewMain.h"
#include "EventHandlerMain.h"


IMPLEMENT_DYNCREATE(CFormViewMain, CRavidFormViewBase)

CFormViewMain::CFormViewMain()
	: CRavidFormViewBase(IDD_FORM_VIEW_EXAMPLE)
{
}

CFormViewMain::~CFormViewMain()
{
}

void CFormViewMain::DoDataExchange(CDataExchange* pDX)
{
	CRavidFormViewBase::DoDataExchange(pDX);

	int i = 0;
	DDX_Control(pDX, IDC_STATIC_SHORT_LEFT_CRACK, m_lbTitle[i++]);
	DDX_Control(pDX, IDC_STATIC_SHORT_RIGHT_CRACK, m_lbTitle[i]);

	i = 0;
	DDX_Control(pDX, IDC_STATIC_SHORT_LEFT_CURVED, m_lbInput[i++]);
	DDX_Control(pDX, IDC_STATIC_SHORT_RIGHT_CURVED, m_lbInput[i++]);
	DDX_Control(pDX, IDC_STATIC_SHORT_LEFT_PARAM, m_lbInput[i++]);
	DDX_Control(pDX, IDC_STATIC_SHORT_LEFT_PARAM2, m_lbInput[i++]);
	DDX_Control(pDX, IDC_STATIC_SHORT_RIGHT_PARAM, m_lbInput[i++]);
	DDX_Control(pDX, IDC_STATIC_SHORT_RIGHT_PARAM2, m_lbInput[i++]);

	i = 0;
	DDX_Control(pDX, IDC_STATIC_NETWORK_PC1, m_lbInfo[i++]);
	DDX_Control(pDX, IDC_STATIC_MODEL, m_lbInfo[i++]);
	DDX_Control(pDX, IDC_STATIC_GLASS_TITLE, m_lbInfo[i++]);
	DDX_Control(pDX, IDC_STATIC_GLASS_ID, m_lbInfo[i]);


}

BEGIN_MESSAGE_MAP(CFormViewMain, CRavidFormViewBase)
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_MVSOL, &CFormViewMain::OnBnClickedBtnMvsol)
	ON_BN_CLICKED(IDC_BUTTON1, &CFormViewMain::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON4, &CFormViewMain::OnBnClickedButton4)
	ON_BN_CLICKED(IDC_BUTTON7, &CFormViewMain::OnBnClickedButton7)
	ON_BN_CLICKED(IDC_BUTTON8, &CFormViewMain::OnBnClickedButton8)
	ON_BN_CLICKED(IDC_BUTTON9, &CFormViewMain::OnBnClickedButton9)
	ON_BN_CLICKED(IDC_BUTTON10, &CFormViewMain::OnBnClickedButton10)
END_MESSAGE_MAP()

#ifdef _DEBUG
void CFormViewMain::AssertValid() const
{
	CRavidFormViewBase::AssertValid();
}

#ifndef _WIN32_WCE
void CFormViewMain::Dump(CDumpContext& dc) const
{
	CRavidFormViewBase::Dump(dc);
}
#endif
#endif //_DEBUG


void CFormViewMain::OnInitialUpdate()
{
	CRavidFormViewBase::OnInitialUpdate();

#pragma region Create Font
	m_fontLabel.CreateFont(
		28,						// 글자높이
		12,						// 글자너비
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
		6,						// 글자너비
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


	m_fontData.CreateFont(
		15,						// 글자높이
		6,						// 글자너비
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
#pragma endregion


	for (int i = 0; i < eTitle_Count; i++)
	{
		m_lbTitle[i].SetFont(&m_fontLabel);;
		m_lbTitle[i].SetBkColor(WHITE);
		m_lbTitle[i].SetTextColor(BLACK);
	}

	for (int i = 0; i < eInput_Count; i++)
	{
		if(i == eInput_Left_Curved || i == eInput_Right_Curved)
			m_lbInput[i].SetFont(&m_fontValue);
		else
			m_lbInput[i].SetFont(&m_fontData);

		m_lbInput[i].SetBkColor(WHITE);
		m_lbInput[i].SetTextColor(BLACK);

	}
	for (int i = 0; i < eInfo_Count; i++)
	{
		m_lbInfo[i].SetFont(&m_fontData);
		m_lbInfo[i].SetBkColor(WHITE);
		m_lbInfo[i].SetTextColor(BLACK);
	}


	SetTimer(100, 1000, nullptr);
}



HBRUSH CFormViewMain::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}

BOOL CFormViewMain::OnEraseBkgnd(CDC* pDC)
{

	CRect rect;
	GetClientRect(&rect);
	CBrush myBrush(RGB(255, 255, 255));

	CBrush* pOld = pDC->SelectObject(&myBrush);
	BOOL bRes = pDC->PatBlt(0, 0, rect.Width(), rect.Height(), PATCOPY);
	pDC->SelectObject(pOld);
	return bRes;
}


void CFormViewMain::OnSize(UINT nType, int cx, int cy)
{
	cx = 0;
	cy = 0;
	CRavidFormViewBase::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}



bool CFormViewMain::SetDisplayGlassID(CString strGlassID)
{
	GetDlgItem(IDC_STATIC_GLASS_ID)->SetWindowText(strGlassID);

	return true;
}

bool CFormViewMain::SetDisplayModelName(CString strGlassID)
{
	GetDlgItem(IDC_STATIC_MODEL)->SetWindowText(strGlassID);

	return true;
}

bool CFormViewMain::SetDisplayCrack_Curved(EInpLineCam eCamID, CString strCurved)
{
	int nResID = 0;
	bool bRet = false;

	do
	{
		switch (eCamID)
		{
		case EInpLineCam::LEFT_VISION:
		{
			nResID = IDC_STATIC_SHORT_LEFT_CURVED;
			break;
		}
		case EInpLineCam::RIGHT_VISION:
		{
			nResID = IDC_STATIC_SHORT_RIGHT_CURVED;
			break;
		}
		}
		GetDlgItem(nResID)->SetWindowText(strCurved);
		bRet = true;
	} while (false);
	return bRet;
}
bool CFormViewMain::SetDisplayCrack_Left_Curved(CString strCurved)
{
	GetDlgItem(IDC_STATIC_SHORT_LEFT_CURVED)->SetWindowText(strCurved);
	return true;
}

bool CFormViewMain::SetDisplayCrack_Right_Curved(CString strCurved)
{
	GetDlgItem(IDC_STATIC_SHORT_RIGHT_CURVED)->SetWindowText(strCurved);

	return true;
}


bool CFormViewMain::SetDisplayParamLeft_Crack(CString strParam)
{
	GetDlgItem(IDC_STATIC_SHORT_LEFT_PARAM)->SetWindowText(strParam);

	return true;
}

bool CFormViewMain::SetDisplayParamLeft_Chipping(CString strParam)
{
	GetDlgItem(IDC_STATIC_SHORT_LEFT_PARAM2)->SetWindowText(strParam);

	return true;
}

bool CFormViewMain::SetDisplayParamRight_Crack(CString strParam)
{
	GetDlgItem(IDC_STATIC_SHORT_RIGHT_PARAM)->SetWindowText(strParam);

	return true;
}

bool CFormViewMain::SetDisplayParamRight_Chipping(CString strParam)
{
	GetDlgItem(IDC_STATIC_SHORT_RIGHT_PARAM2)->SetWindowText(strParam);

	return true;
}



void CFormViewMain::SetDisplayNetWork()
{
	MakeViewThreadDisplayer(pDisp)
	{

		// Q. 네트워크 연결은 어떻게 ? 

// 		CDeviceManager* pDeviceManager = m_pVision->GetDeviceManager();
// 		if (!pDeviceManager) return;

		//if (/*pDeviceManager->GetSocketModuleOfNetworkName(_T("Monitoring"))->GetClientOfNetworkName(_T("Monitoring"))*/false)
		//{
		//	m_lbInfo[eInfo_Network].SetBkColor(LIME);
		//	m_lbInfo[eInfo_Network].Invalidate();
		//}
		//else
		//{
		//	m_lbInfo[eInfo_Network].SetBkColor(LIGHTRED);
		//	m_lbInfo[eInfo_Network].Invalidate();
		//}
	};
	AddThreadDisplayer(pDisp);
}



void CFormViewMain::OnTimer(UINT_PTR nIDEvent)
{
	//ImplementThreadDisplayer();
	switch (nIDEvent)
	{
	case 100: SetDisplayNetWork();	break;
	}

	CRavidFormViewBase::OnTimer(nIDEvent);
}




void CFormViewMain::OnDestroy()
{
	CRavidFormViewBase::OnDestroy();
}


void CFormViewMain::OnBnClickedBtnMvsol()
{


	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void CFormViewMain::OnBnClickedButton1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CEventHandlerMain *pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	pHandlerMain->WriteInterface(EInterface::EInterface_Start,true);

	bool bLight=false;
	if(bLight)
		pHandlerMain->m_Light.SetLightOn(0);
	else
		pHandlerMain->m_Light.SetLightOff(0);

}


void CFormViewMain::OnBnClickedButton4()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CEventHandlerMain *pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	pHandlerMain->WriteInterface(EInterface::EInterface_GrabStart, true);


}


void CFormViewMain::OnBnClickedButton7()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CEventHandlerMain *pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	//pHandlerMain->WriteInterface(EInterface_Busy, true);

}


void CFormViewMain::OnBnClickedButton8()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CEventHandlerMain *pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	pHandlerMain->WriteInterface(EInterface::EInterface_GrabEnd, true);
}


void CFormViewMain::OnBnClickedButton9()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CEventHandlerMain *pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	pHandlerMain->WriteInterface(EInterface::EInterface_InspectEnd, true);

}


void CFormViewMain::OnBnClickedButton10()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CEventHandlerMain *pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	pHandlerMain->WriteInterface(EInterface::EInterface_MsgDataRefresh, true);

}


void CFormViewMain::SetGlassData(int nIndex, CString strGlassID, CString strFlowID, CString strStepID, CString strLotID)
{
	CString		stMsg = _T("");

	m_lbInfo[eInfo_GlassIID].SetWindowText(strGlassID);
	m_lbInfo[eInfo_GlassIID].Invalidate();

	stMsg.Format(_T("[FormViewMain] Glass Info : FlowID [%s], StepID [%s], LotID [%s], GlassID [%s]"),
		strFlowID, strStepID, strLotID, strGlassID);
	CLogManager::Write(0, _T("%s"), stMsg);
}
