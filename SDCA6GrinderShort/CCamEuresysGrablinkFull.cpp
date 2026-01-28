#include "stdafx.h"
#include "CCamEuresysGrablinkFull.h"


CCamEuresysGrablinkFull::CCamEuresysGrablinkFull()
{
	m_ECamSel = ELineCamSel::NONE;
	m_pGrabBuffer = NULL;
	m_pGrabBuffer = new CRavidImage;
	m_pLiveBuffer = NULL;
	m_pLiveBuffer = new CRavidImage;
	m_bWaitingSingleGrab = false;
	m_bIsGrabbing = false;
	m_nFrameCount = 0;
	m_nShotCount = -1;
	m_pDev = nullptr;

	
}

//Device No를 가지고 초기화 할 수 있도록 생성자 추가.
CCamEuresysGrablinkFull::CCamEuresysGrablinkFull( ELineCamSel Cam)
{

	m_ECamSel = Cam;
	m_pGrabBuffer = NULL;
	m_pGrabBuffer = new CRavidImage;
	m_pLiveBuffer = NULL;
	m_pLiveBuffer = new CRavidImage;
	m_bWaitingSingleGrab = false;
	m_bIsGrabbing = false;
	m_nFrameCount = 0;

	//m_pGrabBuffer->CreateImageBuffer(LINE_IMAGESIZE_X, LINE_IMAGESIZE_Y, 255, CRavidImage::EValueFormat_1C_U8);
	CreateGrabBuffer(m_pGrabBuffer);
	CreateLiveBuffer(m_pLiveBuffer);

}


CCamEuresysGrablinkFull::CCamEuresysGrablinkFull(CDeviceEuresysGrablinkFull* pDev, ELineCamSel Cam)
{
	m_pDev = pDev;
	m_ECamSel = Cam;
	m_pGrabBuffer = NULL;
	m_pGrabBuffer = new CRavidImage;
	m_pLiveBuffer = NULL;
	m_pLiveBuffer = new CRavidImage;
	m_bWaitingSingleGrab = false;
	m_bIsGrabbing = false;
	m_nFrameCount = 0;

	//m_pGrabBuffer->CreateImageBuffer(LINE_IMAGESIZE_X, LINE_IMAGESIZE_Y, 255, CRavidImage::EValueFormat_1C_U8);
	CreateGrabBuffer(m_pGrabBuffer);
	CreateLiveBuffer(m_pLiveBuffer);

	//m_pCamEventHandler = nullptr;
}

CCamEuresysGrablinkFull::~CCamEuresysGrablinkFull()
{
	if(m_pGrabBuffer != nullptr)
	{
		delete m_pGrabBuffer;
		m_pGrabBuffer = nullptr;
	}

	if (m_pLiveBuffer != nullptr)
	{
		delete m_pLiveBuffer;
		m_pLiveBuffer = nullptr;

	}

}

bool CCamEuresysGrablinkFull::Open()
{
	bool bReturn = false;

	m_cs.Lock();

	do
	{
		CImageViewCustom* pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), (long)m_ECamSel));

		if (pImgView == nullptr)
			return false;

		if(m_pDev != NULL && m_pDev->Initialize() == EDeviceInitializeResult_OK)
		{
			bReturn = true;
		}

		int nSizeX = -1;
		int nPageLength = -1;

		m_pDev->GetPageLength_Ln(&nPageLength);	// Line scan 한 컷 길이
		m_nShotCount = (IMAGE_SIZE_Y / nPageLength);

		pImgView->SetImageInfo(m_pGrabBuffer);
 		pImgView->Invalidate();

		pImgView->m_dlgImageView->GetActiveView()->SetImageInfo(m_pLiveBuffer);

		m_nFrameCount = 0;

	}
	while(false);

	m_cs.Unlock();

	return bReturn;

}

bool CCamEuresysGrablinkFull::IsOpened()
{
	bool bReturn = false;

	m_cs.Lock();
	do
	{
		if(m_pDev == nullptr)
			break;
	
		bReturn = m_pDev->IsInitialized();
	}
	while(false);

	m_cs.Unlock();

	return bReturn;
}

void CCamEuresysGrablinkFull::Close()
{
	m_cs.Lock();

	if(m_pDev == nullptr || !m_bIsGrabbing)
		return;

	if(m_pDev->IsInitialized())
	{
		m_pDev->Terminate();

		if(m_pGrabBuffer != NULL)
		{
			delete m_pGrabBuffer;
			m_pGrabBuffer = NULL;
		}
	}
	if (m_pLiveBuffer != NULL)
	{
		delete m_pLiveBuffer;
		m_pLiveBuffer = NULL;
	}

	m_bIsGrabbing = false;
	m_nFrameCount = 0;
	m_cs.Unlock();
}

void CCamEuresysGrablinkFull::Stop()
{
	m_cs.Lock();

	if(m_pDev != NULL && m_pDev->IsInitialized())
	{
		m_pDev->Stop();
	}

	int nParam = 0;

	if (m_pDev->GetSeqLength_Fr(&nParam) != EEuresysGetFunction_OK)
		return;

	if (nParam != IMAGE_SIZE_Y)
	{
		if (m_pDev->SetSeqLength_Fr(IMAGE_SIZE_Y) != EEuresysSetFunction_OK)
			return;
	}

	//No Stop Sequence
	//if (m_pDev->Live() == EDeviceLiveResult_OK)

	EDeviceGrablinkAcquisitionMode pParam;
	m_pDev->GetAcquisitionMode(&pParam);
	if (pParam != EDeviceGrablinkAcquisitionMode_LONGPAGE)
	{
		m_pDev->SetAcquisitionMode(EDeviceGrablinkAcquisitionMode_LONGPAGE);

	}
	m_bIsLive = false;
	m_bIsGrabbing = false;

	m_cs.Unlock();
}

void CCamEuresysGrablinkFull::Live()
{
	bool bReturn = false;

	m_cs.Lock();

	do
	{
		if (m_pDev == nullptr)
			break;


		if (m_pDev->Stop() != EDeviceStopResult_OK)
			break;

		int nParam = 0;


		/*if (m_pDev->GetSeqLength_Fr(&nParam) != EEuresysGetFunction_OK)
			break;

		if (nParam != -1)
		{
			if (m_pDev->SetSeqLength_Fr(-1) != EEuresysSetFunction_OK)
				break;
		}*/


		if (m_pDev->GetPageLength_Ln(&nParam) != EEuresysGetFunction_OK)
			break;

		if (nParam != LIVE_SIZE_Y)
		{
			if (m_pDev->SetPageLength_Ln(LIVE_SIZE_Y) != EEuresysSetFunction_OK)
				break;
		}


		EDeviceGrablinkLineRateMode pParam;

		if (m_pDev->GetLineRateMode(&pParam) != EEuresysGetFunction_OK)
			break;

		if (pParam != EDeviceGrablinkLineRateMode_PERIOD)
		{
			if (m_pDev->SetLineRateMode(EDeviceGrablinkLineRateMode_PERIOD) != EEuresysSetFunction_OK)
				break;
		}

		EDeviceGrablinkAcquisitionMode ppParam;


		m_pDev->GetAcquisitionMode(&ppParam);
		if (ppParam != EDeviceGrablinkAcquisitionMode_WEB)
		{
			m_pDev->SetAcquisitionMode(EDeviceGrablinkAcquisitionMode_WEB);
		}




		if (m_pDev->Grab() == EDeviceLiveResult_OK)
		{
			m_bIsLive = true;
			m_bIsGrabbing = false;
			bReturn = true;
		}

	} while (false);

	m_cs.Unlock();

	return;

}

bool CCamEuresysGrablinkFull::SingleGrab()
{

	bool bReturn = false;

	m_cs.Lock();

	do
	{
		m_bIsGrabbing = false;
		m_bWaitingSingleGrab = false;

		if(m_pDev == nullptr)
			break;


		if(m_pDev->Stop() != EDeviceStopResult_OK)
			break;

		int nParam = 0;
		if(m_pDev->GetSeqLength_Fr(&nParam) != EEuresysGetFunction_OK)
			break;

		if(nParam != -1)
		{
			if(m_pDev->SetSeqLength_Fr(-1) != EEuresysSetFunction_OK)
				break;
		}

		if(m_pDev->Grab() == EDeviceGrabResult_OK)
		{
			m_bIsGrabbing = true;
			bReturn = true;
		}

		//////////////////////////////////////
		//?????? 1 Second Wait and Auto Pause : Single Grab
		DWORD dwStartTime = (DWORD)::GetTickCount64();
		while(m_bWaitingSingleGrab == false)
		{
			DWORD dwElapsedTime = (DWORD)::GetTickCount64() - dwStartTime;

			if(dwElapsedTime > 1000)
				break;

			::Sleep(1);
		}

		bReturn = (m_bWaitingSingleGrab == false);

		m_pDev->Stop();

		m_bIsGrabbing = false;
		//////////////////////////////////////

	}
	while(false);

	return bReturn;
}

bool CCamEuresysGrablinkFull::ContinuousGrab()
{
	bool bReturn = false;

	m_cs.Lock();

	do
	{
		if(m_pDev == nullptr)
			break;

		if (IsGrabbing() == true)
		{
			if (m_pDev->Stop() != EDeviceStopResult_OK)
				break;

		}

		int nParam = 0;
		if(m_pDev->GetSeqLength_Fr(&nParam) != EEuresysGetFunction_OK)
			break;

		if(nParam != -1)
		{
			if(m_pDev->SetSeqLength_Fr(-1) != EEuresysSetFunction_OK)
				break;
		}

		//No Stop Sequence
		//if (m_pDev->Live() == EDeviceLiveResult_OK)
		CImageViewCustom* pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), (long)m_ECamSel));

		pImgView->SetImageInfo(m_pGrabBuffer);
		pImgView->Invalidate();

		if(m_pDev->Grab() == EDeviceLiveResult_OK)
		{
			m_bIsGrabbing = true;
			bReturn = true;
		}

	}
	while(false);

	m_cs.Unlock();

	return bReturn;
}

bool CCamEuresysGrablinkFull::IsGrabbing()
{
	return false;
}

void CCamEuresysGrablinkFull::SetExposure(int val)
{
	m_cs.Lock();

	if(m_pDev == nullptr)
		return;

	if(m_pDev->IsInitialized() == true)
	{
		m_pDev->SetExpose_us(val);
	}

	m_cs.Unlock();
}

int CCamEuresysGrablinkFull::GetExposure()
{
	int ret = GetExposureMin();

	m_cs.Lock();

	if(m_pDev == nullptr)
		return ret;

	if(m_pDev->IsInitialized() == true)
	{
		int nParam = 0;
		if(m_pDev->GetExpose_us(&nParam) == EEuresysGetFunction_OK)
			ret = (int)(nParam + 0.1);
	}

	m_cs.Unlock();

	return ret;
}

int CCamEuresysGrablinkFull::GetWidth()
{
	int ret = 0;
	m_cs.Lock();
	if(m_pDev != NULL && m_pDev->IsInitialized() == true)
	{
		int nParam = 0;
		if(m_pDev->GetHactive_Px(&nParam) == EEuresysGetFunction_OK)
			ret = nParam;
	}
	m_cs.Unlock();

	return ret;
}

int CCamEuresysGrablinkFull::GetHeight()
{
	int ret = 0;
	m_cs.Lock();
	if(m_pDev != NULL && m_pDev->IsInitialized() == true)
	{
		int nParam = 0;
		if(m_pDev->GetVactive_Ln(&nParam) == EEuresysGetFunction_OK)
			ret = nParam;
	}
	m_cs.Unlock();

	return ret;
}

bool CCamEuresysGrablinkFull::ResetFrameCount()
{
	m_cs.Lock();
	m_nFrameCount = 0;
	m_cs.Unlock();

	return true;
}

__int64 CCamEuresysGrablinkFull::GetFrameCount()
{
	__int64 ret = 0;
	m_cs.Lock();
	ret = m_nFrameCount;
	m_cs.Unlock();

	return ret;
}

Ravid::Algorithms::CRavidImage * CCamEuresysGrablinkFull::CloneGrabBuffer()
{
	CRavidImage* pRet = NULL;
	m_cs.Lock();

	if(m_pGrabBuffer != NULL)
		pRet = new CRavidImage(m_pGrabBuffer);
	if (m_pLiveBuffer != NULL)
		pRet = new CRavidImage(m_pLiveBuffer);

	m_cs.Unlock();

	return pRet;
}

void CCamEuresysGrablinkFull::CreateGrabBuffer(Ravid::Algorithms::CRavidImage* buffer)
{
	if(buffer != nullptr)
		m_pGrabBuffer->CreateImageBuffer(CAM_SIZE_X, IMAGE_SIZE_Y, 255, CRavidImage::EValueFormat_1C_U8);
}

void CCamEuresysGrablinkFull::ClearGrabBuffer()
{
	m_cs.Lock();

	if(m_pGrabBuffer != NULL)
		memset(m_pGrabBuffer->GetBuffer(), 255, m_pGrabBuffer->GetImageSizeByte());

	if (m_pLiveBuffer != NULL)
		memset(m_pLiveBuffer->GetBuffer(), 255, m_pLiveBuffer->GetImageSizeByte());


	m_cs.Unlock();
}

void CCamEuresysGrablinkFull::CreateLiveBuffer(Ravid::Algorithms::CRavidImage* buffer)
{
	if (buffer != nullptr)
		buffer->CreateImageBuffer(CAM_SIZE_X, LIVE_SIZE_Y, 255, CRavidImage::EValueFormat_1C_U8);
}

void CCamEuresysGrablinkFull::ClearLiveBuffer()
{
	m_cs.Lock();

	if (m_pLiveBuffer != NULL)
		memset(m_pLiveBuffer->GetBuffer(), 255, m_pLiveBuffer->GetImageSizeByte());

	m_cs.Unlock();
}

void CCamEuresysGrablinkFull::OnAcquisition(_In_ Ravid::Algorithms::CRavidImage* pImgInfo, _In_ int nChannel, _In_opt_ Ravid::Framework::CRavidImageView* pView /*= nullptr*/, _In_opt_ Ravid::Device::CDeviceBase* pDevice /*= nullptr*/)
{
	if(m_pDev != pDevice)
		return;

		CImageViewCustom* pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), (long)m_ECamSel));
		if (m_pGrabBuffer == NULL)
		{
			m_pGrabBuffer = new CRavidImage(pImgInfo);
			CreateGrabBuffer(m_pGrabBuffer);
			pImgView->SetImageInfo(m_pGrabBuffer);

		}

		if (m_pLiveBuffer == NULL)
		{
			m_pLiveBuffer = new CRavidImage(pImgInfo);
			CreateLiveBuffer(m_pLiveBuffer);
			pImgView->SetImageInfo(m_pLiveBuffer);
		}


		if(!m_bIsLive)
		{

			if (m_nFrameCount == 0)
			{
				ClearGrabBuffer();
				pImgView->GetLayer(0)->Clear();
			}
			//나중에 예외처리.....
			CString strTest;
			int nPageLength = 0;
			m_pDev->GetPageLength_Ln(&nPageLength);
			int nShotBufSize = (int)(pImgInfo->GetSizeX() * nPageLength);
			if (m_nFrameCount >= m_nShotCount)
			{
				m_nFrameCount = 0;
				Stop();
				CLogManager::Write(0, _T("FullBoard Camera Stop Success"));
				return;
			}

			m_pGrabBuffer->Lock();
			memcpy(m_pGrabBuffer->GetBuffer() + (nShotBufSize * m_nFrameCount), pImgInfo->GetBuffer(), nShotBufSize);
			m_pGrabBuffer->Unlock();
			theApp.GetEvtMain()->GetCrackInspector()->SetInspect(pImgInfo, (int)m_ECamSel,(int)m_nFrameCount);
			DBGPRINT(_T("Grab Cnt : %d\r\n"), m_nFrameCount);
			//CLogManager::Write(0, _T("Grab Cnt : %d"), m_nFrameCount);
			m_nFrameCount++;
		}
		else
		{
			m_pLiveBuffer->Lock();
			memcpy(m_pLiveBuffer->GetBuffer(), pImgInfo->GetBuffer(), m_pLiveBuffer->GetSizeX() * m_pLiveBuffer->GetSizeY());
			m_pLiveBuffer->Unlock();

			pImgView->m_dlgImageView->Invalidate();
		}
		pImgView->Invalidate();
}

bool CameraRunLive(long lCamID, bool bLive)
{
	CDeviceEuresysGrablinkFull* pCamDev = NULL;
	bool bRet = false;

	do 
	{
		pCamDev = dynamic_cast<CDeviceEuresysGrablinkFull*> (CDeviceManager::GetDeviceByObjectID(typeid(CDeviceEuresysGrablinkFull), lCamID));
		if (pCamDev == NULL)
		{
			CString strT;
			break;;
		}

		if (bLive == true)
		{
			if (pCamDev->Grab() != EDeviceLiveResult_OK)
			{
				break;
			}
		}
		else
			pCamDev->Stop();
		theApp.GetEvtMain()->LineCam[(ELineCamSel)lCamID]->SetLive(bLive);
		theApp.GetEvtMain()->m_Light.SetLightAllON(bLive);
		bRet = true;

	} while (false);

	return bRet;
}

bool ChangeCameraLive(long lCamID, bool bLive)
{
	CDeviceEuresysGrablinkFull* pCamDev = NULL;
	EDeviceGrablinkAcquisitionMode eMode;
	EDeviceGrablinkLineRateMode	eRate;
	int nLeng = 0;
	bool bRet = false;

	do
	{
		pCamDev = dynamic_cast<CDeviceEuresysGrablinkFull*> (CDeviceManager::GetDeviceByObjectID(typeid(CDeviceEuresysGrablinkFull), lCamID));
		if (pCamDev == NULL)
		{
			CString strT;
			break;;
		}

		if (bLive == true)
		{
			pCamDev->SetAcquisitionMode(EDeviceGrablinkAcquisitionMode::EDeviceGrablinkAcquisitionMode_WEB);
			pCamDev->SetPageLength_Ln(LIVE_SIZE_Y);
			pCamDev->SetLineRateMode(EDeviceGrablinkLineRateMode::EDeviceGrablinkLineRateMode_PERIOD);

			pCamDev->GetAcquisitionMode(&eMode);
			pCamDev->GetPageLength_Ln(&nLeng);
			pCamDev->GetLineRateMode(&eRate);

			if (eMode == EDeviceGrablinkAcquisitionMode::EDeviceGrablinkAcquisitionMode_WEB)
				DBGPRINT(_T("OK AcquisitionMode Change\r\n"));
			else
			{
				DBGPRINT(_T("Not AcquisitionMode Change\r\n"));
				break;
			}

			if (nLeng == LIVE_SIZE_Y)
				DBGPRINT(_T("OK PageLength_Ln Change\r\n"));
			else
			{
				DBGPRINT(_T("Not PageLength_Ln Change\r\n"));
				break;
			}

			if (eRate == EDeviceGrablinkLineRateMode::EDeviceGrablinkLineRateMode_PERIOD)
				DBGPRINT(_T("OK LineRateMode Change\r\n"));
			else
			{
				DBGPRINT(_T("Not LineRateMode Change\r\n"));
				break;
			}
			bRet = true;
		}
		else
		{
			pCamDev->SetAcquisitionMode(EDeviceGrablinkAcquisitionMode::EDeviceGrablinkAcquisitionMode_LONGPAGE);
			pCamDev->SetPageLength_Ln(INSP_SIZE_Y);
			pCamDev->SetLineRateMode(EDeviceGrablinkLineRateMode::EDeviceGrablinkLineRateMode_PULSE);

			pCamDev->GetAcquisitionMode(&eMode);
			pCamDev->GetPageLength_Ln(&nLeng);
			pCamDev->GetLineRateMode(&eRate);

			if (eMode == EDeviceGrablinkAcquisitionMode::EDeviceGrablinkAcquisitionMode_LONGPAGE)
				DBGPRINT(_T("OK AcquisitionMode Change\r\n"));
			else
			{
				DBGPRINT(_T("Not AcquisitionMode Change\r\n"));
				break;
			}

			if (nLeng == IMAGE_SIZE_Y)
				DBGPRINT(_T("OK PageLength_Ln Change\r\n"));
			else
			{
				DBGPRINT(_T("Not PageLength_Ln Change\r\n"));
				break;
			}

			if (eRate == EDeviceGrablinkLineRateMode::EDeviceGrablinkLineRateMode_PULSE)
				DBGPRINT(_T("OK LineRateMode Change\r\n"));
			else
			{
				DBGPRINT(_T("Not LineRateMode Change\r\n"));
				break;
			}
			bRet = true;
		}
	} while (false);

	return bRet;
}
