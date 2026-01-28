#include "stdafx.h"
#include "CImageLiveView.h"
#include "CDlgLiveTool.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CImageLiveView, CRavidImageView)

CImageLiveView::CImageLiveView()
{
	m_dlgLiveTool =nullptr;
}


CImageLiveView::~CImageLiveView()
{
	if(m_dlgLiveTool)
	{
		delete m_dlgLiveTool;
		m_dlgLiveTool = nullptr;
	}
}
#ifdef _DEBUG
void CImageLiveView::AssertValid() const
{
	CView::AssertValid();
}

void CImageLiveView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CRavidDoc* CImageLiveView::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CRavidDoc)));
	return (CRavidDoc*)m_pDocument;
}
#endif //_DEBUG
void CImageLiveView::OnInitialUpdate()
{
	__super::OnInitialUpdate();

	if(!m_dlgLiveTool)
		m_dlgLiveTool = new CDlgLiveTool;
	if(m_dlgLiveTool->GetSafeHwnd() == NULL)
		m_dlgLiveTool->Create(IDD_DIALOG_LIVE_TOOL, this);

	CRect crView, crCurrentDlg;
	
	m_dlgLiveTool->GetClientRect(crCurrentDlg);
	GetClientRect(crView);
	m_dlgLiveTool->ShowWindow(SW_SHOW);
	//m_dlgLiveTool->SetCamID(GetObjectID());
}


BEGIN_MESSAGE_MAP(CImageLiveView, CRavidImageView)
	ON_WM_SIZE()
// 	ON_WM_CREATE()
// 	ON_WM_DESTROY()
	
END_MESSAGE_MAP()

//
//void CImageLiveView::OnDraw(CDC * pDC)
//{
//	//if(CRavidImageView::DoesImageExist())
//	//{
//	//	CRavidLine<int> rlX;
//	//	CRavidLine<int> rlY;
//
//	//	rlX.SetLine(0, GetImageInfo()->GetSizeY() / 2, GetImageInfo()->GetSizeX(), GetImageInfo()->GetSizeY() / 2);
//	//	rlY.SetLine(GetImageInfo()->GetSizeX() / 2, 0, GetImageInfo()->GetSizeX() / 2, GetImageInfo()->GetSizeY());
//	//	//GetLayer(7)->DrawShape(rlX, LIGHTRED, 1, NULL, ERavidImageViewPenStyle_SOLID);
//	//	GetLayer(7)->DrawShape(rlY, LIGHTRED, 1, NULL, ERavidImageViewPenStyle_SOLID);
//	//}
//
//	__super::OnDraw(pDC);
//}

void CImageLiveView::OnSize(UINT nType, int cx, int cy)
{
	CRavidImageView::OnSize(nType, cx, cy);

	if(m_dlgLiveTool)
	{
		CRect crView, crCurrentDlgAction, crMainFrame;
		m_dlgLiveTool->GetClientRect(crCurrentDlgAction);

		GetClientRect(crView);

		m_crDlgLiveTool.SetRect(crView.right - crCurrentDlgAction.Width(), crView.bottom - crCurrentDlgAction.Height(), crView.right, crView.bottom);

		m_dlgLiveTool->SetWindowPos(nullptr, m_crDlgLiveTool.left, m_crDlgLiveTool.top - 23, m_crDlgLiveTool.Width(), m_crDlgLiveTool.Height(), SWP_NOSIZE);
	}
}

void CImageLiveView::OnDestroy()
{
	CRavidImageView::OnDestroy();
}
