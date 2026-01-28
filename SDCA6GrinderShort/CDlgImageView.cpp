#include "stdafx.h"
#include "SDCA6GrinderShort.h"
#include "CDlgImageView.h"


// CDlgLiveWnd 대화 상자

IMPLEMENT_DYNCREATE(CDlgImageView, CRavidDlgImageView)

CDlgImageView::CDlgImageView(CWnd* pParent /*=nullptr*/)
	: CRavidDlgImageView(pParent)
{
	int nChekc = 0;
}

CDlgImageView::~CDlgImageView()
{

}

void CDlgImageView::DoDataExchange(CDataExchange* pDX)
{
	CRavidDlgImageView::DoDataExchange(pDX);
}

void CDlgImageView::CloseDialogView()
{
	int nCehck = 0;
}

void CDlgImageView::OnClose()
{
	int nCehck  = GetObjectID();;

	CameraRunLive(nCehck, false);
	ChangeCameraLive(nCehck, false);

	theApp.GetEvtMain()->LineCam[(ELineCamSel)nCehck]->SetLive(false);

	/*if (GetObjectID() == 0)
		theApp.GetEvtMain()->LineCam[ELineCamSel::LEFT_VISION]->Stop();
	else if (GetObjectID() == 1)
		theApp.GetEvtMain()->LineCam[ELineCamSel::RIGHT_VISION]->Stop();*/
	
	CRavidDlgImageView::OnClose();
	//ShowWindow(HIDE_WINDOW);
}

void CDlgImageView::OnBnClickedClose()
{
	int nChekc = 0;
}


BEGIN_MESSAGE_MAP(CDlgImageView, CRavidDlgImageView)
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CDlgLiveWnd 메시지 처리기


BOOL CDlgImageView::OnInitDialog()
{
	CRavidDlgImageView::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	MoveWindow(0, 0, 1280 , 1024 / 3);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
