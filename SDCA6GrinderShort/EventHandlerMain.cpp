#include "stdafx.h"

#include "EventHandlerMain.h"
#include "ImageViewMain.h"
#include "TcpPacket.h"
#include "Definition.h"
#include "UtilClass\UtilCommon.h"


CEventHandlerMain::CEventHandlerMain()
{
		m_InspectCrack = nullptr;

	for (int i = 0; i < (int)ESocketHead::eSocketCount; i++)
	{
		m_pClient[i] = nullptr;
	}

	m_bThreadImgData = false;
	m_pThreadImgData = nullptr;

	m_bThreadPcState = false;
	m_pThreadPcState = nullptr;

	m_wPreTemplature = 0;
	m_strPreVersion = _T("");
}

CEventHandlerMain::~CEventHandlerMain()
{
	

	m_sSendData.chHead = EHead_Seq;
	m_sSendData.chChannel = 0;


	m_cs_Dev.Lock();
	// Lock the critical section if necessary
	// Iterate through the list and delete each SInterfacePacket object
	for(SInterfacePacket* pData : m_InterFacePaketData)
	{
		delete pData;
	}

	// Clear the list after deleting all elements
	m_InterFacePaketData.clear();

	// Unlock the critical section if it was locked
	m_cs_Dev.Unlock();


}

bool CEventHandlerMain::InitDevice()
{
	bool bReturn = false;
	do
	{
		// Grabber
		CameraInit();

		// TCP/IP
		SocketInit();

		// RS232 Light Ctrl
		m_Light.InitDeviceLight();

		//inspect
		//for (int i = 0; i < (int)EInpLineCam::COUNT; i++)
		{
			if (m_InspectCrack == nullptr)
			{
				m_InspectCrack = new CInspector_Crack;
			}

		}

		bReturn = true;

	}
	while(false);

	return bReturn;
}

bool CEventHandlerMain::TerminateDevice()
{
	bool bReturn = false;
	do
	{
		CString strMsg;

		// Grabber
		CameraTerminate();

		// TCP/IP
		SocketTerminate();

		// RS232 Light Ctrl
		m_Light.TerminateDviceLight();

		//inspect
		//for (int i = 0; i < (int)EInpLineCam::COUNT; i++)
		{
			if (m_InspectCrack)
			{
				delete m_InspectCrack;
				m_InspectCrack = nullptr;
			}
		}
	}
	while(false);
	return bReturn;
}

void CEventHandlerMain::OnReceivingPacket(Ravid::Framework::CPacket * pPacket, Ravid::Device::CDeviceBase * pDevice)
{
	//Data
	if(!pPacket)
		return;
	if(!pDevice)
		return;

	CString strClass = pDevice->GetClassNameStr();
	long   nObjectID = pDevice->GetObjectID();

	//////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////

	if(!strClass.CompareNoCase(_T("Ravid::Device::CDeviceTcpClient")))//Client1
	{

		switch(pDevice->GetObjectID())
		{
		case 0:
		{
			if(m_Tcp->RecvInterfacePacket(pPacket, m_sRecvData))
			{
				if(m_sRecvData.chChannel == EChannel_Short)
				{
					SetPaketData_Dev(&m_sRecvData);
				}
			}
		}

		break;
		default:
			break;
		}

	}
}

void CEventHandlerMain::OnSequenceStart()
{
	SetAutoMode(true);

}
void CEventHandlerMain::OnSequencePause()
{
	OnSequenceStop();
}
void CEventHandlerMain::OnSequenceStop()
{
	SetAutoMode(false);
	SetSeqStart(false);
	SetSeqGrab(false);

}

void CEventHandlerMain::SetLogDateTime()
{
	CTime tm = CTime::GetCurrentTime();

	m_strLogDate.Format(_T("%04d%02d%02d"), tm.GetYear(), tm.GetMonth(), tm.GetDay());
	m_strLogTime.Format(_T("%02d%02d%02d"), tm.GetHour(), tm.GetMinute(), tm.GetSecond());
	m_strLogTime2.Format(_T("%02d:%02d:%02d"), tm.GetHour(), tm.GetMinute(), tm.GetSecond());
}

void CEventHandlerMain::SetLogTime()
{
	CTime tm = CTime::GetCurrentTime();
	m_strLogTime.Format(_T("%02d%02d%02d"), tm.GetHour(), tm.GetMinute(), tm.GetSecond());
	m_strLogTime2.Format(_T("%02d:%02d:%02d"), tm.GetHour(), tm.GetMinute(), tm.GetSecond());
}

void CEventHandlerMain::OnInspect(_In_ Algorithms::CRavidImage* pImgInfo, _In_ int nInspectionType, _In_opt_ CRavidImageView* pView, _In_opt_ int nChannel)
{
	CRavidImage* pImage = nullptr;
	CRavidImage* pViewImage = nullptr;
	CImageViewCustom* pImgView = nullptr;
	CPerformanceCounter tacInspectTacTime;
	CString str = _T("");
	CRACK_DATA*		pCrackData = nullptr;
	CInspector_Crack	* pInsp = nullptr;
	CEventHandlerMain	* pEvtMain = nullptr;

	int nImageCount = 0;
	int nWidth = 0;
	int nHeight = 0;
	int nGrabSize = 0;

	pEvtMain = theApp.GetEvtMain();
	pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChannel));
	pInsp = GetCrackInspector();
	if(!pEvtMain || !pImgView || !pInsp)
		return;

	pViewImage = pImgView->GetImageInfo();
	pCrackData = pInsp->GetCrackData(nChannel);
	if (pViewImage == nullptr || !pCrackData)
		return;

	if (pEvtMain->LineCam[(ELineCamSel)nChannel] == nullptr)
		return;

	nGrabSize = pEvtMain->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();

	nImageCount = (int)pViewImage->GetSizeY() / nGrabSize;

	 nWidth = (int)pViewImage->GetSizeX();
	 nHeight = (int)pViewImage->GetSizeY();

	SetLogDateTime();
	//SetLogDate();
	//SetLogTime();
	pCrackData->lCrackCurveStep = 0;
	pInsp->ClearCrackData();
	pInsp->m_vecDefext[nChannel].clear();

	for(int i = 0; i < nImageCount; ++i)
	{
		// 각 스레드에서 개별적으로 할당
		pImage = new CRavidImage;	

		CRavidRect<int> rrPast;
		GenPasteRect(rrPast, nWidth, nGrabSize, i);
		pViewImage->Paste(pImage, &rrPast);
		
		tacInspectTacTime.Start();
		pInsp->InspectCrack_Main_Ori(pImage, nChannel, i,pCrackData);

		str.Format(_T("index == %d Tac : %.2lf"), i, tacInspectTacTime.GetElapsedTime());
		CLogManager::Write(0, str);

		if (pImage)
		{
			delete pImage;
			pImage = nullptr;
		}

//		SaveData(nChannel);

	}
	pInsp->Report_Crack_Curve(nChannel, false);
	SaveData_DefectInfo(nChannel, pInsp->m_vecDefext[nChannel], pViewImage);

	FillMaskRect(nChannel);
	DrawMaskInfo(nChannel, pImgView);


	return;
}

void CEventHandlerMain::OnTeach(_In_ Algorithms::CRavidImage* pImgInfo, _In_ CTeachingObject* pTeachingObject, _In_opt_ CRavidImageView* pView, _In_opt_ int nChannel)
{
	CRavidRect<double>* pRect = nullptr;
	CRavidRect<double>* pDrawRect = nullptr;
	CRavidImageViewLayer* pLayer = nullptr;
	SParameterModelParam pModel;
	CUtilCommon uc;
	CString	stSepatator = _T("/");
	CString	stMaskRect = _T("");
	CString	stDrawRect = _T("");
	long	lObjID = 0;



	do
	{
		pLayer = pView->GetLayer(0);
		if (!pLayer)
			break;

		//Model Param
		pModel = theApp.GetEvtMain()->GetModelParam();
		//Index
		lObjID = pTeachingObject->GetObjectID();
		//Teaching DrawRect;
		pRect = dynamic_cast<CRavidRect<double>*>(pTeachingObject->GetAt(0));
		stMaskRect = uc.ConvertRavidRectToString(pRect, stSepatator);

		if (nChannel == (int)ELineCamSel::LEFT_VISION)
			pModel.lpszRegionMask_Left[lObjID] = stMaskRect;
		else if (nChannel == (int)ELineCamSel::RIGHT_VISION)
			pModel.lpszRegionMask_Right[lObjID] = stMaskRect;
		else
			break;

		m_pDrawRect[nChannel][lObjID] = pRect;

		theApp.GetEvtMain()->GetModelCtrl().SaveModelParam(pModel);

		DrawMaskInfo(nChannel, pView);

	} while (false);
}

void CEventHandlerMain::FillMaskRect(IN const int& nChannel)
{
	SParameterModelParam pModel;
	CRavidRect<double> pMaskRect;
	CString	stMaskRect = _T("");
	CUtilCommon uc;
	CString	stSepatator = _T("/");

	do
	{
		//Model Param
		pModel = theApp.GetEvtMain()->GetModelParam();

		for (int i = 0; i < DF_MASK_COUNT; i++)
		{
			if (nChannel == (int)ELineCamSel::LEFT_VISION)
				stMaskRect = pModel.lpszRegionMask_Left[i];
			else if (nChannel == (int)ELineCamSel::RIGHT_VISION)
				stMaskRect = pModel.lpszRegionMask_Right[i];

			uc.ConvertStringToRavidRect(stMaskRect, stSepatator, &pMaskRect);
			m_pDrawRect[nChannel][i] = pMaskRect;
		}

	} while (false);
}

void CEventHandlerMain::DrawMaskInfo(IN const int& nChannel, IN CRavidImageView* pView)
{
	CRavidRect<double> pDrawRect;
	CRavidImageViewLayer* pLayer = nullptr;
	CString	stLabel = _T("");

	do
	{
		pLayer = pView->GetLayer(3);
		if (!pLayer)
			break;

		pLayer->Clear();
		for (int i = 0; i < DF_MASK_COUNT; i++)
		{
			pDrawRect = m_pDrawRect[nChannel][i];
			if (pDrawRect.GetArea() > 0)
			{
				pLayer->DrawShape(pDrawRect, GRAY, 1, ERavidImageViewLayerTransparencyColor, ERavidImageViewPenStyle_DASHDOTDOT);
				stLabel.Format(_T("Mask_%d"), i + 1);

				pLayer->DrawText(CRavidPoint<double>(pDrawRect.left, pDrawRect.top), stLabel, BLUE, TRANSPARENCY, 15, true);
			}
		}
		pView->Invalidate();

	} while (false);

}

void CEventHandlerMain::OnOpenModel(_In_ CModelInfo* pModelInfo)
{
	pModelInfo->GetData(&m_modelParam, sizeof(m_modelParam));

	const int nModelNo = pModelInfo->GetModelNumber();

	CLogManager::Write(eLogType_Model, _T("===== Open Model : %d ====="), nModelNo);

	CLightCtrl::PageData sLightData;
	sLightData = SetLightData();
	m_Light.SetStrobe(CLightCtrl::eStrobe_signal13);
	m_Light.SetLightPage(1, sLightData);


	Sleep(50);
	m_Light.GetLightPage(1);


	GetModelCtrl().SaveLastModel();

	CUtilLog::SaveOriginalParamData(pModelInfo);

// 	if(m_Tcp)
// 	{
// 		m_sSendData.nModelNo = nModelNo;
// 		m_Tcp->SendInterfacePacket(m_sSendData);
// 	}
}

void CEventHandlerMain::OnModelParameterSaveChanged()
{
	GetModelCtrl().GetModelParam(m_modelParam);

	CModelInfo* pModelInfo = GetModelCtrl().GetOpenedModelInfo();

	CUtilLog::SaveChangeParamData(pModelInfo);
}
void CEventHandlerMain::OnCloseModelManager()
{
	GetModelCtrl().GetModelParam(m_modelParam);
	GetModelCtrl().SaveModelParam(m_modelParam);
}
void CEventHandlerMain::OnTerminate()
{
}

void CEventHandlerMain::GetPacketName(int nID, CString& stCmd)
{
	switch ((EInterface)nID)
	{
	case EInterface::EInterface_Start:
		stCmd = _T("시퀀스 시작");
		break;
	case EInterface::EInterface_GrabStart:
		stCmd = _T("Grab 시작");
		break;
	case EInterface::EInterface_GrabEnd:
		stCmd = _T("Grab 종료");
		break;
	case EInterface::EInterface_InspectStart:
		stCmd = _T("검사 시작");
		break;
	case EInterface::EInterface_InspectEnd:
		stCmd = _T("검사 종료");
		break;
	case EInterface::EInterface_MsgDataRefresh:
		stCmd = _T("결과 전송");
		break;
	case EInterface::EInterface_CurvedStart:
		stCmd = _T("Curved 시작");
		break;
	default:
		break;
	}
}

void CEventHandlerMain::PrintPacketList(int nChannel)
{
	CString		stCmd = _T("");

	if (m_InterFacePaketData.size() > 0)
	{
		for (std::list<SInterfacePacket*>::iterator it = m_InterFacePaketData.begin(); it != m_InterFacePaketData.end();)
		{
			if (static_cast<int>((*it)->chChannel) == nChannel)
			{
				for (int i = 0; i < (int)EInterface::EInterface_Count; i++)
				{
					if ((*it)->chData[i])
					{
						GetPacketName(i, stCmd);
						CLogManager::Write(0, _T("[CEventHandlerMain] Packet List : %s (%d)"), stCmd, i);
					}
				}
			}
		}
	}
}

bool CEventHandlerMain::ReadInterface(int nChannel, EInterface eIO)
{
	bool bResult = false;
	CString		stMsg = _T("");
	CString		stCmd = _T("");
	int	nOld = 0;
	int	nNew = 0;

	m_cs_Dev.Lock();
	
//	PrintPacketList(nChannel);

	//m_InterFacePaketData.clear();
	

	for(std::list<SInterfacePacket*>::iterator it = m_InterFacePaketData.begin(); it != m_InterFacePaketData.end();)
	{
		if(static_cast<int>((*it)->chChannel) == nChannel)
		{
			if((*it)->chData[(int)eIO])
			{
				nOld = (int)m_InterFacePaketData.size();
				bResult = true;
				switch (eIO)
				{
				case EInterface::EInterface_Start:
				{
					FillGlassInfo((*it)->sGlassInfo);
					stMsg.Format(_T("Glass Info : FlowID [%s], StepID [%s], LotID [%s], GlassID [%s], Date[%s], Time[%s]"),
						m_sAutoGlassInfo.lpszFlowID,
						m_sAutoGlassInfo.lpszStepID,
						m_sAutoGlassInfo.lpszLotID,
						m_sAutoGlassInfo.lpszGlassID,
						m_sAutoGlassInfo.lpszDate,
						m_sAutoGlassInfo.lpszTime);
					CLogManager::Write(0, _T("%s"), stMsg);
					DBGPRINT(_T("%s\r\n"), stMsg);


					break;
				}
				}
				// Free the memory for the current element
				delete *it;
				it = m_InterFacePaketData.erase(it);

				nNew = (int)m_InterFacePaketData.size();

				GetPacketName((int)eIO, stCmd);
				CLogManager::Write(0, _T("[CEventHandlerMain] 수신 데이터 (삭제) : %s (%d)"), stCmd, eIO);
				//CLogManager::Write(0, _T("[CEventHandlerMain] (삭제) Interface Data Count : %d /%d "), nOld, nNew);
				break;
			}
			else
			{
				++it;
			}

		}
		else
		{
			delete* it;
			it = m_InterFacePaketData.erase(it);
			//++it;
		}
	}

	m_cs_Dev.Unlock();

	return bResult;
}
int* CEventHandlerMain::ReadModelNo()
{
	return &m_sRecvData.nModelNo;
}
CString CEventHandlerMain::ReadFlowID()
{
	CString strReturn(m_sRecvData.sGlassInfo.lpszFlowID);
	return strReturn;
}
bool CEventHandlerMain::WriteInterface(EInterface eIO, bool bOn)
{
	bool bReturn = false;

	do
	{
		m_sSendData.Clear();
		m_sSendData.chHead = EHead_Seq;
		m_sSendData.chChannel = 0;
		m_sSendData.chData[(int)eIO] = (char)bOn;
		int nSize = sizeof(m_sSendData);
		m_cs_Dev.Lock();
		m_Tcp->SendInterfacePacket(m_pClient[(int)ESocketHead::eInterface], m_sSendData);
		m_cs_Dev.Unlock();
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CEventHandlerMain::WritePcState(EInterface eIO, const word& wPcTemp, const CString& pcVersion)
{
	bool bReturn = false;
	char chVersion[(DF_PC_STATE_COUNT - 1) * 2];
	CStringA	strA;

	ZeroMemory(chVersion, sizeof(char) * ((DF_PC_STATE_COUNT - 1) * 2));

	do
	{
		m_sSendData.Clear();
		m_sSendData.chHead = EHead_Seq;
		m_sSendData.chChannel = EChannel_SOCKET::EChannel_Short;
		m_sSendData.chData[(int)eIO] = (char)true;
		m_sSendData.wPcState[0] = wPcTemp;

		strA = pcVersion;
		sprintf_s(chVersion, "%s", strA.GetBuffer());
		CopyMemory(&m_sSendData.wPcState[1], chVersion, strA.GetLength() + 1);

		int nSize = sizeof(m_sSendData);
		m_cs_Dev.Lock();
		m_Tcp->SendInterfacePacket(m_pClient[(int)ESocketHead::eInterface], m_sSendData);
		m_cs_Dev.Unlock();
		bReturn = true;
	} while (false);

	return bReturn;
}

CLightCtrl::PageData CEventHandlerMain::SetLightData()
{
	CLightCtrl::PageData pageData;

	for(int i = 0; i < 4; i++)
	{
		pageData.nLightValue[i] = GetModelParam().nLightValue[i];
		pageData.nOntime[i] = GetModelParam().nLightOntime[i];
	}

	return pageData;
}

CString CEventHandlerMain::GetLogPath(eLogPath eLogType)
{
	CString strPath = _T("D:");

	CString strLogFilePath;

	switch(eLogType)
	{
	case eLogPath_CreackImage:
		strLogFilePath.Format(_T("%s\\Creck Image"), strPath);
		break;

	case eLogPath_CreackCsv:
		strLogFilePath.Format(_T("%s\\Creack Data"), strPath);
		break;
	default:
		break;
	}

	return strLogFilePath;

	return CString();
}

bool CEventHandlerMain::SaveImage(CString strID, ELineCamSel eCam, CRavidImage* pImage, int count)
{
	if(!strID)
		strID.Format(_T("Test"));

	if(!pImage)
		return false;

	CString strFilePath;
	CString strDate = GetLogDate();
	CString strTime = GetLogTime();
	CString strPath = GetLogPath(eLogPath_CreackImage);
	CString strCount;

	switch (eCam)
	{
	case ELineCamSel::LEFT_VISION:
	{
		strCount.Format(_T("Left\\%02d"), count + 1);
		break;
	}
	case ELineCamSel::RIGHT_VISION:
	{
		strCount.Format(_T("Right\\%02d"), count + 1);
		break;
	}
	}
	strFilePath.Format(_T("%s\\%s\\%s\\%s\\%s.bmp"), strPath, strDate, strTime.Left(6), strID, strCount);
	CUtilLog::SaveImage(pImage, strFilePath);

	return true;
}

//bool CEventHandlerMain::SaveData(int nCh)
//{
//	double dbl_Max = -1;
//	double dbl_Min = 100000;
//
//	CString strPath = GetLogPath(eLogPath_CreackCsv);
//	CString strDate = GetLogDate();
//	CString strTime = GetLogTime();
//	CString strData;
//
//
//	strPath.AppendFormat(_T("\\%s"), strDate);
//
//	if ((ELineCamSel)nCh == ELineCamSel::LEFT_VISION)
//		strPath.AppendFormat(_T("\\Crack_Curve1"));
//	else if ((ELineCamSel)nCh == ELineCamSel::RIGHT_VISION)
//		strPath.AppendFormat(_T("\\Crack_Curve2"));
//	else
//		return false;
//
//	strPath.AppendFormat(_T("\\CrackCurve_%s.csv"), strTime);
//
//	for (int i = 0; i <= GetCrackInspector()->GetCrackData(nCh)->m_lCrackCurveStep; i++)
//	{
//		double dblCrackData = GetCrackInspector()->GetCrackData(nCh)->m_dblCrackPos[i];
//
//		strData.Format(_T("%.3f\n"), dblCrackData * PXL_RESOLUTION);
//
//		if (dblCrackData * PXL_RESOLUTION > 0)
//		{
//			dbl_Max = __max(dbl_Max, dblCrackData * PXL_RESOLUTION);
//			dbl_Min = __min(dbl_Min, dblCrackData * PXL_RESOLUTION);
//		}
//
//		if (i == GetCrackInspector()->GetCreackCurvStep())
//			strData.Format(_T("min:%.3f\tmax:%.3f\tdiff:%.3f\n"), dbl_Min, dbl_Max, dbl_Max - dbl_Min);
//
//		CUtilLog::SaveCsvData(_T(""), strData, strPath);
//
//	}
//
//	//GetCrackInspector()->SetMinData(dbl_Min);
//	//GetCrackInspector()->SetMaxData(dbl_Max);
//	//GetCrackInspector()->SetDiffData(dbl_Max - dbl_Min);
//
//	return true;
//}

bool CEventHandlerMain::ResetSocketStatus()
{
	SetSeqStart(false);
	SetSeqGlassID(false);
	SetSeqGrab(false);
	SetSeqInspEnd(false);
	SetSeqData(false);
	SetSeqResult(false);


	return false;
}

bool CEventHandlerMain::Initialize()
{
	bool bReturn = false;

	do
	{
		if(!m_Tcp)
			m_Tcp = new CTcpPacket();

		if(!m_pBgDeviceCheck)
			m_pBgDeviceCheck = new CBackgroundDeviceCheck;
		if(!m_pBgInterface)
			m_pBgInterface = new CBackgroundInterface;

		if(m_pBgDeviceCheck)
			m_pBgDeviceCheck->Run();

		if(m_pBgInterface)
			m_pBgInterface->Run();

		StartThreadImgData();
		StartThreadPcState();

		FillMaskRect((int)ELineCamSel::LEFT_VISION);
		FillMaskRect((int)ELineCamSel::RIGHT_VISION);

		//FileCleaner();

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CEventHandlerMain::Terminate()
{
	bool bRet = false;

	do
	{
		if (m_Tcp)
		{
			delete m_Tcp;
			m_Tcp = nullptr;
		}

		if (m_pBgDeviceCheck)
		{
			m_pBgDeviceCheck->Stop();
			Sleep(100);
			delete m_pBgDeviceCheck;
			m_pBgDeviceCheck = nullptr;
		}
		if (m_pBgInterface)
		{
			m_pBgInterface->Stop();
			Sleep(100);
			delete m_pBgInterface;
			m_pBgInterface = nullptr;
		}

		m_FileCleaner.Terminate();
		StopThreadImgData();
		StopThreadPcState();
	} while (false);

	return bRet;
}

void CEventHandlerMain::SocketInit()
{

	for(int i = 0; i < (int)ESocketHead::eSocketCount; ++i)
	{
		m_pClient[i] = dynamic_cast<CDeviceTcpClient*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceTcpClient), (long)i));

		if(m_pClient[i] != nullptr)
		{
			if(m_pClient[i]->IsInitialized() == false)
			{
				Sleep(10);
				m_pClient[i]->Initialize();

			}
			else
			{

			}

		}
		else
		{
			//error
			//return;
		}
	}
}

void CEventHandlerMain::CameraInit()
{
#if 1
	//Device 생성..
	for (int i = 0; i < (int)ELineCamSel::LINE_VISONCOUNT; i++)
	{
		CDeviceEuresysGrablinkFull* pCamDev = NULL;
		pCamDev = dynamic_cast<CDeviceEuresysGrablinkFull*> (CDeviceManager::GetDeviceByObjectID(typeid(CDeviceEuresysGrablinkFull), i));

		if (pCamDev == NULL)
		{
			CString strT;
			continue;

		}
		pCamDev->Initialize();
		Sleep(10);
		CCamEuresysGrablinkFull* pCam = new CCamEuresysGrablinkFull(pCamDev, (ELineCamSel)i);
		pCam->SetObjectID(i);

		CEventHandlerManager::AddEventHandler(pCam);

		LineCam.insert(std::make_pair((ELineCamSel)i, pCam));

		if (pCam->Open() == true)
		{
			int nCheck = 0;
		}


		if (pCam->IsOpened() == false)
		{
			//init Fail
			int cheCk = 0;
		}

	}
#else
	CString strMsg;
	CDeviceEuresysGrablinkFull* pCamera[eDeviceCamera_Count];
	for (int i = 0; i < eDeviceCamera_Count; i++)
	{
		pCamera[i] = dynamic_cast<CDeviceEuresysGrablinkFull*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceEuresysGrablinkFull), i));

		if (pCamera[i])
		{
			if (pCamera[i]->Initialize() == EDeviceInitializeResult_OK)
				strMsg.Format(_T("[Initialize] Camera Initialized Successed - %d"), i);
			else
				strMsg.Format(_T("[Initialize] Camera Initialized Failed - %d"), i);
		}
		else
			strMsg.Format(_T("[Initialize] Camera Get Pointer Error - Checked Device & Setting File"));

		CLogManager::Write(eLogType_Device, strMsg);
	}
#endif // 1


}

void CEventHandlerMain::CameraTerminate()
{
#if 1
	for (auto item : LineCam)
	{
		//item.second->Close();
	}

	LineCam.clear();
#else
	CString strMsg = _T("");

	do
	{
		for (int i = 0; i < eDeviceCamera_Count; i++)
		{
			m_pCamera[i] = dynamic_cast<CDeviceEuresysGrablinkFull*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceEuresysGrablinkFull), i));
			if (m_pCamera[i])
			{
				if (m_pCamera[i]->IsInitialized())
				{
					if (m_pCamera[i]->Terminate() == EDeviceTerminateResult_OK)
						strMsg.Format(_T("[Terminate] Camera Terminate Successed - %d"), i);
					else
						strMsg.Format(_T("[Terminate] Camera Terminate Failed - %d"), i);

					CLogManager::Write(eLogType_Device, strMsg);
				}
			}
		}

	} while (false);
#endif // 1

}

bool CEventHandlerMain::LoadImageInfo(int nChannel, CString strPath)
{
	do
	{
	//	CImageViewMain* pImgView = dynamic_cast<CImageViewMain*>(CUIManager::FindView(typeid(CImageViewMain), nChannel));
	//	if (!pImgView)
	//		return false;

	//	CRavidImage rImage;
	//	CString strSelect;

	//	int nLength = 20;// pEventhCam->GetLineLength();

	//	for (int i = 0; i < nLength; i++)
	//	{
	//		strSelect = strPath;
	//		strSelect.AppendFormat(_T("\\%d.bmp"), i);

	//		rImage.Load(strSelect);

	//		memcpy(pEventhCam->GetCameraBuffer()->GetBuffer() + rImage.GetImageSizeByte()*i, rImage.GetBuffer(), rImage.GetImageSizeByte());

	//		pImgView->SetImageInfo(pEventhCam->GetCameraBuffer());
	//		pImgView->Invalidate();
	//		Sleep(50);
	//	}

	} while (false);
	return true;
}

CEventHandlerBase::EEventHandlerCloseMethod CEventHandlerMain::OnClose()
{
	if (AfxMessageBox(_T("프로그램을 종료 하시겠습니까?"), MB_YESNO) == IDYES)
	{

		CSequenceManager::Stop();
		CLogManager::Write(0, _T("----- Exit Program -----"));

		Sleep(1000);

		Terminate();
		TerminateDevice();

		Sleep(1000);

		return EEventHandlerCloseMethod_Exit;
	}
	else
	{

		return EEventHandlerCloseMethod_DoNotExit;
	}

}

//void CEventHandlerMain::SetResultCrack(EInpLineCam eCam, CRACK_DATA& crackData)
//{
//	do
//	{
//		m_ResultCrackData.FillResultCrackData(eCam, crackData);
//	} while (false);
//}

//bool CEventHandlerMain::WriteCrackData()
//{
//	bool bRet = false;
//
//	do
//	{
//		m_vecResult.push_back(m_ResultCrackData);
//		bRet = true;
//	} while (false);
//
//	return bRet;
//}

//bool CEventHandlerMain::StartThreadResult()
//{
//	bool bReturn = false;
//
//	do
//	{
//		CreateRavidThreadContext(pContext)
//		{
//			ResultCrackData	result;
//			CDeviceTcpClient*	pClient = nullptr;
//			m_bThreadReault = true;
//			while (m_bThreadReault)
//			{
//				if (theApp.GetEvtMain()->m_vecResult.size() > 0)
//				{
//					result = theApp.GetEvtMain()->m_vecResult.back();
//					theApp.GetEvtMain()->m_vecResult.pop_back();
//
//					pClient = theApp.GetEvtMain()->GetSocket(ESock_Port_1);
//
//					m_cs_Dev.Lock();
//					m_Tcp->SendCrackDataPacket(pClient, result);
//					m_cs_Dev.Unlock();
//
//				}
//				//ResponceStartStop();
//				Sleep(SOCKET_INTERVAL);
//
//			}
//			/*CString stMstPath = DBG_TEST_IMG_PATH;
//			CString stPath = _T("");
//			CStringArray	stPathArray;
//			int				nArraySize = 0;
//			int				nLoopIdx = 0;
//			long lObjID = 0;
//			m_lDbgLoopCnt = 0;
//			m_dblOldMemStart = 0.;
//			m_dblOldMemEnd = 0.;
//
//			m_bThreadCam = true;
//
//			lObjID = GetObjectID();
//			stPath = stMstPath + GetCameraName(lObjID);
//
//			FindTargetFiles(stPath, stPathArray);
//			nArraySize = (int)stPathArray.GetSize();
//
//			if (nArraySize == 0)
//				m_bThreadCam = false;
//
//			while (m_bThreadCam)
//			{
//				if (nLoopIdx + 1 >= nArraySize)
//				{
//					nLoopIdx = 0;
//				}
//				else
//				{
//					nLoopIdx++;
//				}
//				RunTestInspect(lObjID, stPathArray[nLoopIdx]);
//				Sleep(1500);
//			}
//			stPathArray.RemoveAll();*/
//		};
//		CThreadHelper::Run(pContext);
//		m_pThreadReault = pContext;
//
//		bReturn = true;
//	} while (false);
//	return bReturn;
//}
//
//void CEventHandlerMain::StopThreadResult()
//{
//	if (m_bThreadReault)
//	{
//		m_bThreadReault = false;
//
//		if (m_pThreadReault)
//		{
//			CThreadHelper::Wait(m_pThreadReault, 1000);
//		}
//	}
//
//}

bool CEventHandlerMain::WriteInspImageData(EInpLineCam eCam, CRavidImage* rvImg)
{
	bool bRet = false;
	CRavidImage*	prvImg = nullptr;

	do
	{
		prvImg = new CRavidImage;
		prvImg->Copy(rvImg);

		//prvImg->Save(_T("D:\\save.bmp"));

		//prvImg->Save(_T("S:\\ShortImg.bmp"));


		m_InspImgData[(int)eCam].FillInpectImageData(EChannel_Short, (DWORD)eCam, *prvImg);
		m_vecInspImgData.push_back(m_InspImgData[(int)eCam]);

		delete prvImg;
		prvImg = nullptr;

#if 0
		InpectImageData	InspImgData;

		InspImgData = m_vecInspImgData.back();

		m_vecInspImgData.pop_back();

		delete InspImgData.bImgBuffer;
		InspImgData.bImgBuffer = nullptr;
#endif // 1


		bRet = true;
	} while (false);

	return bRet;
}

bool CEventHandlerMain::StartThreadImgData()
{
	bool bReturn = false;

	do
	{
		CreateRavidThreadContext(pContext)
		{
			InpectImageData	InspImgData;
			CDeviceTcpClient*	pClient = nullptr;
			m_bThreadImgData = true;
			while (m_bThreadImgData)
			{
				if (theApp.GetEvtMain()->m_vecInspImgData.size() > 0)
				{
					InspImgData = theApp.GetEvtMain()->m_vecInspImgData.back();
					theApp.GetEvtMain()->m_vecInspImgData.pop_back();

					pClient = theApp.GetEvtMain()->GetSocket((int)ESocketHead::eImage);

					if (pClient != nullptr && pClient->IsInitialized() == true)
					{
						DBGPRINT(_T("Send Start \r\n"));
						m_cs_Dev.Lock();
						m_Tcp->SendImageDataPacket(pClient, InspImgData);
						m_cs_Dev.Unlock();
						DBGPRINT(_T("Send End : SendByte : %lld\r\n"), pClient->GetTotalSentBytes());
						InspImgData.ClearBuffer();
					}
					else
					{
						DBGPRINT(_T("Socket Disconnect\r\n"));
					}

					delete InspImgData.bImgBuffer;
					InspImgData.bImgBuffer = nullptr;
				}
				ResponceStartStop();
				Sleep(SOCKET_INTERVAL);

			}
		};
		CThreadHelper::Run(pContext);
		m_pThreadImgData = pContext;

		bReturn = true;
	} while (false);
	return bReturn;
}

void CEventHandlerMain::StopThreadImgData()
{
	if (m_bThreadImgData)
	{
		m_bThreadImgData = false;

		if (m_pThreadImgData)
		{
			CThreadHelper::Wait(m_pThreadImgData, 1000);
		}
	}

}

bool CEventHandlerMain::ResponceStartStop()
{
	bool bRet = false;
	word wCurTemp = 0;
	CString strCurVersion = _T("");
	CFormViewTop* pTop = dynamic_cast<CFormViewTop*>(CUIManager::FindView(typeid(CFormViewTop)));

	do
	{
		if (pTop == nullptr)
			break;

		if (ReadInterface((int)EChannel_SOCKET::EChannel_Short, EInterface::EInterface_REQ_Start))
		{
			if (CSequenceManager::IsRunning() == false)
			{
				pTop->RunStart();
			}
			CLogManager::Write(0, _T("Response Start"));
		}

		if (ReadInterface((int)EChannel_SOCKET::EChannel_Short, EInterface::EInterface_REQ_Stop))
		{
			if (CSequenceManager::IsRunning() == true)
			{
				pTop->RunStop();
			}
			CLogManager::Write(0, _T("Response Stop"));
		}

		bRet = true;
	} while (false);

	return bRet;
}


bool CEventHandlerMain::ResponcePcState()
{
	bool bRet = false;
	word wCurTemp = 0;
	CString strCurVersion = _T("");

	do
	{
		wCurTemp = theApp.GetPcTemp();
		strCurVersion = theApp.GetVerStr();
		if((wCurTemp != m_wPreTemplature) || (strCurVersion.Compare(m_strPreVersion) != 0))
		//if (theApp.GetEvtMain()->ReadInterface(EChannel_Short, EInterface::EInterface_CurPcState))
		{
			theApp.GetEvtMain()->WritePcState(EInterface::EInterface_CurPcState, wCurTemp, strCurVersion);
			m_wPreTemplature = wCurTemp;
			m_strPreVersion = strCurVersion;
			CLogManager::Write(0, _T("Send PC State : Temp [%.02f], Version [%s]"), (double)m_wPreTemplature / 10., m_strPreVersion);
		}
		bRet = true;
	} while (false);

	return bRet;
}

bool CEventHandlerMain::StartThreadPcState()
{
	bool bReturn = false;

	do
	{
		CreateRavidThreadContext(pContext)
		{
			m_bThreadPcState= true;
			while (m_bThreadPcState)
			{
				ResponcePcState();
				//ResponceStartStop();
				Sleep(PC_STATE_INTERVAL);
			}
		};
		CThreadHelper::Run(pContext);
		m_pThreadPcState= pContext;

		bReturn = true;
	} while (false);
	return bReturn;
}

void CEventHandlerMain::StopThreadPcState()
{
	if (m_bThreadPcState)
	{
		m_bThreadPcState = false;

		if (m_pThreadPcState)
		{
			CThreadHelper::Wait(m_pThreadPcState, 3000);
		}
	}

}

bool CEventHandlerMain::SendResultData(GLASS_DATA::eInspectType eType/*,GLASS_DATA *pData*/)
{
	bool bReturn = false;

	GLASS_DATA eGlassDara;

	CString strLog = _T("");

	CPacket* sSendPacket = new CPacket;

	std::vector<char>pVecPaket;

	pVecPaket.clear();

	size_t structSize;

	eGlassDara.Clear();

	do
	{
		switch (eType)
		{
		case GLASS_DATA::eInspectType::INSPECT_CRACK:
		{
			eGlassDara.nGlassInspectInfo = GLASS_DATA::eInspectType::INSPECT_CRACK;
			eGlassDara.eChannel = GLASS_DATA::ePacketClinetType::eClient_Short;

			eGlassDara.sCrack_Data[0] = *(theApp.GetEvtMain()->GetCrackInspector()->GetCrackData((int)EInpLineCam::LEFT_VISION));
			eGlassDara.sCrack_Data[1] = *(theApp.GetEvtMain()->GetCrackInspector()->GetCrackData((int)EInpLineCam::RIGHT_VISION));

			structSize = sizeof('#') + sizeof(GLASS_DATA) + sizeof('&');
			pVecPaket.resize(structSize);
			pVecPaket[0] = '#';

			memcpy(pVecPaket.data() + 1, &eGlassDara, sizeof(GLASS_DATA));


			pVecPaket.back() = '&';

			bReturn &= sSendPacket->SetData(pVecPaket.data(), structSize);

			if (m_pClient[(int)ESocketHead::eResult]->Send(sSendPacket) != ECommSendResult_OK)
				bReturn &= false;
		}
		break;

		case GLASS_DATA::eInspectType::INSPECT_SIDE:
		{
			eGlassDara.nGlassInspectInfo = GLASS_DATA::eInspectType::INSPECT_SIDE;
			eGlassDara.eChannel = GLASS_DATA::ePacketClinetType::eClient_Short;

			//eGlassDara.m_sSide_Data = *(theApp.GetEvtMain()->GetGapInspecotr()->GetGapData());
			eGlassDara.sSide_Data.Clear();

			structSize = sizeof('#') + sizeof(GLASS_DATA) + sizeof('&');
			pVecPaket.resize(structSize);
			pVecPaket[0] = '#';

			memcpy(pVecPaket.data() + 1, &eGlassDara, sizeof(GLASS_DATA));


			pVecPaket.back() = '&';

			bReturn &= sSendPacket->SetData(pVecPaket.data(), structSize);

			if (m_pClient[(int)ESocketHead::eResult]->Send(sSendPacket) != ECommSendResult_OK)
				bReturn &= false;
		}
		break;

		case GLASS_DATA::eInspectType::INSPECT_GRIND:
		{
			eGlassDara.nGlassInspectInfo = GLASS_DATA::eInspectType::INSPECT_GRIND;
			eGlassDara.eChannel = GLASS_DATA::ePacketClinetType::eClient_Short;

			eGlassDara.sChamfer_Data[0].Clear();// = *(theApp.GetEvtMain()->GetGrinderInspecotr()->GetGrinderData(2));
			eGlassDara.sChamfer_Data[1].Clear();// = *(theApp.GetEvtMain()->GetGrinderInspecotr()->GetGrinderData(3));

			structSize = sizeof('#') + sizeof(GLASS_DATA) + sizeof('&');
			pVecPaket.resize(structSize);
			pVecPaket[0] = '#';

			memcpy(pVecPaket.data() + 1, &eGlassDara, sizeof(GLASS_DATA));


			pVecPaket.back() = '&';

			bReturn &= sSendPacket->SetData(pVecPaket.data(), structSize);

			if (m_pClient[(int)ESocketHead::eResult]->Send(sSendPacket) != ECommSendResult_OK)
				bReturn &= false;
		}
		break;

		case GLASS_DATA::eInspectType::INSPECT_ALL_RESULT:
		{
			eGlassDara.nGlassInspectInfo = GLASS_DATA::eInspectType::INSPECT_ALL_RESULT;
			eGlassDara.eChannel = GLASS_DATA::ePacketClinetType::eClient_Short;

			//여기서 Glass ID 등...
			eGlassDara.sCrack_Data[0] = *(theApp.GetEvtMain()->GetCrackInspector()->GetCrackData((int)ELineCamSel::LEFT_VISION));
			eGlassDara.sCrack_Data[1] = *(theApp.GetEvtMain()->GetCrackInspector()->GetCrackData((int)ELineCamSel::RIGHT_VISION));

			eGlassDara.sSide_Data.Clear(); // = *(theApp.GetEvtMain()->GetGapInspecotr()->GetGapData());

			eGlassDara.sChamfer_Data[0].Clear();	// = *(theApp.GetEvtMain()->GetGrinderInspecotr()->GetGrinderData(2));
			eGlassDara.sChamfer_Data[1].Clear();	// = *(theApp.GetEvtMain()->GetGrinderInspecotr()->GetGrinderData(3));

			structSize = sizeof('#') + sizeof(GLASS_DATA) + sizeof('&');
			pVecPaket.resize(structSize);
			pVecPaket[0] = '#';

			memcpy(pVecPaket.data() + 1, &eGlassDara, sizeof(GLASS_DATA));

			pVecPaket.back() = '&';

			bReturn &= sSendPacket->SetData(pVecPaket.data(), structSize);

			if (m_pClient[(int)ESocketHead::eResult]->Send(sSendPacket) != ECommSendResult_OK)
				bReturn &= false;
		}

		break;

		default:
			break;
		}

		delete sSendPacket;
		sSendPacket = nullptr;
	} while (false);

	return bReturn;
}

void CEventHandlerMain::GetObjectName(int nObjID, CString& stName)
{
	switch ((ELineCamSel)nObjID)
	{
	case ELineCamSel::LEFT_VISION:
	{
		stName = _T("[Left] ");
		break;
	}
	case ELineCamSel::RIGHT_VISION:
	{
		stName = _T("[Right] ");
		break;
	}
	default:
		break;
	}
}

bool CEventHandlerMain::FileCleaner()
{
	bool bReturn = false;

	do
	{
		CModelInfo* pModelInfo = GetModelCtrl().GetOpenedModelInfo();
		if (!pModelInfo)
			break;

		SParameterModelParam sParam = GetModelParam();
		//if (!pModelInfo->GetData(&sParam, sizeof(sParam)))
		//	break;


		CString strPath;
		strPath.Format(DF_PATH_REPORT_IMG);

		m_FileCleaner.SetRemoveFileAttribute(true);
		m_FileCleaner.SetRecursive(true);
		m_FileCleaner.SetLimitDriveVolume(true);
		m_FileCleaner.SetExpirationDate(sParam.dblHdd_Disk_Day);
		m_FileCleaner.SetDriveVolumeLimitPercentage((float)sParam.dblHdd_Disk_Percent);
		m_FileCleaner.AddDeletingFolder(strPath);

		m_FileCleaner.Initialize();

		bReturn = true;

	} while (false);

	return bReturn;
}

bool CEventHandlerMain::LoadMergeImage(OUT CRavidImage* pImg, IN const int& nID, IN const CString& strImgPath)
{
	bool bRet = false;
	int				nPartitialCount;
	int				nSizeX = 0, nSizeY = 0;
	CString strImgFileName = _T("");
	CString strLoadFileName = _T("");
	CString			strPartitial = _T("");
	CString	strType = _T("");
	EAlgorithmResult rt;
	CRavidImage*	pLoadImg = nullptr;
	int nShotBufSize = 0;// (int)(pImgInfo->GetSizeX() * nPageLength);

	do
	{
		strType = _T(".jpg");
		pLoadImg = new CRavidImage;

		GetInspectImageName(strImgFileName, nID, strImgPath);
		nPartitialCount = GetPartitialImageCnt(nID);

		if (nPartitialCount > 1)
		{
			for (int nCnt = 0; nCnt < nPartitialCount; nCnt++)
			{
				bRet = false;
				strPartitial.Format(_T("_%d%s"), nCnt + 1, strType);
				strLoadFileName = MergeImgName(strImgFileName, strPartitial);
				rt = pLoadImg->Load(strLoadFileName);
				if (rt != EAlgorithmResult_OK)
					break;

				if (nCnt == 0)
				{
					nSizeX = (int)pLoadImg->GetSizeX();
					nSizeY = (int)pLoadImg->GetSizeY();
					nShotBufSize = (int)(nSizeX * nSizeY);
				}

				memcpy(pImg->GetBuffer() + (nShotBufSize * nCnt), pLoadImg->GetBuffer(), nShotBufSize);
				bRet = true;
			}
		}
		else
		{
			strLoadFileName = MergeImgName(strImgFileName, strType);
			rt = pImg->Load(strLoadFileName);
			if (rt != EAlgorithmResult_OK)
				break;
			bRet = true;
		}

	} while (false);

	if (pLoadImg != nullptr)
	{
		delete pLoadImg;
		pLoadImg = nullptr;
	}

	return bRet;
}
