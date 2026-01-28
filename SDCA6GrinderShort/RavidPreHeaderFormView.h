#pragma once
#include "RavidTreeViewEx.h"

typedef struct TvInitInfo
{
	CWnd* pParent;
	UINT	CtrlID;
	vecTvItemCnt	vecCnt;
	DWORD	dwStyle;
	DWORD	dwOption;
	CRect	crResult;

	TvInitInfo()
	{
		clear();
	}

	void clear()
	{
		pParent = nullptr;
		CtrlID = 0;
		vecCnt.clear();
		dwStyle = 0;
		dwOption = 0;
		crResult.SetRectEmpty();
	}

	void FillTvInitInfo(CWnd* v0, const UINT& v1, vecTvItemCnt& v2, DWORD& v3, DWORD& v4, CRect& v5)
	{
		pParent = v0;
		CtrlID = v1;
		vecCnt.assign(v2.begin(), v2.end());
		dwStyle = v3;
		dwOption = v4;
		crResult = v5;
	}

}TvInitInfo_s;

bool	Init_CtrlTreeView(CRavidTreeViewEx*	pCtrl, TvInitInfo& param);
bool	Free_CtrlTreeView(CRavidTreeViewEx* pCtrl);

