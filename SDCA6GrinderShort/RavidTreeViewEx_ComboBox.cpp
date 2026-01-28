#include "stdafx.h"
#include "RavidTreeViewEx.h"

bool CRavidTreeViewEx::NodeItemComboInsert(TvInsertItem& node, TvComboItem& Item)
{
	bool ret = false;

	long lMstNum = node.lMstNum;
	long lSubNum = node.lSubNum;
	TvNodeItem* nodeItem = &node.nodeItem;

	m_pCombo[lSubNum] = (CRavidTreeViewItemComboBox*)InsertItem(m_pCombo[lSubNum], m_pNode[lMstNum]);
	m_pCombo[lSubNum]->SetLabelText(nodeItem->lpLabel);
	m_pCombo[lSubNum]->SetInfoText(nodeItem->lpInfo);
	m_pCombo[lSubNum]->SetTextColor(nodeItem->crlTxtColor);
	m_pCombo[lSubNum]->SetRootBackgroundColor(nodeItem->crlBgColor);
	m_pCombo[lSubNum]->CreateComboItem(Item.dwAddStyle);

	ret = true;

	return ret;
}

bool CRavidTreeViewEx::ComboBoxLabelInsert(word wIdx, CString* stArray, word wCnt)
{
	bool ret = false;

	for (int i = 0; i < wCnt; i++)
	{
		m_pCombo[wIdx]->AddString(stArray[i]);
	}

	if (m_pCombo[wIdx]->SetCurSel(0) == CB_ERR)
		CLogManager::Write(0, _T("Combobox Sel fail"));

	ret = true;

	return ret;
}

bool CRavidTreeViewEx::ComboBoxSetCurSelIndex(word wIdx, word wIndex)
{
	bool ret = false;

	if (CB_ERR == m_pCombo[wIdx]->SetCurSel(wIndex))
	{
		CLogManager::Write(0, _T("Combobox Sel fail"));
	}

	ret = true;

	return ret;
}

bool CRavidTreeViewEx::ComboBoxGetCurSelIndex(word wIdx, word& wIndex)
{
	bool ret = false;

	wIndex = m_pCombo[wIdx]->GetCurSel();

	return ret;
}

bool CRavidTreeViewEx::ComboBoxGetCurLabel(word wIdx, LPTSTR& lpStr)
{
	bool ret = false;
	word wCurIdx = 0;
	LPTSTR	tmpStr = _T("");

	ComboBoxGetCurSelIndex(wIdx, wCurIdx);

	m_pCombo[wIdx]->GetLBText(wCurIdx, tmpStr);

	lpStr = tmpStr;

	return ret;
}

bool CRavidTreeViewEx::ComboBoxGetSellLabel(word wIdx, word& wSel, LPTSTR& lpStr)
{
	bool ret = false;

	m_pCombo[wIdx]->GetLBText(wSel, lpStr);

	return ret;
}
