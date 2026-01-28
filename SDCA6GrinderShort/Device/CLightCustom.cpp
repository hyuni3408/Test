#include "stdafx.h"
#include "CLightCustom.h"

CLightCustom::CLightCustom()
{
}

CLightCustom::~CLightCustom()
{
}

void CLightCustom::OnReceivingPacket(Ravid::Framework::CPacket * pPacket, Ravid::Device::CDeviceBase * pDevice)
{
	
}

void CLightCustom::init()
{
	m_pRS232C = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), 0));
	if(!m_pRS232C)
		return;
	if(!m_pRS232C->IsInitialized())
		m_pRS232C->Initialize();


}

bool CLightCustom::SetLightSB(int nCh, int nValue)
{
	bool bReturn = false;

	do
	{
		CDeviceRS232C* pRS232C = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), 0));
		if(!pRS232C)
			break;
		if(!pRS232C->IsInitialized())
			pRS232C->Initialize();
		if(!pRS232C->IsInitialized())
			break;


		CStringA strValue;
		strValue.Format("#CH%02dSB%04d&", nCh + 1, nValue);

		CPacket packet;
		packet.SetData((char*)(LPCSTR)strValue, strValue.GetLength());

		if(ECommSendResult_OK != pRS232C->Send(&packet))
		{
			bReturn = false;
		}
		else
		{
			bReturn = true;
		}
		packet.Clear();


	}
	while(false);

	return bReturn;
}

bool CLightCustom::SetLightSO(int nCh, int nValue)
{

	bool bReturn = false;

	do
	{
		CDeviceRS232C* pRS232C = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), 0));
		if(!pRS232C)
			break;
		if(!pRS232C->IsInitialized())
			pRS232C->Initialize();
		if(!pRS232C->IsInitialized())
			break;


		CStringA strValue;
		strValue.Format("#CH%02dSO%04d&", nCh + 1, nValue);

		CPacket packet;
		packet.SetData((char*)(LPCSTR)strValue, strValue.GetLength());

		if(ECommSendResult_OK != pRS232C->Send(&packet))
		{
			bReturn = false;
		}
		else
		{
			bReturn = true;
		}
		packet.Clear();


	}
	while(false);

	return bReturn;
}

bool CLightCustom::SetLightPage(int nPageNumber)
{
	bool bResult = false;
	do
	{
		CDeviceRS232C* pRS232C = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), 0));
		if(!pRS232C)
			break;
		if(!pRS232C->IsInitialized())
			pRS232C->Initialize();
		if(!pRS232C->IsInitialized())
			break;
		CStringA strValue;
		strValue.Format("#CH%02dAP0001&", nPageNumber + 1);

		CPacket packet;

		packet.SetData((char*)(LPCSTR)strValue, strValue.GetLength());

		if(ECommSendResult_OK != pRS232C->Send(&packet))
		{
			bResult = false;
		}
		else
		{
			bResult = true;
		}


// 		CModelInfo* pModelInfo = CModelManager::FindModelInfo(GetCurrentModelNumber());
// 
// 		if(!pModelInfo)
// 			break;
// 		if(!pModelInfo->IsOpen())
// 			break;
// 
// 		SType0ModelParam sModelParam;
// 
// 		pModelInfo->GetData(&sModelParam, sizeof(sModelParam));
// 
// 		if((eVisionInspectType)nPageNumber == eVisionInspectType::eAlignInspect)
// 		{
// 			SetCameraExposure(sModelParam.nAlignCameraExposure);
// 			SetExposureType(eVisionInspectType::eAlignInspect);
// 		}
// 		else
// 		{
// 			SetCameraExposure(sModelParam.nAssembleCameraExposure);
// 			SetExposureType(eVisionInspectType::eAssembleInspect);
	//	}



		packet.Clear();
	}
	while(false);

	return bResult;
}

bool CLightCustom::SetLightAllON(bool bResult)
{
	bool bReturn = false;

	do
	{
		CDeviceRS232C* pRS232C = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), 0));
		if(!pRS232C)
			break;
		if(!pRS232C->IsInitialized())
			pRS232C->Initialize();
		if(!pRS232C->IsInitialized())
			break;


		CStringA strValue;
		bResult ? strValue.Format("#CH00ON0001&") :strValue.Format("#CH00ON0000&");
		

		CPacket packet;
		packet.SetData((char*)(LPCSTR)strValue, strValue.GetLength());

		if(ECommSendResult_OK != pRS232C->Send(&packet))
		{
			bReturn = false;
		}
		else
		{
			bReturn = true;
		}
		packet.Clear();


	}
	while(false);

	return bReturn;
}

bool CLightCustom::SetStrobe(eStrobe eSignal)
{
	bool bReturn = false;
	try
	{
		CStringA strValue;
		CPacket cPacket;

		strValue.Format("CH00TS%04d&", (int)eSignal);
		cPacket.SetData((char*)(LPCSTR)strValue, strValue.GetLength());

		bReturn = SendData(cPacket);
		cPacket.Clear();
	}
	catch (const eRS232Error &e)
	{
		ErrorProcess(e);
		return false;
	}
	return bReturn;
}