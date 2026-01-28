#include "stdafx.h"
#include "RavidPreHeaderFormView.h"

bool	Init_CtrlTreeView(CRavidTreeViewEx* pCtrl, TvInitInfo& param)
{
	bool ret = false;

	if (FALSE == ((CRavidTreeViewEx*)(pCtrl))->Create(dwstyle, param.crResult, param.pParent, param.dwOption, param.CtrlID))
	{
		CLogManager::Write(0, _T("Init_CtrlTreeView Fail"));
		return ret;
	}

	if (false == ((CRavidTreeViewEx*)(pCtrl))->NodeItemFillCnt(param.vecCnt))
	{
		CLogManager::Write(0, _T("Init_CtrlTreeView Fill Cnt Fail"));
		return ret;
	}

	if (false == ((CRavidTreeViewEx*)(pCtrl))->NodeItemAlloc(param.vecCnt))
	{
		CLogManager::Write(0, _T("Init_CtrlTreeView Alloc Fail"));
		return ret;
	}

	long lSize = ((CRavidTreeViewEx*)(pCtrl))->GetColumn();

	((CRavidTreeViewEx*)(pCtrl))->SetColumn(lSize + 100);

	ret = true;

	return ret;

}

bool	Free_CtrlTreeView(CRavidTreeViewEx* pCtrl)
{
	bool ret = false;

	vecTvItemCnt	vec;

	vec.clear();
	if (pCtrl == nullptr)
	{
		CLogManager::Write(0, _T("CRavidTreeViewEx Is Null"));
		return ret;
	}
	else
	{
		pCtrl->DeleteAllItems();

		if (false == ((CRavidTreeViewEx*)(pCtrl)->NodeItemGetCnt(vec)))
		{
			CLogManager::Write(0, _T("CRavidTreeViewEx count Get fail"));
			return ret;
		}

		if (false == ((CRavidTreeViewEx*)(pCtrl)->NodeItemFree(vec)))
		{
			CLogManager::Write(0, _T("CRavidTreeViewEx Free fail"));
			return ret;
		}
	}

	ret = true;

	return ret;

}