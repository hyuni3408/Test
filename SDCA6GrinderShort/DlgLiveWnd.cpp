// DlgLiveWnd.cpp: 구현 파일
//

#include "stdafx.h"
#include "SDCA3GrinderShort.h"
//#include "afxdialogex.h"
#include "DlgLiveWnd.h"


// CDlgLiveWnd 대화 상자

IMPLEMENT_DYNCREATE(CDlgLiveWnd, CRavidDlgImageView)

CDlgLiveWnd::CDlgLiveWnd(CWnd* pParent /*=nullptr*/)
	: CRavidDlgImageView(pParent)
{

}

CDlgLiveWnd::~CDlgLiveWnd()
{

}

void CDlgLiveWnd::DoDataExchange(CDataExchange* pDX)
{
	CRavidDlgImageView::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgLiveWnd, CRavidDlgImageView)
	ON_WM_DESTROY()
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CDlgLiveWnd 메시지 처리기


BOOL CDlgLiveWnd::OnInitDialog()
{
	CRavidDlgImageView::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	MoveWindow(0, 0, 1280, 1024);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CDlgLiveWnd::OnDestroy()
{
	CRavidDlgImageView::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CDlgLiveWnd::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
//	if (CameraRunLive(m_lCamID, false) && ChangeCameraLive(m_lCamID, false))
	{
		int nCehck = GetObjectID();;

		if (GetObjectID() == (int)ELineCamSel::LEFT_VISION)
			theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->Stop();
		else if (GetObjectID() == (int)ELineCamSel::RIGHT_VISION)
			theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->Stop();


		CRavidDlgImageView::OnClose();
	}
}
