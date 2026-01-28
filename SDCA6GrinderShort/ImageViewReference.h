#pragma once
#include "RavidFramework/RavidImageView.h"
#include "CustomException.h"

class CImageViewReference :
	public CRavidImageView
{
public:

	RavidUseDynamicCreation();
	DECLARE_DYNCREATE(CImageViewReference)

public:
	CImageViewReference();
	virtual ~CImageViewReference();

	virtual void OnDraw(CDC* pDC);											

	DECLARE_MESSAGE_MAP()

};

