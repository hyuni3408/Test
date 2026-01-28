#include "stdafx.h"
#include "SequenceMain.h"

CSequenceMain::CSequenceMain()
{
	SetStep(eReady);
}

CSequenceMain::~CSequenceMain()
{
}

void CSequenceMain::OnStart()
{

	SetStep(eIble);
}

void CSequenceMain::OnPause()
{
	OnStop();
}

void CSequenceMain::OnStop()
{
	theApp.GetEvtMain()->m_Light.SetLightAllON(false);
	theApp.GetEvtMain()->SetInspectCrackEnd((int)ELineCamSel::LEFT_VISION, false);
	theApp.GetEvtMain()->SetInspectCrackEnd((int)ELineCamSel::RIGHT_VISION, false);
	theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->Stop();
	theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->Stop();


	//packet clear
	theApp.GetEvtMain()->SocketClear();


	//Clear

	theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->SetShotCount(0);
	theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->SetShotCount(0);


	theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->ClearGrabBuffer();
	theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->ClearGrabBuffer();

	for (int i = 0; i < 2; i++)
	{
		CImageViewCustom* pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), (long)i));
		pImgView->GetLayer(0)->Clear();
		pImgView->Invalidate();
	}


	SetStep(eIble);
}

//bool CSequenceMain::ResponcePcState()
//{
//	bool bRet = false;
//
//	do 
//	{
//		if (theApp.GetEvtMain()->ReadInterface(EChannel_Short, EInterface::EInterface_CurPcState))
//		{
//			theApp.GetEvtMain()->WritePcState(EInterface::EInterface_CurPcState, theApp.GetPcTemp(), theApp.GetVerStr());
//		}
//		bRet = true;
//	} while (false);
//
//	return bRet;
//}

bool CSequenceMain::Work()
{
	Sleep(1);

	//ResponcePcState();


	switch (GetStep())
	{
	case eIble:
	{
		//첫 시작 초기화
		//MelsecRead
		//intt..?
		SetStep(eReady);
		break;
	}

	case eReady:
	{
		if (theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->GetGrabbing())
			theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->Stop();

		if (theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->GetGrabbing())
			theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->Stop();

		theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->SetShotCount(0);
		theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->SetShotCount(0);

		theApp.GetEvtMain()->ClearGlassInfo();
		theApp.GetEvtMain()->SocketClear();

		CLogManager::Write(0, _T("[Seq.] [Main] Step Ready #########################################"));
		SetStep(eWait);

		break;
	}

	case eWait:
	{
		if (theApp.GetEvtMain()->ReadInterface(EChannel_Short, EInterface::EInterface_Start))
		{
			theApp.GetEvtMain()->GetCrackInspector()->ClearCrackData();
			CLogManager::Write(0, _T("[Seq.] [Main] Crack Data clear ##################################"));


			CLogManager::Write(0, _T("[Seq.] [Main] Step Wait #########################################"));
			SetStep(eStart);
		}
		else
		{
			theApp.GetEvtMain()->SocketClear();
		}
		break;
	}
	case eStart:
	{
		if (theApp.GetEvtMain()->WriteInterface(EInterface::EInterface_Start, true))
		{
			SAutoRunInfo* Info = nullptr;
			CFormViewMain* pFormMain = dynamic_cast<CFormViewMain*>(CUIManager::FindView(typeid(CFormViewMain)));
			if (!pFormMain)
				break;

			Info = &theApp.GetEvtMain()->GetGlassInfo();
			//Glass Info Update
			pFormMain->SetGlassData(1, Info->lpszGlassID, Info->lpszFlowID, Info->lpszStepID, Info->lpszLotID);

			CLogManager::Write(0, _T("[Seq.] [Main] Step Start #########################################"));
			//
			SetStep(eGrabStart);
		}
		break;
	}

	case eGrabStart:
	{
		if (theApp.GetEvtMain()->ReadInterface(EChannel_Short, EInterface::EInterface_GrabStart))
		{

			CLogManager::Write(0, _T("[Seq.] [Main] Step Grab Start #########################################"));

			//Inspect End 초기화
			theApp.GetEvtMain()->SetInspectCrackEnd((int)ELineCamSel::LEFT_VISION, false);
			theApp.GetEvtMain()->SetInspectCrackEnd((int)ELineCamSel::RIGHT_VISION, false);

			theApp.GetEvtMain()->m_Light.SetLightAllON(true);

			theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->ContinuousGrab();
			theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->ContinuousGrab();

			// Log TIme
			theApp.GetEvtMain()->SetLogDateTime();

			// Seq Insp Flag
			theApp.GetEvtMain()->SetInspectFlag((int)ELineCamSel::LEFT_VISION, true);
			theApp.GetEvtMain()->SetInspectFlag((int)ELineCamSel::RIGHT_VISION, true);

			theApp.GetEvtMain()->SetSeqGrab(true);


			Sleep(10);
			SetStep(eCheckGrabing);
		}
		/*else
		{
			if (m_pcTimeOut.GetElapsedTime() > 100)
			{
				theApp.GetEvtMain()->WriteInterface(EInterface::EInterface_Start, true);
				CLogManager::Write(0, _T("[Seq.] [Main] Step Start [Retray] #########################################"));
				SetStep(eStart);
			}
		}
		break;*/
	}
	case eCheckGrabing:
	{
		if (theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->GetGrabbing() &&
			theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->GetGrabbing())
		{
			m_pcTimeOut.Start();
			CLogManager::Write(0, _T("[Seq.] [Main] Step Grabing #########################################"));
			SetStep(eGrabEnd);
		}

		break;
	}
	case eGrabEnd:
	{

		if (!theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->GetGrabbing() &&
			!theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->GetGrabbing())
		{
			//GrabEnd
			CLogManager::Write(0, _T("[Seq.] [Main] Step Grab End #########################################"));
			theApp.GetEvtMain()->WriteInterface(EInterface::EInterface_GrabEnd, true);
			theApp.GetEvtMain()->m_Light.SetLightAllON(false);
			SetStep(eInspectStart);
		}
		else
		{
			if (m_pcTimeOut.GetElapsedTime() > DF_INTERVAL_10S)
			{
				SetStep(eTimeOut);
			}
		}
		break;
	}
	case eTimeOut:
	{
		SErrorInfo sErrorInfo;
		sErrorInfo.eErrorPart = EErrorPart_Sequence;
		sErrorInfo.eErrorNumber = EErrorSequenceNo_01;
		theApp.GetEvtMain()->SetDeviceNumFlag(true);
		InsertAlarm(sErrorInfo);
		CLogManager::Write(0, 2, _T("[Seq.] [Main] Sequence Time Over 10 Sec #########################################"));
		SetStep(eCameraStop);

		break;
	}

	case eCameraStop:
	{
		if (theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->GetGrabbing())
			theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->Stop();

		if (theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->GetGrabbing())
			theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->Stop();

		CLogManager::Write(0, 2, _T("[Seq.] [Main] Grab Check & All Camera Stop #########################################"));
		SetStep(eReady);
		break;
	}
	case eInspectStart:
	{
		theApp.GetEvtMain()->WriteInterface(EInterface::EInterface_InspectStart, true);
		CLogManager::Write(0, _T("[Seq.] [Main] Step Inspect Start #########################################"));
		SetStep(eInspectStartCheck);
		break;
	}
	case eInspectStartCheck:
	{
		if (theApp.GetEvtMain()->ReadInterface(EChannel_Short, EInterface::EInterface_InspectStart))
			SetStep(eInspectEnd);
		break;
	}
	case eInspectEnd:
	{
		if (theApp.GetEvtMain()->GetInspectCrackEnd((int)ELineCamSel::LEFT_VISION) &&
			theApp.GetEvtMain()->GetInspectCrackEnd((int)ELineCamSel::RIGHT_VISION))
		{

			CLogManager::Write(0, _T("[Seq.] [Main] Step Inspect End #########################################"));
			theApp.GetEvtMain()->WriteInterface(EInterface::EInterface_InspectEnd, true);
			theApp.GetEvtMain()->SetSeqGrab(false);
			/*theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->Stop();
			theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->Stop();*/

			SetStep(eInspectEndCheck);
		}
		break;
	}
	case eInspectEndCheck:
	{
		if (theApp.GetEvtMain()->ReadInterface(EChannel_Short, EInterface::EInterface_InspectEnd))
			SetStep(eMsgDataRefresh);
		break;
	}

	case eMsgDataRefresh:
	{
		/*theApp.GetEvtMain()->GetCrackInspector((int)EInpLineCam::LEFT_VISION)->SaveData_Crack_Curve();
		theApp.GetEvtMain()->GetCrackInspector((int)EInpLineCam::RIGHT_VISION)->SaveData_Crack_Curve();*/

		//Send Client Data
		//pProj->SendClientData();
		//theApp.GetEvtMain()->WriteCrackData();
		theApp.GetEvtMain()->SendResultData(GLASS_DATA::eInspectType::INSPECT_ALL_RESULT);

		theApp.GetEvtMain()->GetCrackInspector()->Report_Crack_Curve((int)ELineCamSel::LEFT_VISION, true);
		theApp.GetEvtMain()->GetCrackInspector()->Report_Crack_Curve((int)ELineCamSel::RIGHT_VISION, true);

		CImageViewCustom* pView = nullptr;

		for (int i = 0; i < (int)ELineCamSel::LINE_VISONCOUNT; i++)
		{
			pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), i));

			if (pView != nullptr)
			{
				theApp.GetEvtMain()->FillMaskRect(i);
				theApp.GetEvtMain()->DrawMaskInfo(i, pView);
			}
		}


		//theApp.GetEvtMain()->SocketClear();

		CLogManager::Write(0, _T("[Seq.] [Main] Step DataRefresh #########################################"));


		SetStep(eReady);


		//다음 Step Ng Result ..??

		//Step Ng
		//SendImageData()
		//-> 
		//typedef struct sSendImageData
		//{
		//	TCHAR lpszGlassID[256];
		//	TCHAR lpszDate[256];
		//	bool  m_bRecivedNgImage;
		//}

		//pProj->SaveToServer_NGImage_DB();  -> 여기서 Tac 다 잡아먹을거 같은데
		break;
	}
	default:
		break;
	}


	return true;
}
