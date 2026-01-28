#include "stdafx.h"
#include "RavidTreeViewEx.h"

CRavidTreeViewEx::CRavidTreeViewEx() :
	CRavidTreeView()
{
	m_vecItem.clear();
}

CRavidTreeViewEx::~CRavidTreeViewEx()
{
}

bool CRavidTreeViewEx::NodeItemInit(int nType, int nNum)
{
	bool ret = false;

	if (nNum > m_vecItem[nType])
		CLogManager::Write(0, _T("[Ln : %d, %s] Node 생성 실패"), __LINE__, _T(__FUNCTION__));
	
	if (nType == TREEVIEW_ITEM_TITLE)
	{
		CRavidTreeViewItem* pItem = nullptr;
		pItem = new CRavidTreeViewItem;
		m_pNode.push_back(pItem);
		ret = true;
	}
	else
	{
		switch (nType)
		{
		case TREEVIEW_ITEM_CHKBOX:
		{
			CRavidTreeViewItemCheckBox* pItem = nullptr;
			pItem = new CRavidTreeViewItemCheckBox;
			m_pCheck.push_back(pItem);
			ret = true;
			break;
		}
		case TREEVIEW_ITEM_CMBBOX:
		{
			CRavidTreeViewItemComboBox* pItem = nullptr;
			pItem = new CRavidTreeViewItemComboBox;
			m_pCombo.push_back(pItem);
			ret = true;
			break;
		}
		case TREEVIEW_ITEM_EDIT:
		{
			CRavidTreeViewItemEdit* pItem = nullptr;
			pItem = new CRavidTreeViewItemEdit;
			m_pEdit.push_back(pItem);
			ret = true;
			break;
		}
		case TREEVIEW_ITEM_IPADDR:
		{
			CRavidTreeViewItemIPAddress* pItem = nullptr;
			pItem = new CRavidTreeViewItemIPAddress;
			m_pIpAddr.push_back(pItem);
			ret = true;
			break;
		}
		case TREEVIEW_ITEM_STATIC:
		{
			CRavidTreeViewItemStatic* pItem = nullptr;
			pItem = new CRavidTreeViewItemStatic;
			m_pStatic.push_back(pItem);
			ret = true;
			break;
		}
		}
	}
	return ret;
}

bool CRavidTreeViewEx::NodeItemFree(int nType, int nNum)
{
	bool ret = false;

	if (nNum > m_vecItem[nType])
		CLogManager::Write(0, _T("[Ln : %d, %s] Node 소멸 실패"), __LINE__, _T(__FUNCTION__));

	switch (nType)
	{
	case TREEVIEW_ITEM_TITLE:	delete m_pNode[nNum];	m_pNode[nNum] = nullptr;	ret = true;	break;
	case TREEVIEW_ITEM_CHKBOX:	delete m_pCheck[nNum];	m_pCheck[nNum] = nullptr;	ret = true;	break;
	case TREEVIEW_ITEM_CMBBOX:	delete m_pCombo[nNum];	m_pCombo[nNum] = nullptr;	ret = true;	break;
	case TREEVIEW_ITEM_EDIT:	delete m_pEdit[nNum];	m_pEdit[nNum] = nullptr;	ret = true;	break;
	case TREEVIEW_ITEM_IPADDR:	delete m_pIpAddr[nNum];	m_pIpAddr[nNum] = nullptr;	ret = true;	break;
	case TREEVIEW_ITEM_STATIC:	delete m_pStatic[nNum];	m_pStatic[nNum] = nullptr;	ret = true;	break;
	}

	return ret;
}

bool CRavidTreeViewEx::NodeItemGet(int nType, int nNum, CRavidTreeViewItem* pItem)
{
	bool ret = false;

	switch (nType)
	{
	case TREEVIEW_ITEM_TITLE:	pItem = (CRavidTreeViewItem*)(m_pNode[nNum]);	ret = true;	break;
	case TREEVIEW_ITEM_CHKBOX:	pItem = (CRavidTreeViewItem*)(m_pCheck[nNum]);	ret = true;	break;
	case TREEVIEW_ITEM_CMBBOX:	pItem = (CRavidTreeViewItem*)(m_pCombo[nNum]);	ret = true;	break;
	case TREEVIEW_ITEM_EDIT:	pItem = (CRavidTreeViewItem*)(m_pEdit[nNum]);	ret = true;	break;
	case TREEVIEW_ITEM_IPADDR:	pItem = (CRavidTreeViewItem*)(m_pIpAddr[nNum]);	ret = true;	break;
	case TREEVIEW_ITEM_STATIC:	pItem = (CRavidTreeViewItem*)(m_pStatic[nNum]);	ret = true;	break;
	}

	return ret;
}

bool CRavidTreeViewEx::NodeItemFillCnt(TreeViewItemCnt Item)
{
	bool ret = false;

	if (m_vecItem.size())
		m_vecItem.clear();

	m_vecItem.push_back(Item.nNodeCnt);
	m_vecItem.push_back(Item.nChkCnt);
	m_vecItem.push_back(Item.nCmbCnt);
	m_vecItem.push_back(Item.nEditCnt);
	m_vecItem.push_back(Item.nIpAddrCnt);
	m_vecItem.push_back(Item.nStaticCnt);

	ret = true;

	return ret;
}

bool CRavidTreeViewEx::NodeItemFillCnt(vecTvItemCnt Item)
{
	bool ret = false;

	if (m_vecItem.size() > 0)
		m_vecItem.clear();

	m_vecItem.assign(Item.begin(), Item.end());

	ret = true;

	return ret;
}

bool CRavidTreeViewEx::NodeItemGetCnt(vecTvItemCnt& Item)
{
	bool ret = false;

	if (Item.size() > 0)
		Item.clear();

	Item.assign(m_vecItem.begin(), m_vecItem.end());

	ret = true;

	return ret;
}

bool CRavidTreeViewEx::NodeItemInsert(TvInsertItem& Item)
{
	bool ret = false;

	switch (Item.wType)
	{
	case TREEVIEW_ITEM_TITLE:	NodeItemTitleInsert(Item, Item.nodeItem); ret = true; break;
	case TREEVIEW_ITEM_CHKBOX:	NodeItemCheckInsert(Item, Item.uTyItemOP.CheckItem); ret = true; break;
	case TREEVIEW_ITEM_CMBBOX:	NodeItemComboInsert(Item, Item.uTyItemOP.ComboItem); ret = true; break;
	case TREEVIEW_ITEM_EDIT:	NodeItemEditInsert(Item, Item.uTyItemOP.EditItem); ret = true; break;
	case TREEVIEW_ITEM_IPADDR:	NodeItemIPAddressInsert(Item, Item.uTyItemOP.IpAddrItem); ret = true; break;
	case TREEVIEW_ITEM_STATIC:	NodeItemStaticInsert(Item, Item.uTyItemOP.StaticItem); ret = true; break;
	default:
		break;
	}

	return ret;
}

bool CRavidTreeViewEx::NodeItemAlloc(vecTvItemCnt Item)
{
	bool ret = false;
	long	nLoopCnt = 0;

	for (size_t nType = 0; nType < TREEVIEW_MAX_CNT; nType++)
	{
		nLoopCnt = m_vecItem[nType];
		if (!NodeItemAllocUnit(nType, nLoopCnt))
		{
			CLogManager::Write(0, _T("[Ln : %d, %s] Node Item 생성 실패"), __LINE__, _T(__FUNCTION__));
			ret = false;
			break;
		}
		else ret = true;
	}

	return ret;
}

bool CRavidTreeViewEx::NodeItemAllocUnit(size_t nType, long nCnt)
{
	bool ret = false;

	if (nCnt == 0)
		return true;

	for (size_t i = 0; i < nCnt; i++)
	{
		if (!NodeItemInit((int)nType, (int)i))
		{
			CLogManager::Write(0, _T("[Ln : %d, %s] Node 생성 실패"), __LINE__, _T(__FUNCTION__));
			ret = false;
			break;
		}
		else
			ret = true;
	}
	
	return ret;
}

bool CRavidTreeViewEx::NodeItemFree(vecTvItemCnt Item)
{
	bool ret = false;

	long nLoopCnt = 0;
	int nType = TREEVIEW_MAX_CNT;

	do 
	{
		nType--;
		nLoopCnt = Item[nType];

		if (!NodeItemFreeUnit(nType, nLoopCnt))
		{
			CLogManager::Write(0, _T("[Ln : %d, %s] Node Item 소멸 실패"), __LINE__, _T(__FUNCTION__));
			ret = false;
			break;
		}
		else ret = true;


	} while (nType > TREEVIEW_ITEM_TITLE);

	return ret;
}

bool CRavidTreeViewEx::NodeItemFreeUnit(size_t nType, long nCnt)
{
	bool ret = false;

	if (!NodeItemClear(nType))
	{
		CLogManager::Write(0, _T("[Ln : %d, %s] Node Clear 실패"), __LINE__, _T(__FUNCTION__));
		ret = false;

	}
	else
		ret = true;

	return ret;
}

bool CRavidTreeViewEx::NodeItemClear(size_t nType)
{
	bool ret = false;

	switch (nType)
	{
	case TREEVIEW_ITEM_TITLE:	if (m_pNode.size() > 0) m_pNode.clear();	ret = true;	break;
	case TREEVIEW_ITEM_CHKBOX:	if (m_pCheck.size() > 0) m_pCheck.clear();	ret = true;	break;
	case TREEVIEW_ITEM_CMBBOX:	if (m_pCombo.size() > 0) m_pCombo.clear();	ret = true;	break;
	case TREEVIEW_ITEM_EDIT:	if (m_pEdit.size() > 0) m_pEdit.clear();	ret = true;	break;
	case TREEVIEW_ITEM_IPADDR:	if (m_pIpAddr.size() > 0) m_pIpAddr.clear();	ret = true;	break;
	case TREEVIEW_ITEM_STATIC:	if (m_pStatic.size() > 0) m_pStatic.clear();	ret = true;	break;
	}

	return ret;
}
