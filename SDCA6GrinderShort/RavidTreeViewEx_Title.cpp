#include "stdafx.h"
#include "RavidTreeViewEx.h"

bool CRavidTreeViewEx::NodeItemTitleInsert(TvInsertItem& node, TvNodeItem& Item)
{
	bool ret = false;

	long lMstNum = node.lMstNum;
	long lSubNum = node.lSubNum;

	if (lSubNum == -1)
	{
		m_pNode[lMstNum] = InsertItem(m_pNode[lMstNum]);
		m_pNode[lMstNum]->SetLabelText(Item.lpLabel);
		m_pNode[lMstNum]->SetInfoText(Item.lpInfo);
		m_pNode[lMstNum]->SetRootBackgroundColor(Item.crlBgColor);
		m_pNode[lMstNum]->Expand(TRUE);
		ret = true;
	}
	else
	{
		m_pNode[lSubNum] = InsertItem(m_pNode[lSubNum], m_pNode[lMstNum]);
		m_pNode[lSubNum]->SetLabelText(Item.lpLabel);
		m_pNode[lSubNum]->SetInfoText(Item.lpInfo);
		m_pNode[lSubNum]->SetRootBackgroundColor(Item.crlBgColor);
		m_pNode[lSubNum]->Expand(TRUE);
		ret = true;
	}
	return ret;
}

