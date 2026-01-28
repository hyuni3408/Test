#include "stdafx.h"
#include "ImageViewReference.h"


IMPLEMENT_DYNCREATE(CImageViewReference, CRavidImageView)

CImageViewReference::CImageViewReference()
{
}

CImageViewReference::~CImageViewReference()
{
}

void CImageViewReference::OnDraw(CDC* pDC)
{
	DrawCanvas();
	DrawImage();
	DrawGrid();
	DrawPixelValue();
	DrawLayer();
	DrawStatus();
	
	CommitDraw(pDC);
}
BEGIN_MESSAGE_MAP(CImageViewReference, CRavidImageView)
	
END_MESSAGE_MAP()





