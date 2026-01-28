#include "stdafx.h"


#include "CustomException.h"

//Add Comment
//Test Comment
// Second Comment
// Second Branch Comment
// Second Branch Comment
// Second Branch Comment
// 3rd Branch Comment
// 3rd Branch Comment2
// 3rd Branch Comment3
// 3rd Branch Comment4
// 3rd Branch Comment5
// 3rd Branch Comment6
// 3rd Branch Comment7
// 3rd Branch Comment8
// 3rd Branch Comment9
// 3rd Branch Comment10
// Test Branch Comment
// Test Branch Comment2
// Test Branch Comment3
// Test Branch Comment4
// Test Branch Comment5
// Test Branch Comment6


// 
//GitHub Token Guide2
//GitHub Token Guide3
//GitHub Token Guide4
//GitHub Token Guide5
//GitHub Token Guide9

//GitHub Token Guide10
//GitHub Token Guide11
//GitHub Token Guide12
//GitHub Token Guide13
//GitHub Token Guide14
//GitHub Token Guide15

// Test Branch Comment
// Test Branch Comment2
// Test Branch Comment3
// Test Branch Comment4
// Test Branch Comment5

// 4rd
// 4th Branch Comment2
// 4th Branch Comment3
// 4th Branch Comment4
// 4th Branch Comment5
// 4th Branch Comment6
// 4th Branch Comment7
// 4th Branch Comment8
// 4th Branch Comment9

using namespace Ravid::Framework;

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

BEGIN_MESSAGE_MAP(CSDCA6GrinderShort, CWinAppEx)
	ON_COMMAND(ID_HELP, &CWinAppEx::OnHelp)
END_MESSAGE_MAP()

CSDCA6GrinderShort::CSDCA6GrinderShort()
{
}

CSDCA6GrinderShort theApp;

BOOL CSDCA6GrinderShort::InitInstance()
{
	CWinAppEx::InitInstance();

	JHBiscuit_Initialize_OEV_8359("~!~!@#3_OIUKMGH@^Gdt3$^8Ow1wfg78(_@#GS@)_##2H!DJJ@@^jhs23%^&q2S@@7!!FG%^&*&(@e@FFH#^EFHi6*$%^URTYg%*)F(@)!D:KHK#:@SfdSq2@4353^&trew");
	
	
	timeBeginPeriod(1);

	GdiplusStartupInput gdiplusStartupInput;
	GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);



	SetRegistryKey(_T("SDC A6 E-I Short"));

	CUIManager::AddEasyConfigurationView(RUNTIME_CLASS(CFormViewMain));
	//CUIManager::AddEasyConfigurationView(RUNTIME_CLASS(CImageViewMain));
	CUIManager::AddEasyConfigurationView(RUNTIME_CLASS(CImageViewCustom));
	CUIManager::AddEasyConfigurationView(RUNTIME_CLASS(CFormViewTop));
	//CUIManager::AddEasyConfigurationView(RUNTIME_CLASS(CFormViewBar));

	bool bSettingMode = false;

#ifdef _DEBUG
	//CAuthorityManager::LogIn(_T("root"), _T(""));

	if (AfxMessageBox(_T("설정??"), MB_YESNO) == 6)
		bSettingMode = true;
	else
		bSettingMode = false;

	
#endif
	CFrameworkManager::Begin(_T("Settings"), bSettingMode);


	if (bSettingMode)
	{
		return TRUE;
	}

	CUIManager::RunUIConfiguration(0);
	CUIManager::SetRavidTitle(_T("SDC A6 E-I Short"));

	CUIManager::ShowMainFrameToolBar(bSettingMode);

	std::vector<CRavidChildFrameBase*>vctFrameBase;
	CUIManager::GetAllRavidChildFrame(&vctFrameBase);

	for (auto iter : vctFrameBase)
	{
		CString strName(iter->GetClassNameStr());

		if (strName == _T("Ravid::Framework::CRavidChildFrameImageView") || strName == _T("Ravid::Framework::CRavidChildFrameBase"))
			iter->EnableToolBar(false);
	}

	//////////////////////////////////////////////////////////////////////////
	CUtilCommFuncFile ucff;

	ucff.MakeDirectory(DF_PATH_INFO_LOG);
	ucff.MakeDirectory(DF_PATH_ERROR_LOG);
	CLogManager::SetRootPath(DF_PATH_INFO_LOG);

	CLogManager::Write(0, _T("----- Start Program Ver : %s -----"), GetVerStr());


	// UtilLog 객체 생성
	CUtilLog::GetInstance();


	CEventHandlerMain* pEventHandler = new CEventHandlerMain;
	if (pEventHandler)
	{
		CEventHandlerManager::AddEventHandler(pEventHandler);

		pEventHandler->InitDevice();
		pEventHandler->Initialize();
		pEventHandler->GetModelCtrl().OpenLastModel();
		pEventHandler->FileCleaner();
	}

	//////////////////////////////////////////////////////////////////////////
	//Sequence
	CSequenceMain* pSequence = new CSequenceMain;
	if (pSequence)
		CSequenceManager::RegisterSequence(pSequence);

	for (int i = 0; i < 2; ++i)
	{
		CSequenceCam* pSequence = new CSequenceCam;
		if (pSequence)
		{
			pSequence->SetObjectID(i);
			CSequenceManager::RegisterSequence(pSequence);
		}
	}

	//Test
	//CAuthorityManager::LogIn(_T("root"),_T(""));

	CSequenceManager::Run();

	std::vector<CRavidChildFrameBase*> vctChildFrame;
	CUIManager::GetAllRavidChildFrame(&vctChildFrame);

	for (auto item : vctChildFrame)
	{
		if (item->GetClassNameStr().Find(_T("CRavidChildFrameBase")) > 0)
			item->EnableToolBar(false);

	}
	AfxGetApp()->m_pMainWnd->ShowWindow(SW_MAXIMIZE);

	CImageViewCustom* pView1 = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(RUNTIME_CLASS(CImageViewCustom), eViewType_Image01));
	CImageViewCustom* pView2 = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(RUNTIME_CLASS(CImageViewCustom), eViewType_Image02));

	pView1->m_dlgEasyTool->SetObjectID(eViewType_Image01);
	pView2->m_dlgEasyTool->SetObjectID(eViewType_Image02);
	pView1->m_dlgImageView->SetObjectID(eViewType_Image01);
	pView2->m_dlgImageView->SetObjectID(eViewType_Image02);


	pView1->CorrelatePointOfView(pView2);

	pView1->EnableScrollBar(true);
	pView2->EnableScrollBar(true);

	return true;
}

int CSDCA6GrinderShort::ExitInstance()
{


	timeEndPeriod(1);
	GdiplusShutdown(m_gdiplusToken);

	CEventHandlerMain* pEventHandler = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(0));

	if (pEventHandler)
	{
		//pEventHandler->Terminate();
		//pEventHandler->TerminateDevice();
	}


	CUtilLog::DestroyInstance();

	return CWinAppEx::ExitInstance();
}

BOOL CSDCA6GrinderShort::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	switch (pMsg->message)
	{
	case WM_KEYDOWN:
	{
		SHORT		shift, ctrl;

		shift = GetKeyState(VK_SHIFT);
		ctrl = GetKeyState(VK_CONTROL);

		if (!((shift < 0) && (ctrl < 0)))
		{
			break;
		}
		switch (pMsg->wParam)
		{
			// DBG Window Show - [CTRL][SHIFT]-[F3]
		case VK_F3:
		{
			DBGINIT(NULL);
			return TRUE;
			break;
		}
		// DBG Window Hide - [CTRL][SHIFT]-[F4]
		case VK_F4:
		{
			DBGCLOSE();
			return TRUE;
			break;
		}
		case VK_F5:
		{
			//m_bSaveJpg = true;
			m_bTest = true;
			break;
		}
		case VK_F6:
		{
			//m_bSaveJpg = false;
			m_bTest = false;
			break;
		}
		case VK_F7:
		{
			DBGPRINT(_T("Test Mode : %s\r\n"), m_bTest == true ? _T("True") : _T("False"));
			break;
		}
		case VK_F11:
		{

			CSequenceManager::Stop();

			CRavidMainFrameToolBarHandler toolbar;

			toolbar.OpenImageProcessingTool();
			
			return TRUE;
			break;
		}
		case VK_F12:
		{
			//GetEvtMain()->m_Light.SetLightAllON(true);
			CRavidMainFrameToolBarHandler toolbar;

			toolbar.CloseImageProcessingTool();


			break;

		}
		//case VK_F7:
		//{
			//theApp.GetEvtMain()->SendResultData(GLASS_DATA::eInspectType::INSPECT_ALL_RESULT);
			//CRavidImage	rImg;
			//rImg.Load(_T("D:\\AAAAA.bmp"));
//#if 0
//			CImageViewCustom* pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), (long)0));
//			GetEvtMain()->WriteInspImageData(EInpLineCam::LEFT_VISION, pImgView->GetImageInfo());
//#endif // 0


//#if 1
//			SErrorInfo sErrorInfo;
//			sErrorInfo.eErrorPart = EErrorPart_Hardware;
//			sErrorInfo.eErrorNumber = EErrorHardwareNo_05;
//			GetEvtMain()->SetDeviceNumFlag(true);
//			InsertAlarm(sErrorInfo);
//#endif // 0

		//	break;
		//}
		//case VK_F8:
		//{
		//	theApp.GetEvtMain()->SendResultData(GLASS_DATA::eInspectType::INSPECT_ALL_RESULT);
		//	break;
		//}

		}
	}
	}
	return CWinAppEx::PreTranslateMessage(pMsg);
}

CEventHandlerMain * CSDCA6GrinderShort::GetEvtMain()
{
	CEventHandlerMain *pEvt = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(0));
	if (!pEvt)
		pEvt = new CEventHandlerMain;

	return pEvt;
}

word CSDCA6GrinderShort::GetPcTemp()
{
	int nRand = 0;
	srand(100);
	nRand = rand();
	return (word)((double)180 + ((double)nRand));
}
