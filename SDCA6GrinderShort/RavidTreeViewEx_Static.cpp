#include "stdafx.h"
#include "RavidTreeViewEx.h"

bool CRavidTreeViewEx::NodeItemStaticInsert(TvInsertItem& node, TvIpStaticItem& Item)
{
	bool ret = false;
	long lMstNum = node.lMstNum;
	long lSubNum = node.lSubNum;
	TvNodeItem* nodeItem = &node.nodeItem;

	m_pStatic[lSubNum] = (CRavidTreeViewItemStatic*)InsertItem(m_pStatic[lSubNum], m_pNode[lMstNum]);
	m_pStatic[lSubNum]->SetLabelText(nodeItem->lpLabel);
	m_pStatic[lSubNum]->SetInfoText(nodeItem->lpInfo);
	m_pStatic[lSubNum]->SetLabelTextColor(nodeItem->crlTxtColor);
	m_pStatic[lSubNum]->SetRootBackgroundColor(nodeItem->crlBgColor);
	m_pStatic[lSubNum]->CreateStaticItem(Item.dwOption);

	ret = true;

	return ret;
}

bool CRavidTreeViewEx::StaticSetStatic(word wIdx, CString stText)
{
	bool ret = false;

	m_pStatic[wIdx]->SetStaticText(stText);

	ret = true;

	return ret;
}

bool CRavidTreeViewEx::StaticGetStatic(word wIdx, CString& stText)
{
	bool ret = false;

	stText = m_pStatic[wIdx]->GetStaticText();

	ret = true;

	return ret;
}

