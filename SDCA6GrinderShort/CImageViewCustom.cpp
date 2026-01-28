#include "stdafx.h"
#include "CImageViewCustom.h"
#include "CDlgEasyTool.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CImageViewCustom, CRavidImageView)

CImageViewCustom::CImageViewCustom()
{
	m_dlgEasyTool =nullptr;
	m_dlgImageView = nullptr;
}


CImageViewCustom::~CImageViewCustom()
{
	if(m_dlgEasyTool)
	{
		delete m_dlgEasyTool;
		m_dlgEasyTool = nullptr;
	}

	if (m_dlgImageView)
	{
		delete m_dlgImageView;
		m_dlgImageView = nullptr;
	}
}
#ifdef _DEBUG
void CImageViewCustom::AssertValid() const
{
	CView::AssertValid();
}

void CImageViewCustom::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CRavidDoc* CImageViewCustom::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CRavidDoc)));
	return (CRavidDoc*)m_pDocument;
}
#endif //_DEBUG
void CImageViewCustom::OnInitialUpdate()
{
	__super::OnInitialUpdate();

	if(!m_dlgEasyTool)
		m_dlgEasyTool = new CDlgEasyTool(this);
	if(m_dlgEasyTool->GetSafeHwnd() == NULL)
		m_dlgEasyTool->Create(IDD_DIALOG_EASY_TOOL, this);

	CRect crView, crCurrentDlg;
	
	m_dlgEasyTool->GetClientRect(crCurrentDlg);
	GetClientRect(crView);
	m_dlgEasyTool->ShowWindow(SW_SHOW);

	if (!m_dlgImageView)
	{
		m_dlgImageView = new CDlgImageView;
		m_dlgImageView->Create(WS_POPUP, this);
		//m_dlgImageView->EnableToolBar(false);
		m_dlgImageView->SetTitle(_T("Live"));
		m_dlgImageView->SetObjectID(GetObjectID());

		m_dlgImageView->ShowWindow(SW_HIDE);

		//m_dlgImageView->GetActiveView()->SetImageInfo();
	}
}


BEGIN_MESSAGE_MAP(CImageViewCustom, CRavidImageView)
	ON_WM_SIZE()
// 	ON_WM_CREATE()
// 	ON_WM_DESTROY()
ON_MESSAGE(UM_EASYTOOL_CAMERA, OnLive)

END_MESSAGE_MAP()


void CImageViewCustom::OnDraw(CDC * pDC)
{
	if(CRavidImageView::DoesImageExist())
	{
		CRavidLine<int> rlX;
		CRavidLine<int> rlY;

		rlX.SetLine(0, GetImageInfo()->GetSizeY() / 2, GetImageInfo()->GetSizeX(), GetImageInfo()->GetSizeY() / 2);
		rlY.SetLine(GetImageInfo()->GetSizeX() / 2, 0, GetImageInfo()->GetSizeX() / 2, GetImageInfo()->GetSizeY());
		//GetLayer(7)->DrawShape(rlX, LIGHTRED, 1, NULL, ERavidImageViewPenStyle_SOLID);
		GetLayer(7)->DrawShape(rlY, LIGHTRED, 1, NULL, ERavidImageViewPenStyle_SOLID);
	}

	__super::OnDraw(pDC);
}

void CImageViewCustom::OnSize(UINT nType, int cx, int cy)
{
	CRavidImageView::OnSize(nType, cx, cy);

	if(m_dlgEasyTool)
	{
		CRect crView, crCurrentDlgAction, crMainFrame;
		m_dlgEasyTool->GetClientRect(crCurrentDlgAction);

		GetClientRect(crView);

		//m_crDlgEasyTool.SetRect(crView.right - crCurrentDlgAction.Width(), crView.bottom - crCurrentDlgAction.Height(), crView.right, crView.bottom);
		m_crDlgEasyTool.SetRect(
			crView.left + 3,
			crView.bottom - crCurrentDlgAction.Height(),
			crCurrentDlgAction.Width() + 3,
			crView.bottom);

		m_dlgEasyTool->SetWindowPos(nullptr, m_crDlgEasyTool.left, m_crDlgEasyTool.top - 23, m_crDlgEasyTool.Width(), m_crDlgEasyTool.Height(), SWP_NOSIZE);
	}
}

void CImageViewCustom::OnDestroy()
{
	CRavidImageView::OnDestroy();
}

LRESULT CImageViewCustom::OnLive(WPARAM wParam, LPARAM lParam)
{
	int nObjectID = GetObjectID();

	if (nObjectID == (int)ELineCamSel::LEFT_VISION)
		m_dlgImageView->SetTitle(_T("Left Camera Live"));
	else
		m_dlgImageView->SetTitle(_T("Right Camera Live"));

	m_dlgImageView->CenterWindow();
	m_dlgImageView->ShowWindow(SW_SHOW);


	ChangeCameraLive(nObjectID, true);
	CameraRunLive(nObjectID, true);
	/*if (GetObjectID() == 0)
	{
		theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->Live();
	}
	else if (GetObjectID() == 1)
	{
		theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->Live();
	}*/

	return LRESULT();
}

bool CImageViewCustom::OnImageOpen()
{
	bool bReturn = false;

	do
	{
		CEventHandlerManager::BroadcastOnToolbarEventRavidImageView(this, ERavidToolBarEventImageView_ImageOpen);

		if (!CUIManager::IsVisibleImageProcessingTool())
		{
			bReturn = Open();
		}
		else
		{
			CRavidImageProcessingTool* pRIPT = CUIManager::GetImageProcessingTool();
			if (!pRIPT)
				break;

			//bReturn = pRIPT->LoadImage(this);
		}
	} while (false);

	return bReturn;
}

bool CImageViewCustom::Open(LPCTSTR lpszFileName)
{
	bool bReturn = false;
	int nObjID = 0;
	CString strFileName = _T("");
	CString strMergeFilePath = _T("");
	Lock();

	do
	{
		nObjID = this->GetObjectID();
		if (!RANGE_IN(nObjID, (long)ELineCamSel::RIGHT_VISION, (long)ELineCamSel::LEFT_VISION))
			break;

		if (lpszFileName && _tcslen(lpszFileName))
			strFileName = lpszFileName;
		else
		{
			TCHAR szDefExt[] = _T("*.bmp;*.jpg;*.jpeg;*.gif;*.tif;*.tiff;*.png");
			TCHAR szFilter[] = _T("All Supporting Files (*.bmp;*.jpg;*.jpeg;*.gif;*.tif;*.tiff;*.png)|*.bmp;*.jpg;*.jpeg;*.gif;*.tif;*.tiff;*.png|Bitmap Files (*.bmp)|*.bmp|JPEG Files (*.jpg;*.jpeg)|*.jpg;*.jpeg|Gif Files (*.gif)|*.gif|Tiff Files (*.tif;*.tiff)|*.tif;*.tiff|PNG Files (*.png)|*.png|All Files (*.*)|*.*||");

			CRavidFileDialogEx fileDlg(true, szDefExt, NULL, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_ENABLESIZING, szFilter, this);

			if (fileDlg.DoModal() == IDOK)
				strFileName = fileDlg.GetPathName();
		}

		if (strFileName.IsEmpty())
			break;

		if(RANGE_IN(nObjID, (long)ELineCamSel::RIGHT_VISION, (long)ELineCamSel::LEFT_VISION))
		{
			if(LoadSplitImage(GetImageInfo(), nObjID, strFileName) == false) 
			{
				if (GetImageInfo()->Load(strFileName))
					break;
			}
		}
		else
		{
			if (GetImageInfo()->Load(strFileName))
				break;
		}

		ZoomFit();

		GetLayer(0)->Clear();
		GetLayer(1)->Clear();
		GetLayer(2)->Clear();
		GetLayer(5)->Clear();
		GetLayer(6)->Clear();

		bReturn = m_bIsOpen = true;
	} while (false);

	Unlock();

	Invalidate(false);

	return bReturn;
}

bool CImageViewCustom::LoadSplitImage(OUT CRavidImage* pImg, IN const int& nObjID, IN const CString& strFilePath)
{
	bool bRet = false;
	CString strFullPath = _T("");
	CString strImgPath = _T("");
	int nStart = 0;
	CStringArray	strArray;
	CString strTmp = _T("");
	int nSize = 0;

	do
	{
		strFullPath = strFilePath;

		do
		{
			strTmp = strFullPath.Tokenize(_T("\\"), nStart);
			//if(nStart > 0)
			if(strTmp != _T(""))
			{
				strArray.Add(strTmp);
			}
			else
				break;


		} while (nStart > 0);
		nSize = (int)strArray.GetSize();

		strArray.RemoveAt(nSize - 1);

		for (int i = 0; i < nSize - 1; i++)
		{
			strTmp = strArray.GetAt(i);
			strImgPath += strTmp;
			strImgPath += _T("\\");

		}

		bRet = theApp.GetEvtMain()->LoadMergeImage(pImg, nObjID, strImgPath);
	} while (false);

	return bRet;
}