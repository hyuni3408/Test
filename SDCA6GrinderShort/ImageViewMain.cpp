#include "stdafx.h"
#include "ImageViewMain.h"


IMPLEMENT_DYNCREATE(CImageViewMain, CRavidImageView)


CImageViewMain::CImageViewMain()
{
}

CImageViewMain::~CImageViewMain()
{
}

void CImageViewMain::OnDraw(CDC * pDC)
{
	if(CRavidImageView::DoesImageExist())
	{
		CRavidLine<int> rlX;
		CRavidLine<int> rlY;

		CRavidImage *rvdImg;
		ptrdiff_t	nSizeX = 0;
		ptrdiff_t	nSizeY = 0;
		CCriticalSection	cs;

		//cs.Lock();
		rvdImg = GetImageInfo();
		nSizeX = rvdImg->GetSizeX();
		nSizeY = rvdImg->GetSizeY();

		rlX.SetLine(0, nSizeY / 2, nSizeX, nSizeY / 2);
		rlY.SetLine(nSizeX / 2, 0, nSizeX / 2, nSizeY);
		GetLayer(7)->DrawShape(rlX, LIGHTRED, 1, NULL, ERavidImageViewPenStyle_SOLID);
		GetLayer(7)->DrawShape(rlY, LIGHTRED, 1, NULL, ERavidImageViewPenStyle_SOLID);
		//cs.Unlock();
	}
	__super::OnDraw(pDC);
}



//BEGIN_MESSAGE_MAP(CImageView_Main, CRavidImageView)
BEGIN_MESSAGE_MAP(CImageViewMain, CRavidImageView)
	ON_WM_TIMER()
	ON_WM_DESTROY()
END_MESSAGE_MAP()


void CImageViewMain::OnTimer(UINT_PTR nIDEvent)
{
	CRavidImageView::OnTimer(nIDEvent);
}


void CImageViewMain::OnDestroy()
{
	CRavidImageView::OnDestroy();
}


void CImageViewMain::OnInitialUpdate()
{
	CRavidImageView::OnInitialUpdate();
}
