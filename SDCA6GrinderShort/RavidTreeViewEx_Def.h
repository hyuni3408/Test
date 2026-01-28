#pragma once

#define TREE_MAX_ITEM		(100)

#include <vector>
#include <iostream>

using namespace std;

#define vecTvItemCnt	vector<long>

typedef enum TreeViewNodeItem
{
	TREEVIEW_ITEM_TITLE	= 0,
	TREEVIEW_ITEM_CHKBOX,
	TREEVIEW_ITEM_CMBBOX,
	TREEVIEW_ITEM_EDIT,
	TREEVIEW_ITEM_IPADDR,
	TREEVIEW_ITEM_STATIC,
	TREEVIEW_MAX_CNT,
}TreeViewNodeItem_e;

typedef struct TreeViewItemCnt
{
	long nNodeCnt;
	long nChkCnt;
	long nCmbCnt;
	long nEditCnt;
	long nIpAddrCnt;
	long nStaticCnt;

	TreeViewItemCnt()
	{
		clear();
	}

	void clear()
	{
		nNodeCnt = 0;
		nChkCnt = 0;
		nCmbCnt = 0;
		nEditCnt = 0;
		nIpAddrCnt = 0;
		nStaticCnt = 0;
	}

	void copy(const TreeViewItemCnt& param)
	{
		nNodeCnt	= param.nNodeCnt	;
		nChkCnt		= param.nChkCnt		;
		nCmbCnt		= param.nCmbCnt		;
		nEditCnt	= param.nEditCnt	;
		nIpAddrCnt	= param.nIpAddrCnt	;
		nStaticCnt	= param.nStaticCnt	;

	}

}TreeViewItemCnt_s;

typedef struct TvNodeItem
{
	LPCTSTR		lpLabel;
	LPCTSTR		lpInfo;
	COLORREF	crlTxtColor;
	COLORREF	crlBgColor;

	TvNodeItem()
	{
		clear();
	}

	void clear()
	{
		lpLabel = _T("");
		lpInfo = _T("");
		crlTxtColor = CLR_BLACK;
		crlBgColor = CLR_WHITE;
	}

	void copy(const TvNodeItem& param)
	{
		FillTvNodeItem(param.lpLabel, param.lpInfo, param.crlTxtColor, param.crlBgColor);
	}

	void FillTvNodeItem(const LPCTSTR& val0, const LPCTSTR& val1, const COLORREF& val2, const COLORREF& val3)
	{
		lpLabel = val0;
		lpInfo = val1;
		crlTxtColor = val2;
		crlBgColor = val3;

	}
}TvNodeItem_s;

typedef struct TvChcekItem
{
	bool	bChecked;
	DWORD	dwOption;
	//TvNodeItem	node;

	TvChcekItem()
	{
		clear();
	}

	void clear()
	{
		bChecked = false;
		dwOption = 0;
	}

	void copy(const TvChcekItem& param)
	{
		FillTvCheckItem(param.bChecked, param.dwOption);
	}

	void FillTvCheckItem(const bool& val0, const DWORD& val1)
	{
		bChecked = val0;
		dwOption = val1;

	}
}TvChcekItem_s;

typedef struct TvComboItem
{
	DWORD	dwAddStyle;

	TvComboItem()
	{
		dwAddStyle = 0;
	}

	void clear()
	{
		dwAddStyle = 0;
	}

	void copy(const TvComboItem& param)
	{
		FillTvComboItem(param.dwAddStyle);
	}

	void FillTvComboItem(const DWORD& val0)
	{
		dwAddStyle =val0;

	}
	//TvNodeItem	node;
}TvComboItem_s;

typedef struct TvEditItem
{
	DWORD	dwEditOpt;
	DWORD	dwAddStyle;

	TvEditItem()
	{
		clear();
	}

	void clear()
	{
		dwEditOpt = 0;
		dwAddStyle = 0;
	}

	void copy(const TvEditItem& param)
	{
		FillTvEditItem(param.dwEditOpt, param.dwAddStyle);

	}

	void FillTvEditItem(const DWORD& val0, const DWORD& val1)
	{
		dwEditOpt = val0;
		dwAddStyle = val1;
	}
	//TvNodeItem	node;
}TvEditItem_s;

typedef struct TvIpAddrItem
{
	DWORD	dwAddrStyle;
	//TvNodeItem	node;

	TvIpAddrItem()
	{
		clear();
	}

	void clear()
	{
		dwAddrStyle = 0;
	}

	void copy(const TvIpAddrItem& param)
	{
		FillTvIpAddrItem(param.dwAddrStyle);
	}

	void FillTvIpAddrItem(const DWORD& val0)
	{
		dwAddrStyle = val0;
	}
}TvIpAddrItem_s;

typedef struct TvIpStaticItem
{
	DWORD	dwOption;
	//TvNodeItem	node;

	TvIpStaticItem()
	{
		clear();
	}

	void clear()
	{
		dwOption = 0;
	}

	void copy(const TvIpStaticItem& param)
	{
		FillTvIpStaticItem(param.dwOption);
	}

	void FillTvIpStaticItem(const DWORD& val0)
	{
		dwOption = val0;
	}
}TvIpStaticItem_s;

typedef union TvItemOPT
{
	TvChcekItem		CheckItem;
	TvComboItem		ComboItem;
	TvEditItem		EditItem;
	TvIpAddrItem	IpAddrItem;
	TvIpStaticItem	StaticItem;

	TvItemOPT()
	{
		clear();
	}

	void clear()
	{
		CheckItem.clear();
		ComboItem.clear();
		EditItem.clear();
		IpAddrItem.clear();
		StaticItem.clear();
	}

}TvItemOPT_u;

typedef struct TvInsertItem
{
	long lMstNum;
	long lSubNum;
	word wType;
	TvNodeItem_s	nodeItem;
	TvItemOPT_u		uTyItemOP;

	TvInsertItem()
	{
		clear();
	}

	void clear()
	{
		lMstNum = -1;
		lSubNum = -1;
		wType = TREEVIEW_ITEM_TITLE;
		nodeItem.clear();
	}

	void copy(TvInsertItem& param)
	{
		FillTvInsertItem(param.lMstNum, param.lSubNum, param.wType, param.nodeItem, param.uTyItemOP);
	}

	void FillTvInsertItem(const long& val0, const long& val1, const word& val2, const TvNodeItem& val3, TvItemOPT& val4)
	{
		lMstNum = val0;
		lSubNum = val1;
		wType = val2;
		nodeItem.copy(val3);

		switch (wType)
		{
		case TREEVIEW_ITEM_CHKBOX:
			uTyItemOP.CheckItem.copy(val4.CheckItem);
			break;
		case TREEVIEW_ITEM_CMBBOX:
			uTyItemOP.ComboItem.copy(val4.ComboItem);
			break;
		case TREEVIEW_ITEM_EDIT:
			uTyItemOP.EditItem.copy(val4.EditItem);
			break;
		case TREEVIEW_ITEM_IPADDR:
			uTyItemOP.IpAddrItem.copy(val4.IpAddrItem);
			break;
		case TREEVIEW_ITEM_STATIC:
			uTyItemOP.StaticItem.copy(val4.StaticItem);
			break;
		default:
			break;
		}
	}


}TvInsertItem_s;

typedef enum TvDataArea
{
	TvData_Background = 0,
	TvData_Text,
	TvData_TitleBk,
	TvData_Titletext,
	TvData_MonthBk,
	TvData_Trailing_Text,
}TvDataArea_e;