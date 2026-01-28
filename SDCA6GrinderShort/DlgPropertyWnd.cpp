// DlgPropertyWnd.cpp: 구현 파일
//

#include "stdafx.h"
#include "SDCA6GrinderShort.h"
#include "afxdialogex.h"
#include "DlgPropertyWnd.h"
#include "RavidPreHeaderFormView.h"

#define DF_DECIMAL	(3)
#define MASK_COUNT	(10)

// CDlgPropertyWnd 대화 상자

IMPLEMENT_DYNAMIC(CDlgPropertyWnd, CDialogEx)

CDlgPropertyWnd::CDlgPropertyWnd(CWnd* pParent /*=nullptr*/)
	: CDialogEx(DLG_PROPERTY_WND, pParent)
{

}

CDlgPropertyWnd::~CDlgPropertyWnd()
{
}

void CDlgPropertyWnd::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

bool CDlgPropertyWnd::InitTreeView(vecTvItemCnt& vec)
{
	bool ret = false;

	DWORD dwstyle, dwOption;
	CRect	crResult;
	TvInitInfo	tvInfo;

	dwstyle = WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
	dwOption = RT_OPTIONS_SHADEEXPANDCOLUMN | RT_OPTIONS_SHADEROOTITEMS | RT_OPTIONS_SHOWINFOWINDOW;

	GetDlgItem(ST_TREEVIEW)->GetClientRect(crResult);
	GetDlgItem(ST_TREEVIEW)->ClientToScreen(crResult);

	//crResult.MoveToY(30);
	ScreenToClient(crResult);

	tvInfo.FillTvInitInfo(this, ST_TREEVIEW, vec, dwstyle, dwOption, crResult);
	Init_CtrlTreeView(&m_ctrlTreeView, tvInfo);

	ret = true;	

	return ret;
}

bool CDlgPropertyWnd::FillCrackParameterHeader(CString* stArray)
{
	bool ret = false;

	do 
	{
		TvInsertItem	istItem;
		TvNodeItem		nodeItem;
		TvItemOPT		uTvOpt;

		for(int nTitle = 0; nTitle < DPW_TITLE_MAX; nTitle++)
		{
			nodeItem.clear();
			uTvOpt.clear();

			switch(nTitle)
			{
			case DPW_TITLE_Default:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
					CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(nTitle, -1, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				break;
			}
			case DPW_TITLE_CamParam:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
										CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if(false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for(int nEdit = DPW_EDIT_DBL_Inspect_Deefect_CareSizeX; nEdit <= DPW_EDIT_DBL_Inspect_Offset_BtmY; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);

					switch(nEdit)
					{
					case DPW_EDIT_LONG_Inspect_Deefect_BlackGv:
					case DPW_EDIT_LONG_Inspect_Deefect_WhiteGv:
					case DPW_EDIT_LONG_Inspect_EdgeGv:
						uTvOpt.EditItem.FillTvEditItem(RT_EDIT_NUMERICAL, NULL);
						break;
					default:
						uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
						break;
					}


					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if(false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
				}
				break;
			}

			case DPW_TITLE_MASK_USED:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
										CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if(false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for(int nChcek = 0; nChcek < DPW_CHECK_MAX; nChcek++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stChckLabelArray[nChcek], stChckLabelArray[nChcek], CLR_BLACK, CLR_WHITE);
					uTvOpt.CheckItem.FillTvCheckItem(true, 0);
					istItem.FillTvInsertItem(nTitle, nChcek, TREEVIEW_ITEM_CHKBOX, nodeItem, uTvOpt);
					if(false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));

					m_ctrlTreeView.CheckBoxSetOption(nChcek, false, true);
				}
				break;
			}
			case DPW_TITLE_MASK_AREA:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
										CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if(false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for(int nEdit = DPW_EDIT_STR_MASK_AREA1; nEdit <= DPW_EDIT_STR_MASK_AREA10; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);
					uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if(false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
				}
				break;
			}
			case DPW_TITLE_CURVED_LIMIT:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
										CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if(false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for(int nEdit = DPW_EDIT_DBL_LEFT_RIGHT_CURVED; nEdit <= DPW_EDIT_DBL_UP_DOWN_CURVED; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);
					uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if(false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
				}
				break;
			}
			case DPW_TITLE_CCUT_PARAM:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
										CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if(false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));


				//nTitle++;
				break;
			}
			case DPW_TITLE_CCUT_TOP_PARAM:
			{
				nodeItem.clear();
				uTvOpt.clear();
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
										CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_TITLE_CCUT_PARAM, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if(false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for(int nEdit = DPW_EDIT_DBL_CCUT_TOP_GRIND; nEdit <= DPW_EDIT_DBL_CCUT_TOP_GRIND_OFS; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);
					uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if(false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
				}
				break;
			}
			case DPW_TITLE_CCUT_BTM_PARAM:
			{
				nodeItem.clear();
				uTvOpt.clear();
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
										CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_TITLE_CCUT_PARAM, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if(false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for(int nEdit = DPW_EDIT_DBL_CCUT_BTM_GRIND; nEdit <= DPW_EDIT_DBL_CCUT_BTM_GRIND_OFS; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);
					uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if(false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
				}
				break;
			}
			case DPW_TITLE_CCUT_DEFECT_OFS:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
										CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if(false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));
				for(int nEdit = DPW_EDIT_DBL_CCUT_DEFECTAREA_OFS; nEdit <= DPW_EDIT_DBL_CCUT_DEFECTAREA_OFS; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);
					uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if(false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
				}

				break;
			}
			case DPW_TITLE_CCUT_DEFECT_SIZE:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
										CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if(false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));
				for(int nEdit = DPW_EDIT_DBL_CCUT_DEFECT_SIZECCUT_X; nEdit <= DPW_EDIT_DBL_CCUT_CHIPPING_SIZECCUT_Y; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);
					uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if(false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
				}

				break;
			}
			default:
				break;
			}
		}
		ret = true;
	} while (false);


	return ret;
}

#ifndef DF_PG_SHORT
bool CDlgPropertyWnd::FillSideParameterHeader(CString* stArray)
{
	bool ret = false;

	do
	{
		TvInsertItem	istItem;
		TvNodeItem		nodeItem;
		TvItemOPT		uTvOpt;

		for (int nTitle = 0; nTitle < DPW_SIDE_TITLE_MAX; nTitle++)
		{
			nodeItem.clear();
			uTvOpt.clear();

			switch (nTitle)
			{
			case DPW_SIDE_TITLE_Default:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
					CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(nTitle, -1, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));
				break;
			}
			case DPW_SIDE_TITLE_CamParam:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
					CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_SIDE_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for (int nEdt = DPW_SIDE_EDIT_OUTER_GV; nEdt <= DPW_SIDE_EDIT_LIMIT_BTM_WIDTH_LIMIT; nEdt++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stSideEditLabelArray[nEdt], stSideEditLabelArray[nEdt], CLR_BLACK, CLR_WHITE);
					switch (nEdt)
					{
					case DPW_SIDE_EDIT_OUTER_GV:
					case DPW_SIDE_EDIT_INNER_GV:
						uTvOpt.EditItem.FillTvEditItem(RT_EDIT_NUMERICAL, NULL);
					default:
						uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
						break;
					}
					istItem.FillTvInsertItem(nTitle, nEdt, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if (false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
				}
				break;
			}
			case DPW_SIDE_A_GLASS_PARAM:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
					CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_SIDE_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for (int nEdit = DPW_SIDE_EDIT_CHIPPING_SIZE_X_CCUT; nEdit <= DPW_SIDE_EDIT_CHIPPING_GV_CCUT; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stSideEditLabelArray[nEdit], stSideEditLabelArray[nEdit], CLR_BLACK, CLR_WHITE);
					switch (nEdit)
					{
					case DPW_SIDE_EDIT_CHIPPING_GV_CCUT:
						uTvOpt.EditItem.FillTvEditItem(RT_EDIT_NUMERICAL, NULL);
					default:
						uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
						break;
					}
					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if (false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
					//m_ctrlTreeView.EditBoxSetOption(nEdit, false, false, false);
				}
				break;
			}
			case DPW_SIDE_B_GLASS_PARAM:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
					CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_SIDE_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for (int nEdit = DPW_SIDE_EDIT_CHIPPING_SIZE_X_RCUT; nEdit <= DPW_SIDE_EDIT_CHIPPING_OFS_BTM; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stSideEditLabelArray[nEdit], stSideEditLabelArray[nEdit], CLR_BLACK, CLR_WHITE);
					switch (nEdit)
					{
					case DPW_SIDE_EDIT_CHIPPING_GV_RCUT:
						uTvOpt.EditItem.FillTvEditItem(RT_EDIT_NUMERICAL, NULL);
					default:
						uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
						break;
					}
					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if (false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
					//m_ctrlTreeView.EditBoxSetOption(nEdit, false, false, false);

				}
				break;
			}
			case DPW_SIDE_CAMERA_ALRAM_ONOFF:
			{
				nodeItem.clear();
				uTvOpt.clear();
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
					CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_SIDE_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for (int nChk = DPW_SIDE_CHECK_ALRAM; nChk <= DPW_SIDE_CHECK_ALRAM; nChk++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stSideCheckLabelArray[nChk], stSideCheckLabelArray[nChk], CLR_BLACK, CLR_WHITE);
					uTvOpt.CheckItem.FillTvCheckItem(true, 0);
					istItem.FillTvInsertItem(nTitle, nChk, TREEVIEW_ITEM_CHKBOX, nodeItem, uTvOpt);
					if (false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
					m_ctrlTreeView.CheckBoxSetOption(nChk, false, true);
				}

				break;
			}
			case DPW_SIDE_CHIPPING_NG_COUNT:
			{
				nodeItem.clear();
				uTvOpt.clear();
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
					CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_SIDE_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for (int nEdit = DPW_SIDE_EDIT_CHIPPING_CARE_BASE_CNT; nEdit <= DPW_SIDE_EDIT_CHIPPING_CARE_BASE_CNT; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stSideEditLabelArray[nEdit], stSideEditLabelArray[nEdit], CLR_BLACK, CLR_WHITE);
					switch (nEdit)
					{
					case DPW_SIDE_EDIT_CHIPPING_CARE_BASE_CNT:
						uTvOpt.EditItem.FillTvEditItem(RT_EDIT_NUMERICAL, NULL);
					default:
						uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
						break;
					}
					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if (false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
					//m_ctrlTreeView.EditBoxSetOption(nEdit, false, false, false);

				}
				break;
			}
			case DPW_SIDE_CHIPPING_CARE_COUNT:
			{
				nodeItem.clear();
				uTvOpt.clear();
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
					CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_SIDE_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for (int nEdit = DPW_SIDE_EDIT_CHIPPING_CARE_CARE_CNT; nEdit <= DPW_SIDE_EDIT_CHIPPING_CARE_CARE_CNT; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stSideEditLabelArray[nEdit], stSideEditLabelArray[nEdit], CLR_BLACK, CLR_WHITE);
					switch (nEdit)
					{
					case DPW_SIDE_EDIT_CHIPPING_CARE_CARE_CNT:
						uTvOpt.EditItem.FillTvEditItem(RT_EDIT_NUMERICAL, NULL);
					default:
						uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
						break;
					}
					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if (false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
				}
				break;
			}
			case DPW_SIDE_ADMINISTRATOR:
			{
				nodeItem.clear();
				uTvOpt.clear();
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
					CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_SIDE_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for (int nChk = DPW_SIDE_CHECK_SKIP_POS_00; nChk <= DPW_SIDE_CHECK_SKIP_POS_19; nChk++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stSideCheckLabelArray[nChk], stSideCheckLabelArray[nChk], CLR_BLACK, CLR_WHITE);
					uTvOpt.CheckItem.FillTvCheckItem(true, 0);
					istItem.FillTvInsertItem(nTitle, nChk, TREEVIEW_ITEM_CHKBOX, nodeItem, uTvOpt);
					if (false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
					m_ctrlTreeView.CheckBoxSetOption(nChk, false, true);
				}

				break;
			}
			
			default:
				break;
			}
		}

		/*for (int nEdit = DPW_SIDE_EDIT_OUTER_GV; nEdit < DPW_SIDE_EDIT_MAX; nEdit++)
		{
			switch (nEdit)
			{
			case DPW_SIDE_EDIT_OUTER_GV:
			case DPW_SIDE_EDIT_INNER_GV:
			case DPW_SIDE_EDIT_CHIPPING_GV_CCUT:
			case DPW_SIDE_EDIT_CHIPPING_GV_RCUT:
			case DPW_SIDE_EDIT_CHIPPING_CARE_BASE_CNT:
			case DPW_SIDE_EDIT_CHIPPING_CARE_CARE_CNT:
				m_ctrlTreeView.EditBoxSetOption(nEdit, false, false, true);
				break;
			default:
				m_ctrlTreeView.EditBoxSetOption(nEdit, false, false, false);
				break;
			}
		}*/
		ret = true;
	} while (false);


	return ret;
}

bool CDlgPropertyWnd::FillGrinderParameterHeader(CString* stArray)
{
	bool ret = false;

	do
	{
		TvInsertItem	istItem;
		TvNodeItem		nodeItem;
		TvItemOPT		uTvOpt;

		for (int nTitle = 0; nTitle < DPW_GRIND_TITLE_MAX; nTitle++)
		{
			nodeItem.clear();
			uTvOpt.clear();

			switch (nTitle)
			{
			case DPW_GRIND_TITLE_Default:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
					CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(nTitle, -1, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));
				break;
			}

			case DPW_GRIND_TITLE_GRIND_NG_CNT:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
					CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_GRIND_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));
				for (int nEdit = DPW_GRIND_EDIT_GRIND_NG_LIMIT_LEFT; nEdit <= DPW_GRIND_EDIT_GRIND_NG_LIMIT_RIGHT; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stGrindEditLabelArray[nEdit], stGrindEditLabelArray[nEdit], CLR_BLACK, CLR_WHITE);
					uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if (false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
				}
				break;
			}
			case DPW_GRIND_TITLE_GRIND_UPDN_GV:
			{
				nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
					CLR_BLACK, CLR_WHITE);
				istItem.FillTvInsertItem(DPW_GRIND_TITLE_Default, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				for (int nEdit = DPW_GRIND_EDIT_GRIND_TOP_FIND_GV; nEdit <= DPW_GRIND_EDIT_GRIND_BTM_FIND_GV; nEdit++)
				{
					nodeItem.clear();
					uTvOpt.clear();

					nodeItem.FillTvNodeItem(stGrindEditLabelArray[nEdit], stGrindEditLabelArray[nEdit], CLR_BLACK, CLR_WHITE);
					uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
					istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
					if (false == m_ctrlTreeView.NodeItemInsert(istItem))
						CLogManager::Write(0, _T("생성 실패"));
				}
				break;
			}
			
			default:
				break;
			}
		}
		ret = true;
	} while (false);


	return ret;
}

#endif

bool CDlgPropertyWnd::FillTreeViewItem()
{
	bool ret = false;
	CString* stArray = nullptr;
	int nObjID = GetObjectID();

	switch((ELineCamSel) nObjID)
	{
	case ELineCamSel::LEFT_VISION:
	case ELineCamSel::RIGHT_VISION:
	{
		if(GetObjectID() == (int)ELineCamSel::LEFT_VISION)
			stArray = stLeftTitleLabelArray;
		else
			stArray = stRightTitleLabelArray;
		FillCrackParameterHeader(stArray);
		break;
	}
#ifndef DF_PG_SHORT
	case ELineCamSel::SIDE_VISION:
	{
		stArray = stSideTitleLabelArray;
		FillSideParameterHeader(stArray);

		break;
	}
	case ELineCamSel::LINE_LEFT:
	case ELineCamSel::LINE_RIGHT:
	{
		stArray = stGrindTitleLabelArray;
		FillGrinderParameterHeader(stArray);
		break;
	}
#endif
	}

	return ret;
}

bool CDlgPropertyWnd::FreeTreeViewItem()
{
	bool ret = false;

	if (false == Free_CtrlTreeView(&m_ctrlTreeView))
	{
		CLogManager::Write(0, _T("TreeView 소먈 실패"));
		return ret;
	}

	ret = true;

	return ret;
}

bool CDlgPropertyWnd::FillTreeViewCnt(vecTvItemCnt& vec)
{
	bool ret = false;
	int nObjID = GetObjectID();

	for (size_t i = 0; i < TREEVIEW_MAX_CNT; i++)
	{
		switch((ELineCamSel)nObjID)
		{
		case ELineCamSel::LEFT_VISION:
		case ELineCamSel::RIGHT_VISION:
		{
			switch(i)
			{
			case TREEVIEW_ITEM_TITLE:
				vec.push_back(DPW_TITLE_MAX);
				break;
			case TREEVIEW_ITEM_CHKBOX:
				vec.push_back(DPW_CHECK_MAX);
				break;
			case TREEVIEW_ITEM_EDIT:
				vec.push_back(DPW_EDIT_MAX);
				break;
			default:
				vec.push_back(0);
			}
			break;
		}
#ifndef DF_PG_SHORT
		case ELineCamSel::SIDE_VISION:
		{
			switch(i)
			{
			case TREEVIEW_ITEM_TITLE:
				vec.push_back(DPW_SIDE_TITLE_MAX);
				break;
			case TREEVIEW_ITEM_CHKBOX:
				vec.push_back(DPW_SIDE_CHECK_MAX);
				break;
			case TREEVIEW_ITEM_EDIT:
				vec.push_back(DPW_SIDE_EDIT_MAX);
				break;
			default:
				vec.push_back(0);
			}
			break;
		}
		case ELineCamSel::LINE_LEFT:
		case ELineCamSel::LINE_RIGHT:
		{
			switch (i)
			{
			case TREEVIEW_ITEM_TITLE:
				vec.push_back(DPW_GRIND_TITLE_MAX);
				break;
			case TREEVIEW_ITEM_EDIT:
				vec.push_back(DPW_GRIND_EDIT_MAX);
				break;
			default:
				vec.push_back(0);
			}
			break;
		}
		
#endif
		}
	}
	ret = true;

	return ret;
}


BEGIN_MESSAGE_MAP(CDlgPropertyWnd, CDialogEx)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CDlgPropertyWnd 메시지 처리기


BOOL CDlgPropertyWnd::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CDlgPropertyWnd::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	FreeTreeViewItem();
}

void CDlgPropertyWnd::UpdateTitle()
{
	long lCam = GetObjectID();

	switch ((ELineCamSel)lCam)
	{
	case ELineCamSel::LEFT_VISION:
	{
		SetWindowTextW(_T("단변 좌측 크랙 속성 화면"));
		break;
	}
	case ELineCamSel::RIGHT_VISION:
	{
		SetWindowTextW(_T("단변 우측 크랙 속성 화면"));
		break;
	}
#ifndef DF_PG_SHORT
	case ELineCamSel::SIDE_VISION:
	{
		SetWindowTextW(_T("장변 측면 면취 속성 화면"));
		break;
	}
	case ELineCamSel::LINE_LEFT:
	{
		SetWindowTextW(_T("장변 상부 면취 속성 화면"));
		break;
	}
	case ELineCamSel::LINE_RIGHT:
	{
		SetWindowTextW(_T("장변 하부 면취 속성 화면"));
		break;
	}
#endif
	default:
		break;
	}

	if(false == FillTreeViewCnt(m_vecTreeViewCnt))
		CLogManager::Write(0, _T("생성 실패"));
	if(false == InitTreeView(m_vecTreeViewCnt))
		CLogManager::Write(0, _T("생성 실패"));
	if(FillTreeViewItem())
		CLogManager::Write(0, _T("생성 실패"));

}

void CDlgPropertyWnd::SaveLeftCrackParameter()
{
#ifndef DF_PG_SHORT
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
#else
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
#endif
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeX, pModel.lDefectSize_X1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeY, pModel.lDefectSize_Y1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeX, pModel.lDefectSize_Care_X1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeY, pModel.lDefectSize_Care_Y1);
	m_ctrlTreeView.EditBoxGetLong(DPW_EDIT_LONG_Inspect_Deefect_BlackGv, pModel.lDefectGv1);
	m_ctrlTreeView.EditBoxGetLong(DPW_EDIT_LONG_Inspect_Deefect_WhiteGv, pModel.lWhiteDefectGv1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeX, pModel.lChippingSize_X1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeY, pModel.lChippingSize_Y1);
	m_ctrlTreeView.EditBoxGetLong(DPW_EDIT_LONG_Inspect_EdgeGv, pModel.lEdgeGv1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_X, pModel.lInspect_Offset_X1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_Width, pModel.lInspect_Width_X1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_TopY, pModel.lInspect_Offset_TopY1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_BtmY, pModel.lInspect_Offset_BtmY1);

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_LEFT_RIGHT_CURVED, pModel.dblCurved_LroR_Limit);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_UP_DOWN_CURVED, pModel.dblCurved_TroB_Limit);

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND, pModel.dblCcut_LeftTop_LeftGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_TOPTOP_GRIND, pModel.dblCcut_LeftTop_TopGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND_OFS, pModel.dblCcut_LeftTop_GrindOffset);

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND, pModel.dblCcut_LeftBtm_LeftGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_BTMBTM_GRIND, pModel.dblCcut_LeftBtm_BtmGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND_OFS, pModel.dblCcut_LeftBtm_GrindOffset);

	bool bChcek = false;
	for (int i = 0; i < MASK_COUNT; i++)
	{
		m_ctrlTreeView.CheckBoxGetCheck(i, bChcek);
		pModel.lMaskUsed_Left[i] = bChcek;
		m_ctrlTreeView.EditBoxGetText(DPW_EDIT_STR_MASK_AREA1 + i, pModel.lpszRegionMask_Left[i]);
	}

	theApp.GetEvtMain()->GetModelCtrl().SaveModelParam(pModel);
}

void CDlgPropertyWnd::UpdateLeftCrackParameter()
{
#ifndef DF_PG_SHORT
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
#else
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
#endif

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeX, DF_DECIMAL, pModel.lDefectSize_X1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeY, DF_DECIMAL, pModel.lDefectSize_Y1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeX, DF_DECIMAL, pModel.lDefectSize_Care_X1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeY, DF_DECIMAL, pModel.lDefectSize_Care_Y1);
	m_ctrlTreeView.EditBoxSetLong(DPW_EDIT_LONG_Inspect_Deefect_BlackGv, pModel.lDefectGv1);
	m_ctrlTreeView.EditBoxSetLong(DPW_EDIT_LONG_Inspect_Deefect_WhiteGv, pModel.lWhiteDefectGv1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeX, DF_DECIMAL, pModel.lChippingSize_X1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeY, DF_DECIMAL, pModel.lChippingSize_Y1);
	m_ctrlTreeView.EditBoxSetLong(DPW_EDIT_LONG_Inspect_EdgeGv, pModel.lEdgeGv1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_X, DF_DECIMAL, pModel.lInspect_Offset_X1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_Width, DF_DECIMAL, pModel.lInspect_Width_X1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_TopY, DF_DECIMAL, pModel.lInspect_Offset_TopY1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_BtmY, DF_DECIMAL, pModel.lInspect_Offset_BtmY1);

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_LEFT_RIGHT_CURVED, DF_DECIMAL, pModel.dblCurved_LroR_Limit);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_UP_DOWN_CURVED, DF_DECIMAL, pModel.dblCurved_TroB_Limit);

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND, DF_DECIMAL, pModel.dblCcut_LeftTop_LeftGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_TOPTOP_GRIND, DF_DECIMAL, pModel.dblCcut_LeftTop_TopGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND_OFS, DF_DECIMAL, pModel.dblCcut_LeftTop_GrindOffset);

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND, DF_DECIMAL, pModel.dblCcut_LeftBtm_LeftGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_BTMBTM_GRIND, DF_DECIMAL, pModel.dblCcut_LeftBtm_BtmGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND_OFS, DF_DECIMAL, pModel.dblCcut_LeftBtm_GrindOffset);

	for (int i = 0; i < MASK_COUNT; i++)
	{
		m_ctrlTreeView.CheckBoxSetCheck(i, (bool)pModel.lMaskUsed_Left[i]);
		m_ctrlTreeView.EditBoxSetText(DPW_EDIT_STR_MASK_AREA1 + i, pModel.lpszRegionMask_Left[i]);
	}

}

void CDlgPropertyWnd::SaveRightCrackParameter()
{
#ifndef DF_PG_SHORT
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
#else
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
#endif

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeX, pModel.lDefectSize_X2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeY, pModel.lDefectSize_Y2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeX, pModel.lDefectSize_Care_X2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeY, pModel.lDefectSize_Care_Y2);
	m_ctrlTreeView.EditBoxGetLong(DPW_EDIT_LONG_Inspect_Deefect_BlackGv, pModel.lDefectGv2);
	m_ctrlTreeView.EditBoxGetLong(DPW_EDIT_LONG_Inspect_Deefect_WhiteGv, pModel.lWhiteDefectGv2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeX, pModel.lChippingSize_X2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeY, pModel.lChippingSize_Y2);
	m_ctrlTreeView.EditBoxGetLong(DPW_EDIT_LONG_Inspect_EdgeGv, pModel.lEdgeGv2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_X, pModel.lInspect_Offset_X2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_Width, pModel.lInspect_Width_X2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_TopY, pModel.lInspect_Offset_TopY2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_BtmY, pModel.lInspect_Offset_BtmY2);

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_LEFT_RIGHT_CURVED, pModel.dblCurved_LroR_Limit);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_UP_DOWN_CURVED, pModel.dblCurved_TroB_Limit);

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND, pModel.dblCcut_RightTop_RightGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_TOPTOP_GRIND, pModel.dblCcut_RightTop_TopGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND_OFS, pModel.dblCcut_RightTop_GrindOffset);

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND, pModel.dblCcut_RightBtm_RightGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_BTMBTM_GRIND, pModel.dblCcut_RightBtm_BtmGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND_OFS, pModel.dblCcut_RightBtm_GrindOffset);

	bool bCheck = false;
	for (int i = 0; i < MASK_COUNT; i++)
	{
		m_ctrlTreeView.CheckBoxGetCheck(i, bCheck);
		pModel.lMaskUsed_Right[i] = bCheck;
		m_ctrlTreeView.EditBoxGetText(DPW_EDIT_STR_MASK_AREA1 + i, pModel.lpszRegionMask_Right[i]);
	}
	theApp.GetEvtMain()->GetModelCtrl().SaveModelParam(pModel);

}

void CDlgPropertyWnd::UpdateRightCrackParameter()
{
#ifndef DF_PG_SHORT
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
#else
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
#endif

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeX, DF_DECIMAL, pModel.lDefectSize_X2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeY, DF_DECIMAL, pModel.lDefectSize_Y2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeX, DF_DECIMAL, pModel.lDefectSize_Care_X2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeY, DF_DECIMAL, pModel.lDefectSize_Care_Y2);
	m_ctrlTreeView.EditBoxSetLong(DPW_EDIT_LONG_Inspect_Deefect_BlackGv, pModel.lDefectGv2);
	m_ctrlTreeView.EditBoxSetLong(DPW_EDIT_LONG_Inspect_Deefect_WhiteGv, pModel.lWhiteDefectGv2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeX, DF_DECIMAL, pModel.lChippingSize_X2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeY, DF_DECIMAL, pModel.lChippingSize_Y2);
	m_ctrlTreeView.EditBoxSetLong(DPW_EDIT_LONG_Inspect_EdgeGv, pModel.lEdgeGv2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_X, DF_DECIMAL, pModel.lInspect_Offset_X2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_Width, DF_DECIMAL, pModel.lInspect_Width_X2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_TopY, DF_DECIMAL, pModel.lInspect_Offset_TopY2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_BtmY, DF_DECIMAL, pModel.lInspect_Offset_BtmY2);

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_LEFT_RIGHT_CURVED, DF_DECIMAL, pModel.dblCurved_LroR_Limit);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_UP_DOWN_CURVED, DF_DECIMAL, pModel.dblCurved_TroB_Limit);

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND, DF_DECIMAL, pModel.dblCcut_RightTop_RightGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_TOPTOP_GRIND, DF_DECIMAL, pModel.dblCcut_RightTop_TopGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND_OFS, DF_DECIMAL, pModel.dblCcut_RightTop_GrindOffset);

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND, DF_DECIMAL, pModel.dblCcut_RightBtm_RightGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_BTMBTM_GRIND, DF_DECIMAL, pModel.dblCcut_RightBtm_BtmGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND_OFS, DF_DECIMAL, pModel.dblCcut_RightBtm_GrindOffset);

	for (int i = 0; i < MASK_COUNT; i++)
	{
		m_ctrlTreeView.CheckBoxSetCheck(i, pModel.lMaskUsed_Right[i]);
		m_ctrlTreeView.EditBoxSetText(DPW_EDIT_STR_MASK_AREA1 + i, pModel.lpszRegionMask_Right[i]);
	}

}

#ifndef DF_PG_SHORT
void CDlgPropertyWnd::SaveSideParameter()
{
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
	bool bCheck = false;

	m_ctrlTreeView.EditBoxGetLong(DPW_SIDE_EDIT_OUTER_GV, pModel.lSideOuterGv);
	m_ctrlTreeView.EditBoxGetLong(DPW_SIDE_EDIT_INNER_GV, pModel.lSideInnerGv);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_LIMIT_TOP_WIDTH, pModel.dblLimitSideTopWidth);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_LIMIT_TOP_WIDTH_LIMIT, pModel.dblLimitSideTopWidthLimit);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_LIMIT_GAP_WIDTH, pModel.dblLimitSideGapWidth);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_LIMIT_GAP_WIDTH_LIMIT, pModel.dblLimitSideGapWidthLimit);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_LIMIT_BTM_WIDTH, pModel.dblLimitSideBtmWidth);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_LIMIT_BTM_WIDTH_LIMIT, pModel.dblLimitSideBtmWidthLimit);
	
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_X_CCUT,  pModel.dblSideChipping_SizeX_Ccut);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_Y_CCUT,  pModel.dblSideChipping_SizeY_Ccut);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_X_CARE_CCUT,  pModel.dblSideChipping_SizeX_Care_Ccut);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_Y_CARE_CCUT,  pModel.dblSideChipping_SizeY_Care_Ccut);
	m_ctrlTreeView.EditBoxGetLong(DPW_SIDE_EDIT_CHIPPING_GV_CCUT,  pModel.lSideChippingGv_Ccut);

	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_X_RCUT, pModel.dblSideChipping_SizeX_Rcut);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_Y_RCUT, pModel.dblSideChipping_SizeY_Rcut);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_X_CARE_RCUT, pModel.dblSideChipping_SizeX_Care_Rcut);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_Y_CARE_RCUT, pModel.dblSideChipping_SizeY_Care_Rcut);
	m_ctrlTreeView.EditBoxGetLong(DPW_SIDE_EDIT_CHIPPING_GV_RCUT, pModel.lSideChippingGv_Ccut);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_CHIPPING_OFS_TOP, pModel.dblSideChipping_OffsetTop);
	m_ctrlTreeView.EditBoxGetDouble(DPW_SIDE_EDIT_CHIPPING_OFS_BTM, pModel.dblSideChipping_OffsetBtm);

	m_ctrlTreeView.EditBoxGetLong(DPW_SIDE_EDIT_CHIPPING_CARE_BASE_CNT, pModel.nChippingCareBaseCnt);

	m_ctrlTreeView.EditBoxGetLong(DPW_SIDE_EDIT_CHIPPING_CARE_CARE_CNT, pModel.m_lSideChippingCareCount);

	for (int nCheck = DPW_SIDE_CHECK_ALRAM; nCheck < DPW_SIDE_CHECK_MAX; nCheck++)
	{
		bCheck = false;
		m_ctrlTreeView.CheckBoxGetCheck(nCheck, bCheck);
		
		switch (nCheck)
		{
		case DPW_SIDE_CHECK_ALRAM:
		{
			pModel.lCheck_Side_Alram = (bool)bCheck;
			break;
		}
		case DPW_SIDE_CHECK_CARE_CNT_ALRAM:
		{
			pModel.lCheck_SideCareCnt_Alram = (bool)bCheck;
			break;
		}
		default:
		{
			int idx = nCheck - DPW_SIDE_CHECK_SKIP_POS_00;
			pModel.lSideGrindSkipPosition[idx] = (bool)bCheck;
			break;
		}
		}
	}

	theApp.GetEvtMain()->GetModelCtrl().SaveModelParam(pModel);

}

void CDlgPropertyWnd::UpdateSideParameter()
{
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();

	bool bCheck = false;

	m_ctrlTreeView.EditBoxSetLong(DPW_SIDE_EDIT_OUTER_GV, pModel.lSideOuterGv);
	m_ctrlTreeView.EditBoxSetLong(DPW_SIDE_EDIT_INNER_GV, pModel.lSideInnerGv);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_LIMIT_TOP_WIDTH, DF_DECIMAL, pModel.dblLimitSideTopWidth);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_LIMIT_TOP_WIDTH_LIMIT, DF_DECIMAL, pModel.dblLimitSideTopWidthLimit);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_LIMIT_GAP_WIDTH, DF_DECIMAL, pModel.dblLimitSideGapWidth);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_LIMIT_GAP_WIDTH_LIMIT, DF_DECIMAL, pModel.dblLimitSideGapWidthLimit);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_LIMIT_BTM_WIDTH, DF_DECIMAL, pModel.dblLimitSideBtmWidth);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_LIMIT_BTM_WIDTH_LIMIT, DF_DECIMAL, pModel.dblLimitSideBtmWidthLimit);

	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_X_CCUT, DF_DECIMAL, pModel.dblSideChipping_SizeX_Ccut);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_Y_CCUT, DF_DECIMAL, pModel.dblSideChipping_SizeY_Ccut);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_X_CARE_CCUT, DF_DECIMAL, pModel.dblSideChipping_SizeX_Care_Ccut);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_Y_CARE_CCUT, DF_DECIMAL, pModel.dblSideChipping_SizeY_Care_Ccut);
	m_ctrlTreeView.EditBoxSetLong(DPW_SIDE_EDIT_CHIPPING_GV_CCUT, pModel.lSideChippingGv_Ccut);

	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_X_RCUT, DF_DECIMAL, pModel.dblSideChipping_SizeX_Rcut);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_Y_RCUT, DF_DECIMAL, pModel.dblSideChipping_SizeY_Rcut);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_X_CARE_RCUT, DF_DECIMAL, pModel.dblSideChipping_SizeX_Care_Rcut);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_CHIPPING_SIZE_Y_CARE_RCUT, DF_DECIMAL, pModel.dblSideChipping_SizeY_Care_Rcut);
	m_ctrlTreeView.EditBoxSetLong(DPW_SIDE_EDIT_CHIPPING_GV_RCUT, pModel.lSideChippingGv_Ccut);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_CHIPPING_OFS_TOP, DF_DECIMAL, pModel.dblSideChipping_OffsetTop);
	m_ctrlTreeView.EditBoxSetDouble(DPW_SIDE_EDIT_CHIPPING_OFS_BTM, DF_DECIMAL, pModel.dblSideChipping_OffsetBtm);

	m_ctrlTreeView.EditBoxSetLong(DPW_SIDE_EDIT_CHIPPING_CARE_BASE_CNT, pModel.nChippingCareBaseCnt);

	m_ctrlTreeView.EditBoxSetLong(DPW_SIDE_EDIT_CHIPPING_CARE_CARE_CNT, pModel.m_lSideChippingCareCount);

	for (int nCheck = DPW_SIDE_CHECK_ALRAM; nCheck < DPW_SIDE_CHECK_MAX; nCheck++)
	{
		bCheck = false;

		switch (nCheck)
		{
		case DPW_SIDE_CHECK_ALRAM:
		{
			bCheck = (bool)pModel.lCheck_Side_Alram;
			break;
		}
		case DPW_SIDE_CHECK_CARE_CNT_ALRAM:
		{
			bCheck = (bool)pModel.lCheck_SideCareCnt_Alram;
			break;
		}
		default:
		{
			int idx = nCheck - DPW_SIDE_CHECK_SKIP_POS_00;
			bCheck = (bool)pModel.lSideGrindSkipPosition[idx];;
			break;
		}
		}
		m_ctrlTreeView.CheckBoxSetCheck(nCheck, bCheck);
	}
}

void CDlgPropertyWnd::SaveGrindParameter()
{
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();

	m_ctrlTreeView.EditBoxGetLong(DPW_GRIND_EDIT_GRIND_NG_LIMIT_LEFT, pModel.m_lGrindNgLimitLeft);
	m_ctrlTreeView.EditBoxGetLong(DPW_GRIND_EDIT_GRIND_NG_LIMIT_RIGHT, pModel.m_lGrindNgLimitRight);
	
	m_ctrlTreeView.EditBoxGetLong(DPW_GRIND_EDIT_GRIND_TOP_FIND_GV, pModel.m_lTopFindGlassGV);
	m_ctrlTreeView.EditBoxGetLong(DPW_GRIND_EDIT_GRIND_BTM_FIND_GV, pModel.m_lBtmFindGlassGV);

	theApp.GetEvtMain()->GetModelCtrl().SaveModelParam(pModel);

}

void CDlgPropertyWnd::UpdateGrindParameter()
{
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();

	m_ctrlTreeView.EditBoxSetLong(DPW_GRIND_EDIT_GRIND_NG_LIMIT_LEFT, pModel.m_lGrindNgLimitLeft);
	m_ctrlTreeView.EditBoxSetLong(DPW_GRIND_EDIT_GRIND_NG_LIMIT_RIGHT, pModel.m_lGrindNgLimitRight);

	m_ctrlTreeView.EditBoxSetLong(DPW_GRIND_EDIT_GRIND_TOP_FIND_GV, pModel.m_lTopFindGlassGV);
	m_ctrlTreeView.EditBoxSetLong(DPW_GRIND_EDIT_GRIND_BTM_FIND_GV, pModel.m_lBtmFindGlassGV);

}


#endif


void CDlgPropertyWnd::UpdateParameter()
{
	int nCam = GetObjectID();

	switch ((ELineCamSel)nCam)
	{
	case ELineCamSel::LEFT_VISION:
	{
		UpdateLeftCrackParameter();
		break;
	}
	case ELineCamSel::RIGHT_VISION:
	{
		UpdateRightCrackParameter();
		break;
	}
#ifndef DF_PG_SHORT
	case ELineCamSel::SIDE_VISION:
	{
		UpdateSideParameter();
		break;
	}
	case ELineCamSel::LINE_LEFT:
	case ELineCamSel::LINE_RIGHT:
	{
		UpdateGrindParameter();
		break;
	}
#endif
	default:
		break;
	}
}


BOOL CDlgPropertyWnd::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	DWORD		cmdID, notiMsg;
	long lCam = 0;

	cmdID = LOWORD(wParam);
	notiMsg = HIWORD(wParam);

	lCam = GetObjectID();

	if (notiMsg == BN_CLICKED)
	{
		switch (cmdID)
		{
		case BTN_SAVE:
		{
			switch ((ELineCamSel)lCam)
			{
			case ELineCamSel::LEFT_VISION:
			{
				SaveLeftCrackParameter();
				break;
			}
			case ELineCamSel::RIGHT_VISION:
			{
				SaveRightCrackParameter();
				break;
			}
#ifndef DF_PG_SHORT
			case ELineCamSel::SIDE_VISION:
			{
				SaveSideParameter();
				break;
			}
			case ELineCamSel::LINE_LEFT:
			case ELineCamSel::LINE_RIGHT:
			{
				SaveGrindParameter();
				break;
			}
#endif
			default:
				break;
			}
			break;
		}
		}
	}

	return CDialogEx::OnCommand(wParam, lParam);
}
