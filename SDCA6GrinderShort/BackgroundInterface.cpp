#include "stdafx.h"
#include "BackgroundInterface.h"


CBackgroundInterface::CBackgroundInterface()
{
}

CBackgroundInterface::~CBackgroundInterface()
{
}


void CBackgroundInterface::OnStart()
{
}

void CBackgroundInterface::OnPause()
{
}

void CBackgroundInterface::OnStop()
{
}

bool CBackgroundInterface::Work()
{
	const int nObjID = GetObjectID();
	CEventHandlerMain* pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));

	if(!pHandlerMain)
		throw eError::EventHandle_Main;

	switch(GetStep())
	{
	case eStep_Ready:
		{
			SetStep(eStep_Dowork);
		}
		break;
	case eStep_Dowork:
		{
// 		if(pHandlerMain->ReadInterface(EChannel_Short, EInterface_Start))
// 		{
// 			CSequenceManager::Run();
// 		}
		
// 		if (pHandlerMain->ReadInterface(EChannel_Short, EInterface_Start) && !m_bFlag[EInterface_Start])
// 		{
// 			m_bFlag[EInterface_Start] = true;
// 			CSequenceManager::Run();
// 		}
// 		if (!pHandlerMain->ReadInterface(EChannel_Short, EInterface_Start) && m_bFlag[EInterface_Start])
// 		{
// 			m_bFlag[EInterface_Start] = false;
// 			CSequenceManager::Stop();
// 		}

		}
		break;

	}
	return true;
}
