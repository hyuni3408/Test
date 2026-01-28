#pragma once
#include "CDlgEasyTool.h"
//#include "DlgLiveWnd.h"
#include "CImageViewCustom_Extern.h"

class CImageViewCustom :
	public CRavidImageView
{

	RavidUseDynamicCreation();

public:
	CImageViewCustom();
	~CImageViewCustom();

	DECLARE_DYNCREATE(CImageViewCustom)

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
	void OnDraw(CDC* pDC);  // 이 뷰를 그리기 위해 재정의되었습니다.
	afx_msg void				OnSize(UINT nType, int cx, int cy);
	afx_msg void				OnDestroy();
	afx_msg LRESULT OnLive(WPARAM wParam = 0, LPARAM lParam = 0);
	int m_nObjectID = 0;

	CRect m_crDlgEasyTool;
	CDlgEasyTool  *m_dlgEasyTool;
	CDlgImageView *m_dlgImageView;

	bool m_bDrawCheck  = false;

public:
	virtual bool	OnImageOpen();
	virtual bool	Open(_In_opt_ LPCTSTR lpszFileName = nullptr);

	bool LoadSplitImage(OUT CRavidImage* pImg, IN const int& nObjID, IN const CString& strFilePath);

};

