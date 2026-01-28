#pragma once
#include "RavidFramework/RavidImageView.h"
#include "stdafx.h"

class CImageViewMain : public Ravid::Framework::CRavidImageView
 {

	RavidUseDynamicCreation();
	DECLARE_DYNCREATE(CImageViewMain)

	enum eTime
	{
		eTime_ImgRenew = 100,


	};

public:

	CImageViewMain();
	~CImageViewMain();


	virtual void OnDraw(CDC* pDC);

	DECLARE_MESSAGE_MAP()
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();
	virtual void OnInitialUpdate();
};

