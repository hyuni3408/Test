#include "stdafx.h"
#include "TcpPacket.h"
#include "CustomException.h"


CTcpPacket::CTcpPacket()
{
}

CTcpPacket::~CTcpPacket()
{
}

bool CTcpPacket::CheckClientSocket(CDeviceTcpClient* pClient)
{
	bool bRet = false;

	do
	{
		if (!pClient->IsInitialized())
		{
			if (!pClient->Initialize() == EDeviceInitializeResult_OK)
			{
				bRet = false;
				break;
			}
		}
		bRet = true;
	} while (false);

	return bRet;
}

bool CTcpPacket::RecvInterfacePacket(Ravid::Framework::CPacket * pPacket, SInterfacePacket& sData)
{
	bool bReturn = false;

	do
	{
		size_t szLength = 0;
		char* pPacketData = pPacket->GetData(szLength);

		m_vctInterfacePacketRecv.insert(m_vctInterfacePacketRecv.end(), pPacketData, pPacketData + szLength);

		CheckSTX(m_vctInterfacePacketRecv);

		szLength = m_vctInterfacePacketRecv.size();
		int nCheckSize = sizeof(SInterfacePacket);

		if(szLength >= nCheckSize)
		{
			if(m_vctInterfacePacketRecv.at(nCheckSize - 1) == ECH)
				memcpy(&sData, &m_vctInterfacePacketRecv.at(0), sizeof(SInterfacePacket));

			m_vctInterfacePacketRecv.erase(m_vctInterfacePacketRecv.begin(), m_vctInterfacePacketRecv.begin() + sizeof(SInterfacePacket));
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CTcpPacket::CheckSTX(std::vector<char>& vctData)
{
	bool bReturn = false;

	do
	{
		size_t szLength = vctData.size();

		if(!szLength)
			break;

		if(vctData.at(0) == SCH)
		{

		}
		else
		{
			auto iter = std::find(vctData.begin(), vctData.end(), SCH);
			if(iter != vctData.end())
			{
				vctData.erase(vctData.begin(), iter);
			}
			else
			{
				vctData.clear();
				break;
			}
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CTcpPacket::SendInterfacePacket(CDeviceTcpClient* pClient, SInterfacePacket & sData)
{
	bool bReturn = false;
	CPacket Packet;

	do
	{
		try
		{
			if (pClient != nullptr && CheckClientSocket(pClient) == false)
			{
				throw eError::TCP_Not_Connected;
				break;
			}

			pClient->Lock();
			Packet.Clear();
			Packet.SetData((char*)&sData, sizeof(SInterfacePacket));

			if (pClient->Send(&Packet) != ECommSendResult_OK)
				throw eError::TCP_Send_Fail;


			bReturn = true;
		}
		catch(const eError &e)
		{
			CCustomException::ReportError(e);
			bReturn = false;
		}
		//bReturn = true;
	}
	while(false);
	pClient->Unlock();

	return bReturn;
}

//////////////////////////////////////////////////////////////////////////Crack Data


//////////////////////////////////////////////////////////////////////////Image Data
bool CTcpPacket::RecvImageDataPacket(Ravid::Framework::CPacket * pPacket, EImgPacketIndex eIndex, InpectImageData& sData)
{
	bool bRet = false;
	InpectImageData	*pData = nullptr;
	size_t	dzHeaderSize = 0;
	size_t szLength = 0;
	char* pPacketData = nullptr;
	do
	{
		pPacketData = pPacket->GetData(szLength);
		dzHeaderSize = sizeof(sData.sHeader);

		switch (eIndex)
		{
		case EImgHeader:
		{
			if (dzHeaderSize == szLength)
			{
				sData.sHeader.dwIndex = ((InpectImageData*)pPacketData)->sHeader.dwIndex;
				sData.sHeader.dwWidth = ((InpectImageData*)pPacketData)->sHeader.dwWidth;
				sData.sHeader.dwHeight = ((InpectImageData*)pPacketData)->sHeader.dwHeight;
				sData.sHeader.dwImageSize = ((InpectImageData*)pPacketData)->sHeader.dwImageSize;
				bRet = true;
			}
			else
			{
				sData.clear();
				bRet = false;
			}
			break;
		}
		case EImgData:
		{
			sData.ClearBuffer();
			if (szLength == sData.sHeader.dwImageSize)
			{
				sData.bImgBuffer = new BYTE[sData.sHeader.dwImageSize];
				memcpy_s(sData.bImgBuffer, sData.sHeader.dwImageSize, ((InpectImageData*)pPacketData)->bImgBuffer, sData.sHeader.dwImageSize);
				bRet = true;
			}
			else
			{
				sData.ClearBuffer();
				bRet = false;
			}
			break;
		}
		default:
			bRet = false;
			break;
		}
	} while (false);

	return bRet;
}

bool CTcpPacket::SendImageDataPacket(CDeviceTcpClient* pClient, InpectImageData& sData)
{
	bool bRet = false;
	size_t	dzHeaderSize = 0;
	CPacket Packet;
	BYTE*	bBuff = nullptr;

	do
	{
		try
		{
			if (pClient != nullptr && CheckClientSocket(pClient) == false)
			{
				throw eError::TCP_Not_Connected;
				break;
			}
			pClient->Lock();

			dzHeaderSize = sData.sHeader.dwImageSize + sizeof(sData.sHeader) + (sizeof(char) * 2);

			bBuff = new BYTE[dzHeaderSize];
			ZeroMemory(bBuff, dzHeaderSize);

			bBuff[0] = '#';
			memcpy(&bBuff[sizeof(char)], &sData.sHeader, sizeof(sData.sHeader));
			memcpy(&bBuff[sizeof(char) + sizeof(sData.sHeader)], sData.bImgBuffer, sData.sHeader.dwImageSize);
			bBuff[dzHeaderSize - 1] = '&';

			//Header 전송
			Packet.Clear();
			Packet.SetData((char*)bBuff, (dzHeaderSize));

			if (pClient->Send(&Packet) != ECommSendResult_OK)
				throw eError::TCP_Send_Fail;

			delete  bBuff;
			bBuff = nullptr;

			////Image 데이터 전송
			//Packet.Clear();
			//Packet.SetData((char*)sData.bImgBuffer, (sData.sHeader.dwImageSize));

			//if (pClient->Send(&Packet) != ECommSendResult_OK)
			//	throw eError::TCP_Send_Fail;

			bRet = true;
		}
		catch (const eError &e)
		{
			CCustomException::ReportError(e);
			bRet = false;
		}
	} while (false);
	pClient->Unlock();

	return bRet;
}