#pragma once
#include "stdafx.h"
#include <string>
#include "CustomException.h"
using namespace std;

class CTcpPacket
{
public:
	CTcpPacket::CTcpPacket() ;
	virtual CTcpPacket::~CTcpPacket() ;

	//////////////////////////////////////////////////////////////////////////
	// Send Packet Data
public:
	bool RecvInterfacePacket(Ravid::Framework::CPacket * pPacket, SInterfacePacket& sData);
	bool CheckClientSocket(CDeviceTcpClient* pClient);
	bool CheckSTX(std::vector<char>& vctData);

	bool SendInterfacePacket(CDeviceTcpClient* pClient, SInterfacePacket & sData);

	bool RecvImageDataPacket(Ravid::Framework::CPacket * pPacket, EImgPacketIndex eIndex, InpectImageData& sData);
	bool SendImageDataPacket(CDeviceTcpClient* pClient, InpectImageData& sData);


private:
	std::vector<char> m_vctInterfacePacketRecv;
	std::vector<char> m_vctInspectPacketRecv;
	std::vector<char> m_vctImagePacketRecv;
};