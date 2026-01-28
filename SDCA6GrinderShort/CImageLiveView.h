#pragma once
#include "CDlgLiveTool.h"

class CImageLiveView :
	public CRavidImageView
{

	RavidUseDynamicCreation();

public:
	CImageLiveView();
	~CImageLiveView();

	DECLARE_DYNCREATE(CImageLiveView)

	CRavidDoc* GetDocument() const;
	virtual void OnInitialUpdate(); // called first time after construct
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

	DECLARE_MESSAGE_MAP()

public:
	//void OnDraw(CDC* pDC);  // 이 뷰를 그리기 위해 재정의되었습니다.
	afx_msg void				OnSize(UINT nType, int cx, int cy);
	afx_msg void				OnDestroy();

	CRect m_crDlgLiveTool;
	CDlgLiveTool  *m_dlgLiveTool;

};

