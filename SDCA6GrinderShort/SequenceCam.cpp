#include "stdafx.h"
#include "SequenceCam.h"

CSequenceCam::CSequenceCam()
{
}

CSequenceCam::~CSequenceCam()
{
}


void CSequenceCam::OnStart()
{
	do
	{
		//임시
		int nObjID = GetObjectID();
		//CEventHandlerCamera* pHandlerCamera = dynamic_cast<CEventHandlerCamera*>(CEventHandlerManager::GetEventHandler(eEventHandler_Camera1 + nObjID));
		//if(!pHandlerCamera)
		//	break;
		//if(m_riInspect.GetBuffer())
		//	m_riInspect.Clear();
		//
		//m_riInspect.CreateImageBuffer(pHandlerCamera->GetCameraBuffer()->GetSizeX(), 10000, 255);
	}
	while(false);
}

void CSequenceCam::OnPause()
{
}

void CSequenceCam::OnStop()
{
}

bool CSequenceCam::Work()
{
	int nObjID = GetObjectID();
	CString stName = _T("");
	CEventHandlerMain* pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	CFormViewMain* pFormMain = dynamic_cast<CFormViewMain*>(CUIManager::FindView(typeid(CFormViewMain)));
	CImageViewCustom* pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nObjID));

	if(!pHandlerMain)
		throw eError::EventHandle_Main;
	if(!pFormMain)
		throw eError::ForView_Main;
	if (!pImgView)
		throw eError::ImgView_Main;
	//////////////////////////////////////////////////////////////////////////

	switch(GetStep())
	{
	case eStep_Ready:
	{
		SetStep(eStep_Wait);
	}
	break;
	case eStep_Wait:
	{
		if(pHandlerMain->GetInspectFlag(nObjID))
		{
			pHandlerMain->GetObjectName(nObjID, stName);
			CLogManager::Write(0, _T("[SeqInsp] --- %s Grab Start ---"), stName);
			pHandlerMain->SetInspectFlag(nObjID, false);

			m_pcTimeOut.Start();
			SetStep(eStep_CheckGrab);
		}
	}
	break;
	case eStep_CheckGrab:
	{
		// Wait Delay 5Sec
		if (m_pcTimeOut.GetElapsedTime() > 5000)
			SetStep(eStep_TimeOut);

		//CLogManager::Write(0,_T("[SeqInsp] Ready to Inspect, Size %d"), nSize);
		if (pHandlerMain->GetCrackInspector()->GetInspectSize(nObjID))
		{
			pHandlerMain->GetObjectName(nObjID, stName);
			//CLogManager::Write(0, _T("[SeqInsp] SeqCam %s : Grabbing...."), stName);
			DBGPRINT(_T("[SeqInsp] SeqCam %s : Grabbing....\r\n"), stName);
			SetStep(eStep_InspectRun);
			break;
		}
		break;
	}
	case eStep_InspectRun:
	{
		CString strData;

		int nShotNum = 0;
		sImageInspectInfo* sInspectData;
		sInspectData = pHandlerMain->GetCrackInspector()->GetInspect(nObjID);
		nShotNum = sInspectData->nShot;

		pHandlerMain->GetObjectName(nObjID, stName);

		if (nShotNum == 0)
			pHandlerMain->GetCrackInspector()->m_vecDefext[nObjID].clear();

		pHandlerMain->GetObjectName(sInspectData->nChannel, stName);
		pHandlerMain->GetCrackInspector()->InspectCrack_Main_Ori(
			sInspectData->pImage, nObjID, nShotNum, 
			pHandlerMain->GetCrackInspector()->GetCrackData(nObjID));

		strData.Format(_T("LineCam - %s   Grap No - %d   Y Sizde = %d"), 
			stName, nShotNum, sInspectData->pImage->GetSizeY());
		DBGPRINT(_T("%s\r\n"), strData);

		//InspecetData 구조체 Free 
		FreeInspectData(sInspectData);
		int nImageCount =
			(int)pImgView->GetImageInfo()->GetSizeY() / 
			theApp.GetEvtMain()->LineCam[(ELineCamSel)nObjID]->GetPage_Ln();

		if ((nImageCount - 1) != nShotNum)
		{
			m_pcTimeOut.Start();
			SetStep(eStep_CheckGrab);
		}
		else
			SetStep(eStep_InspectEnd_Act);

		break;
	}
	case eStep_InspectEnd_Act:
	{
		theApp.GetEvtMain()->LineCam[(ELineCamSel)nObjID]->Stop();
		CLogManager::Write(0, _T("[SeqInsp] %s Inspect, End & Grab Stop"), stName);

		SetStep(eStep_InspectEnd);
		break;
	}
	case eStep_InspectEnd:
	{
		theApp.GetEvtMain()->SetInspectCrackEnd((int)nObjID, true);
		pHandlerMain->GetObjectName(nObjID, stName);
		CLogManager::Write(0, _T("[SeqInsp] %s Finish Grab and Inspect, Go to Wait"), stName);
		SetStep(eStep_Report);
		break;
	}
	case eStep_Report:
	{
		SaveData_DefectInfo(nObjID, pHandlerMain->GetCrackInspector()->m_vecDefext[nObjID],
			pImgView->GetImageInfo());
		SetStep(eStep_Wait);
		//////////////////////////////////////////////////////////////////////////
		break;
	}
	case eStep_TimeOut:
	{
		pHandlerMain->GetObjectName(nObjID, stName);
		CLogManager::Write(0, _T("=== Cam %s Time Out ==="), stName);
		Sleep(1000);

		SetStep(eStep_Wait);
		break;
	}


	}
	return true;
}

void CSequenceCam::FreeInspectData(sImageInspectInfo* sInspectData)
{	
	do
	{
		if (sInspectData)
		{
			if (sInspectData->pImage)
			{
				delete sInspectData->pImage;
				sInspectData->pImage = nullptr;
			}

			delete sInspectData;
			sInspectData = nullptr;
		}
	} while (false);

}