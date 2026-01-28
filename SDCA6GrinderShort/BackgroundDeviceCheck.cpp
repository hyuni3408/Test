#include "stdafx.h"
#include "BackgroundDeviceCheck.h"

#define RECONNECT_INTERVAL	(20)

CBackgroundDeviceCheck::CBackgroundDeviceCheck()
{
	for (int i = 0; i < (int)ESocketHead::eSocketCount; i++)
	{
		m_nReconnect[i] = 0;
	}
}

CBackgroundDeviceCheck::~CBackgroundDeviceCheck()
{
}


void CBackgroundDeviceCheck::OnStart()
{
}

void CBackgroundDeviceCheck::OnPause()
{
}

void CBackgroundDeviceCheck::OnStop()
{
}

bool CBackgroundDeviceCheck::Work()
{
	bool bUsed = false;
	const int nObjID = GetObjectID();
	CEventHandlerMain* pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));

	if(!pHandlerMain)
		throw eError::EventHandle_Main;

	Sleep(50);

	switch(GetStep())
	{
		case eStep_Ready:
		{
			SetStep(eStep_Dowork);
		}
		break;
		case eStep_Dowork:
		{
			bool bSocket = true;
 			for(int i = 0; i < ESocket_Count; ++i)
 			{
 
				CDeviceTcpClient* pClient = pHandlerMain->GetSocket(i);
				bSocket = true;
 				if(pClient)
 				{
					//if (i == ESock_Port_8002 || i == ESock_Port_8001)
					{
						if (!pClient->IsInitialized())
						{
							if (m_nReconnect[i] == RECONNECT_INTERVAL)
							{
								pClient->Initialize();
								if (!pClient->IsInitialized())
									bSocket = false;

								if (bSocket == false)
								{
									int nPort = 0;
									pClient->GetConnectingServerPort(&nPort);
									DBGPRINT(_T("Socket Reconnect Fail Port : %d \r\n\r\n"), nPort);
								}
								m_nReconnect[i] = 0;
							}
							else
							{
								++m_nReconnect[i];
							}
						}
						else
						{
							m_nReconnect[i] = 0;
						}
					}
 				}
 			}
			Sleep(100);
		}
		break;
	
 	}
	return true;
}
