#include "stdafx.h"
#include "LightCtrl.h"

CLightCtrl::CLightCtrl()
{
}

CLightCtrl::~CLightCtrl()
{
}

bool CLightCtrl::SendData(CPacket & Packet, int nDev)
{
	bool bReturn = false;
	ECommSendResult eSendRsult;
	CDeviceRS232C* pRS232C = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), nDev));

	try
	{
		if (!pRS232C)
			throw eRS232Error_Unconnected;
		if (!pRS232C->IsInitialized())
			throw eRS232CError_IsInitialized;

		m_csSendpacket.Lock();
		eSendRsult = pRS232C->Send(Packet);
		m_csSendpacket.Unlock();
		eSendRsult == ECommSendResult_OK ? bReturn = true : bReturn = false;
	}
	catch (const eRS232Error &e)
	{
		ErrorProcess(e);
	}
	return bReturn;
}

bool CLightCtrl::InitDeviceLight(int nDev)
{
	CString strMsg;
	CDeviceRS232C* pLightCtrl = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), nDev));
	m_nDev = nDev;

	if (pLightCtrl != NULL)
	{
		if (pLightCtrl->Initialize() == EDeviceInitializeResult_OK)
			strMsg.Format(_T("[Initialize] Light Ctrl Initialized Successed"));
		else
			strMsg.Format(_T("[Initialize] Light Ctrl Initialized Failed"));


		CLogManager::Write(eLogType_Device, strMsg);
	}
	return false;

}

bool CLightCtrl::TerminateDviceLight(int nDev)
{
	CString strMsg;
	CDeviceRS232C* pLightCtrl = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), nDev));

	if (pLightCtrl)
	{
		if (pLightCtrl->IsInitialized())
		{
			if (pLightCtrl->Terminate() == EDeviceTerminateResult_OK)
				strMsg.Format(_T("[Terminate] Light Ctrl Terminate Successed"));
			else
				strMsg.Format(_T("[Terminate] Light Ctrl Terminate Failed"));
		}
	}
	return false;
}

bool CLightCtrl::SetLightOn(int nCh)
{
	bool bReturn = false;
	try
	{
		if (nCh < 0 && nCh > 4)
			return false;

		if (nCh == 0)
			SetLightAllON(true);
		else
		{
			CStringA strValue;
			CPacket cPacket;
			strValue.Format("#CH%02dON0001&", nCh);
			cPacket.SetData((char*)(LPCSTR)strValue, strValue.GetLength());
			bReturn = SendData(cPacket, m_nDev);
			cPacket.Clear();

			CLogManager::Write(eLogType_Device, _T("[Light] Channel %d 'ON'"), nCh);
		}

	}
	catch (const eRS232Error &e)
	{
		ErrorProcess(e);
	}
	return bReturn;
}

bool CLightCtrl::SetLightOff(int nCh)
{
	bool bReturn = false;
	CStringA strValue;
	CPacket cPacket;

	try
	{
		if (nCh < 0 && nCh > 4)
			return false;
		if (nCh == 0)
			SetLightAllON(false);
		else
		{
			strValue.Format("#CH%02dON0000&", nCh);
			cPacket.SetData((char*)(LPCSTR)strValue, strValue.GetLength());
			bReturn = SendData(cPacket, m_nDev);
			cPacket.Clear();

			CLogManager::Write(eLogType_Device, _T("[Light] Channel %d 'OFF'"), nCh);
		}
	}
	catch (const eRS232Error &e)
	{
		ErrorProcess(e);
	}
	return bReturn;
}

bool CLightCtrl::SetLightAllON(bool bOn)
{
	bool bReturn = false;
	CStringA strValue;
	CPacket packet;

	do
	{
		bOn ? strValue.Format("#CH00ON0001&") : strValue.Format("#CH00ON0000&");
		packet.SetData((char*)(LPCSTR)strValue, strValue.GetLength());
		bReturn = SendData(packet, m_nDev);
		packet.Clear();

		if(bOn)
			CLogManager::Write(eLogType_Device, _T("[Light] Channel All 'ON'"));
		else
			CLogManager::Write(eLogType_Device, _T("[Light] Channel All 'OFF'"));

	} while (false);

	return bReturn;
}

bool CLightCtrl::SetLightBright(int nCh, int nVal)
{
	bool bReturn = false;
	CPacket cPacket;
	CStringA strValue;

	try
	{
		if (nVal < 0 || nVal > 255)
			return false;

		strValue.Format("#CH%02dSB%04d&", nCh + 1, nVal);
		cPacket.SetData((char*)(LPCSTR)strValue, strValue.GetLength());

		bReturn = SendData(cPacket, m_nDev);
		
		CLogManager::Write(0, _T("Send Light Data Result :%d"), bReturn);
		cPacket.Clear();
	}
	catch (const std::exception&)
	{

	}
	return bReturn;
}

bool CLightCtrl::SetLightLimit(int nLimit, int nCh)
{
	bool bReturn = false;
	CStringA strValue;
	CPacket cPacket;

	try
	{
		strValue.Format("CH%02dLM%04d&",nCh, nLimit);

		cPacket.SetData((char*)(LPCSTR)strValue, strValue.GetLength());

		bReturn=SendData(cPacket, m_nDev);
		cPacket.Clear();

		CLogManager::Write(eLogType_Device, _T("[Light] Limit '%s'"), (CString)strValue);
	}
	catch (const eRS232Error &e)
	{
		ErrorProcess(e);
	}

	return bReturn;
}

bool CLightCtrl::SetLightPage(int nPage, PageData pageData)
{
	bool bReturn = false;
	int nOnTime[4] = { 0, };
	int nBrightness[4] = { 0, };
	CStringA strValue;
	CStringA strData;
	CPacket cPacket;

	try
	{
		for (int i = 0; i < 4; i++)
		{
			nBrightness[i] = pageData.nLightValue[i];
			nOnTime[i] = pageData.nOntime[i];
		}

		// 밝기값 불러와서 페이지에 저장
		strValue.Format("#PG%02dPV", nPage);
		strData.Format("%04d,%04d,%04d,%04d,%04d,%04d,%04d,%04d,",
			nOnTime[0], nBrightness[0], nOnTime[1], nBrightness[1], nOnTime[2], nBrightness[2], nOnTime[3], nBrightness[3]);
		strValue += strData;
		cPacket.SetData((char*)(LPCSTR)strValue, strValue.GetLength());
		bReturn = SendData(cPacket, m_nDev);
		cPacket.Clear();

		CLogManager::Write(eLogType_Device, _T("[Light] Page Resister '%s'"), (CString)strValue);
	}
	catch (const eRS232Error &e)
	{
		ErrorProcess(e);
	}

	return bReturn;
}

bool CLightCtrl::GetLightPage(int nPage)
{
	bool bReturn = false;
	CStringA strValue;
	CPacket cPacket;
	
	try
	{
		if (nPage < 0 && nPage > 50)
			return false;

		strValue.Format("#CH00AP%04d&", nPage);
		cPacket.SetData((char*)(LPCSTR)strValue, strValue.GetLength());
		bReturn = SendData(cPacket, m_nDev);
		cPacket.Clear();

		CLogManager::Write(eLogType_Device, _T("[Light] Page Resister '%s'"), (CString)strValue);
	}
	catch (const eRS232Error &e)
	{
		ErrorProcess(e);
	}
	return bReturn;

}

bool CLightCtrl::SetStrobe(eStrobe eSignal)
{
	bool bReturn = false;
	CStringA strValue;
	CPacket cPacket;

	try
	{
		strValue.Format("CH00TS%04d&", (int)eSignal);
		cPacket.SetData((char*)(LPCSTR)strValue, strValue.GetLength());

		bReturn = SendData(cPacket, m_nDev);
		cPacket.Clear();
	}
	catch (const eRS232Error &e)
	{
		ErrorProcess(e);
		return false;
	}
	return bReturn;
}

void CLightCtrl::ErrorProcess(eRS232Error error)
{
	CString strError;
	switch (error)
	{
	case eRS232Error_Unconnected:
		strError.Format(_T("RS232Error_Unconnected"));
		break;
	case eRS232CError_IsInitialized:
		strError.Format(_T("RS232CError_IsInitialized"));
		break;
	default:
		strError.Format(_T("RS232CError"));
		break;

	}
	CLogManager::Write(0, strError);
}
