#include "stdafx.h"
#include "RavidTreeViewEx.h"

bool CRavidTreeViewEx::NodeItemEditInsert(TvInsertItem& node, TvEditItem& Item)
{
	bool ret = false;
	long lMstNum = node.lMstNum;
	long lSubNum = node.lSubNum;
	TvNodeItem* nodeItem = &node.nodeItem;

	m_pEdit[lSubNum] = (CRavidTreeViewItemEdit*)InsertItem(m_pEdit[lSubNum], m_pNode[lMstNum]);
	m_pEdit[lSubNum]->SetLabelText(nodeItem->lpLabel);
	m_pEdit[lSubNum]->SetInfoText(nodeItem->lpInfo);
	m_pEdit[lSubNum]->SetLabelTextColor(nodeItem->crlTxtColor);
	m_pEdit[lSubNum]->SetRootBackgroundColor(nodeItem->crlBgColor);
	m_pEdit[lSubNum]->CreateEditItem(Item.dwEditOpt, Item.dwAddStyle);

	ret = true;

	return ret;
}


bool CRavidTreeViewEx::EditBoxSetLong(word wIdx, long Val)
{
	bool ret = false;

	m_pEdit[wIdx]->SetEditInt(Val);
	Invalidate();

	ret = true;

	return ret;
}

bool CRavidTreeViewEx::EditBoxGetLong(word wIdx, long& Val)
{
	bool ret = false;
	long lTmp = 0;
	int nTmp = 0;

	m_pEdit[wIdx]->GetEditInt(nTmp);
	Val = nTmp;
	ret = true;

	return ret;
}

bool CRavidTreeViewEx::EditBoxSetDword(word wIdx, DWORD Val)
{
	bool ret = false;

	m_pEdit[wIdx]->SetEditDword(Val);
	Invalidate();

	ret = true;
	return ret;
}

bool CRavidTreeViewEx::EditBoxGetDword(word wIdx, DWORD& Val)
{
	bool ret = false;
	DWORD lTmp = 0;

	m_pEdit[wIdx]->GetEditDword(lTmp);
	Val = lTmp;
	ret = true;

	return ret;
}

bool CRavidTreeViewEx::EditBoxSetFloat(word wIdx, word wDecimal, float Val)
{
	bool ret = false;
	CString	stTmp = _T(""), stFmz = _T("");

	stFmz.Format(_T("%%.%df"), wDecimal);
	stTmp.Format(stFmz, Val);

	m_pEdit[wIdx]->SetWindowTextW(stTmp);
	Invalidate();

	ret = true;
	return ret;
}

bool CRavidTreeViewEx::EditBoxGetFloat(word wIdx, float& Val)
{
	bool ret = false;
	CString	stTmp = _T("");
	Val = 0.f;

	EditBoxGetText(wIdx, stTmp);

	Val = (float)_ttof(stTmp);

	ret = true;
	return ret;
}

bool CRavidTreeViewEx::EditBoxSetInt(word wIdx, int Val)
{
	bool ret = false;

	m_pEdit[wIdx]->SetEditInt(Val);
	Invalidate();

	ret = true;
	return ret;
}

bool CRavidTreeViewEx::EditBoxGetInt(word wIdx, int& Val)
{
	bool ret = false;
	int lTmp = 0;

	m_pEdit[wIdx]->GetEditInt(lTmp);
	Val = lTmp;
	ret = true;

	return ret;
}

bool CRavidTreeViewEx::EditBoxSetDouble(word wIdx, word wDecimal, double Val)
{
	bool ret = false;
	CString	stTmp = _T(""), stFmz = _T("");

	stFmz.Format(_T("%%.%df"), wDecimal);
	stTmp.Format(stFmz, Val);

	m_pEdit[wIdx]->SetWindowTextW(stTmp);
	Invalidate();

	ret = true;
	return ret;
}

bool CRavidTreeViewEx::EditBoxGetDouble(word wIdx, double& Val)
{
	bool ret = false;
	CString	stTmp = _T("");
	Val = 0.f;

	EditBoxGetText(wIdx, stTmp);

	Val = _ttof(stTmp);

	ret = true;
	return ret;
}

bool CRavidTreeViewEx::EditBoxSetText(word wIdx, LPCTSTR Val)
{
	bool ret = false;

	m_pEdit[wIdx]->SetWindowTextW(Val);


	return ret;
}

bool CRavidTreeViewEx::EditBoxGetText(word wIdx, CString& Val)
{
	bool ret = false;

	m_pEdit[wIdx]->GetWindowTextW(Val);

	return ret;
}

bool CRavidTreeViewEx::EditBoxSetOption(word wIdx, bool bMultyLine, bool bPassWD, bool bNumberical)
{
	bool ret = false;
	DWORD dwOption = 0;

	if (true == bMultyLine)
		SET_MASK(dwOption, RT_EDIT_MULTILINE);
	if (true == bPassWD)
		SET_MASK(dwOption, RT_EDIT_PASSWORD);
	if (true == bNumberical)
		SET_MASK(dwOption, RT_EDIT_NUMERICAL);

	m_pEdit[wIdx]->SetOption(dwOption, TRUE);

	return ret;
}

bool CRavidTreeViewEx::EditBoxGetOption(word wIdx, bool& bMultyLine, bool& bPassWD, bool& bNumberical)
{
	bool ret = false;
	DWORD dwOption = 0;

	m_pEdit[wIdx]->GetOption(dwOption);

	if (true == ISMASKON(dwOption, RT_EDIT_MULTILINE))
		bMultyLine = true;
	else bMultyLine = false;

	if (true == ISMASKON(dwOption, RT_EDIT_PASSWORD))
		bPassWD = true;
	else
		bPassWD = false;

	if (true == ISMASKON(dwOption, RT_EDIT_NUMERICAL))
		bNumberical = true;
	else bNumberical = false;

	return ret;
}


