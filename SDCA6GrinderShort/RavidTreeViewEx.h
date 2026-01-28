#pragma once

#include "RavidTreeViewEx_Def.h"

static DWORD	dwstyle = WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
static DWORD	dwOption = RT_OPTIONS_SHADEEXPANDCOLUMN | RT_OPTIONS_SHADEROOTITEMS | RT_OPTIONS_SHOWINFOWINDOW;
// 
//  

class CRavidTreeViewEx :
	public CRavidTreeView
{
public:
	CRavidTreeViewEx();
	~CRavidTreeViewEx();

protected:
	deque<CRavidTreeViewItem*>			m_pNode;
	deque<CRavidTreeViewItemCheckBox*>	m_pCheck;
	deque<CRavidTreeViewItemComboBox*>	m_pCombo;
	deque<CRavidTreeViewItemEdit*>		m_pEdit;
	deque<CRavidTreeViewItemIPAddress*>	m_pIpAddr;
	deque<CRavidTreeViewItemStatic*>	m_pStatic;

	vecTvItemCnt	m_vecItem;

public:
	bool	NodeItemInit(int nType, int nNum);
	bool	NodeItemFree(int nType, int nNum);
	bool	NodeItemGet(int nType, int nNum, CRavidTreeViewItem*	pItem);

	bool	NodeItemFillCnt(TreeViewItemCnt Item);
	bool	NodeItemFillCnt(vecTvItemCnt Item);
	bool	NodeItemGetCnt(vecTvItemCnt& Item);

	bool	NodeItemInsert(TvInsertItem& Item);
	bool	NodeItemTitleInsert(TvInsertItem& node, TvNodeItem& Item);
	bool	NodeItemCheckInsert(TvInsertItem& node, TvChcekItem& Item);
	bool	NodeItemComboInsert(TvInsertItem& node, TvComboItem& Item);
	bool	NodeItemEditInsert(TvInsertItem& node,  TvEditItem& Item);
	bool	NodeItemIPAddressInsert(TvInsertItem& node,  TvIpAddrItem& Item);
	bool	NodeItemStaticInsert(TvInsertItem& node,  TvIpStaticItem& Item);

	//ChcekBox Access Function
	bool	CheckBoxSetCheck(word wIdx, bool bCheck);
	bool	CheckBoxGetCheck(word wIdx, bool& bCheck);
	
	bool	CheckBoxSetOption(word wIdx, bool bShowText, bool bShowChcek);
	bool	CheckBoxGetOption(word wIdx, bool& bShowText, bool& bShowChcek);

	//ComboBox Access Function
	bool	ComboBoxLabelInsert(word wIdx, CString* stArray, word	wCnt);
	bool	ComboBoxSetCurSelIndex(word wIdx, word wIndex);
	bool	ComboBoxGetCurSelIndex(word wIdx, word& wIndex);
	bool	ComboBoxGetCurLabel(word wIdx, LPTSTR& lpStr);
	bool	ComboBoxGetSellLabel(word wIdx, word& wSel, LPTSTR& lpStr);

	//EditBox Access Function
	//long
	bool	EditBoxSetLong(word wIdx, long Val);
	bool	EditBoxGetLong(word wIdx, long& Val);

	//dword
	bool	EditBoxSetDword(word wIdx, DWORD Val);
	bool	EditBoxGetDword(word wIdx, DWORD&  Val);

	//float
	bool	EditBoxSetFloat(word wIdx, word wDecimal, float Val);
	bool	EditBoxGetFloat(word wIdx, float&  Val);

	//int
	bool	EditBoxSetInt(word wIdx, int Val);
	bool	EditBoxGetInt(word wIdx, int&  Val);

	//double
	bool	EditBoxSetDouble(word wIdx, word wDecimal, double Val);
	bool	EditBoxGetDouble(word wIdx, double&  Val);

	//Text
	bool	EditBoxSetText(word wIdx, LPCTSTR Val);
	bool	EditBoxGetText(word wIdx, CString&  Val);

	//Option
	bool	EditBoxSetOption(word wIdx, bool bMultyLine, bool bPassWD, bool bNumberical);
	bool	EditBoxGetOption(word wIdx, bool& bMultyLine, bool& bPassWD, bool& bNumberical);

	//IpAddress Access Function
	bool	IPAddressSetAddress(word wIdx, DWORD dwAddress);
	bool	IPAddressSetAddress(word wIdx, CString stAddress);
	bool	IPAddressSetAddress(word wIdx, BYTE bField1, BYTE bField2, BYTE bField3, BYTE bField4);

	bool	IPAddressGetAddress(word wIdx, DWORD& dwAddress);
	bool	IPAddressGetAddress(word wIdx, CString& stAddress);
	bool	IPAddressGetAddress(word wIdx, BYTE& bField1, BYTE& bField2, BYTE& bField3, BYTE& bField4);

	//Static Access	Function
	bool	StaticSetStatic(word wIdx, CString stText);
	bool	StaticGetStatic(word wIdx, CString& stText);

	//Main Function
	bool	NodeItemAlloc(vecTvItemCnt Item);
	bool	NodeItemAllocUnit(size_t nType, long nCnt);
	bool	NodeItemFree(vecTvItemCnt Item);
	bool	NodeItemFreeUnit(size_t nType, long nCnt);
	bool	NodeItemClear(size_t nType);






};

