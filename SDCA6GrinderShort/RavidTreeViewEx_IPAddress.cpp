#include "stdafx.h"
#include "RavidTreeViewEx.h"
#include "ws2tcpip.h"

bool CRavidTreeViewEx::NodeItemIPAddressInsert(TvInsertItem& node, TvIpAddrItem& Item)
{
	bool ret = false;
	long lMstNum = node.lMstNum;
	long lSubNum = node.lSubNum;
	TvNodeItem* nodeItem = &node.nodeItem;

	m_pIpAddr[lSubNum] = (CRavidTreeViewItemIPAddress*)InsertItem(m_pIpAddr[lSubNum], m_pNode[lMstNum]);
	m_pIpAddr[lSubNum]->SetLabelText(nodeItem->lpLabel);
	m_pIpAddr[lSubNum]->SetInfoText(nodeItem->lpInfo);
	m_pIpAddr[lSubNum]->SetLabelTextColor(nodeItem->crlTxtColor);
	m_pIpAddr[lSubNum]->SetRootBackgroundColor(nodeItem->crlBgColor);
	m_pIpAddr[lSubNum]->CreateIPAddressItem(Item.dwAddrStyle);

	ret = true;
	return ret;
}

bool CRavidTreeViewEx::IPAddressSetAddress(word wIdx, DWORD dwAddress)
{
	bool ret = false;

	m_pIpAddr[wIdx]->SetAddress(dwAddress);

	ret = true;

	return ret;
}

bool CRavidTreeViewEx::IPAddressSetAddress(word wIdx, CString stAddress)
{
	bool ret = false;

	DWORD	dwAddr = 0;

	dwAddr = htonl(inet_pton(AF_INET, ((char*)(LPCTSTR)stAddress), &dwAddr));
	IPAddressSetAddress(wIdx, dwAddr);

	ret = true;
	return ret;
}

bool CRavidTreeViewEx::IPAddressSetAddress(word wIdx, BYTE bField1, BYTE bField2, BYTE bField3, BYTE bField4)
{
	bool ret = false;

	m_pIpAddr[wIdx]->SetAddress(bField1, bField2, bField3, bField4);

	ret = true;
	return ret;
}

bool CRavidTreeViewEx::IPAddressGetAddress(word wIdx, DWORD& dwAddress)
{
	bool ret = false;

	m_pIpAddr[wIdx]->GetAddress(dwAddress);

	ret = true;
	return ret;
}

bool CRavidTreeViewEx::IPAddressGetAddress(word wIdx, CString& stAddress)
{
	bool ret = false;
	DWORD	dwAddr = 0;
	BYTE	bAddr[4] = { 0, };

	IPAddressGetAddress(wIdx, dwAddr);

	bAddr[0] = HIBYTE(HIWORD(dwAddr));
	bAddr[1] = LOBYTE(HIWORD(dwAddr));
	bAddr[2] = HIBYTE(LOWORD(dwAddr));
	bAddr[3] = LOBYTE(LOWORD(dwAddr));

	stAddress.Format(_T("%03d. %03d. %03d. %03d"), bAddr[0], bAddr[1], bAddr[2], bAddr[3]);

	ret = true;
	return ret;
}

bool CRavidTreeViewEx::IPAddressGetAddress(word wIdx, BYTE& bField1, BYTE& bField2, BYTE& bField3, BYTE& bField4)
{
	bool ret = false;

	m_pIpAddr[wIdx]->GetAddress(bField1, bField2, bField3, bField4);

	ret = true;
	return ret;
}


