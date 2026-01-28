#include "stdafx.h"
#include "RavidTreeViewEx.h"


bool CRavidTreeViewEx::NodeItemCheckInsert(TvInsertItem& node, TvChcekItem& Item)
{
	bool ret = false;

	long lMstNum = node.lMstNum;
	long lSubNum = node.lSubNum;
	TvNodeItem* nodeItem = &node.nodeItem;

	m_pCheck[lSubNum] = (CRavidTreeViewItemCheckBox*)InsertItem(m_pCheck[lSubNum], m_pNode[lMstNum]);
	m_pCheck[lSubNum]->SetLabelText(nodeItem->lpLabel);
	m_pCheck[lSubNum]->SetInfoText(nodeItem->lpInfo);
	m_pCheck[lSubNum]->SetTextColor(nodeItem->crlTxtColor);
	m_pCheck[lSubNum]->SetRootBackgroundColor(nodeItem->crlBgColor);
	m_pCheck[lSubNum]->CreateCheckBoxItem(Item.bChecked, Item.dwOption);

	ret = true;

	return ret;
}

bool CRavidTreeViewEx::CheckBoxSetCheck(word wIdx, bool bCheck)
{
	bool ret = false;

	m_pCheck[wIdx]->SetCheck(bCheck);

	return ret;
}

bool CRavidTreeViewEx::CheckBoxGetCheck(word wIdx, bool& bCheck)
{
	bool ret = false;

	bCheck = m_pCheck[wIdx]->GetCheck();

	return ret;
}

bool CRavidTreeViewEx::CheckBoxSetOption(word wIdx, bool bShowText, bool bShowChcek)
{
	bool ret = false;

	DWORD	dwOption = 0;

	if (bShowText == true)
		SET_MASK(dwOption, RT_CHECKBOX_SHOWTEXT);
	if(bShowChcek == true)
		SET_MASK(dwOption, RT_CHECKBOX_SHOWCHECK);

	m_pCheck[wIdx]->SetOption(dwOption, TRUE);

	ret = true;

	return ret;
}

bool CRavidTreeViewEx::CheckBoxGetOption(word wIdx, bool& bShowText, bool& bShowChcek)
{
	bool ret = false;
	DWORD	dwOption = 0;

	m_pCheck[wIdx]->GetOption(dwOption);

	if (ISMASKON(dwOption, RT_CHECKBOX_SHOWTEXT))
		bShowText = true;
	else
		bShowText = false;
	if (ISMASKON(dwOption, RT_CHECKBOX_SHOWCHECK))
		bShowChcek= true;
	else
		bShowChcek= false;

	ret = true;

	return ret;
}



