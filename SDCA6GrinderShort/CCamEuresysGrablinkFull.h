#pragma once

extern bool ChangeCameraLive(long lCamID, bool bLive);
extern bool CameraRunLive(long lCamID, bool bLive);
class CCamEuresysGrablinkFull : public CEventHandlerBase
{
public:
	CCamEuresysGrablinkFull();
	//////////////////////////////////////////////////////////////////////////
	CCamEuresysGrablinkFull(ELineCamSel Cam);
	CCamEuresysGrablinkFull(CDeviceEuresysGrablinkFull* pDev, ELineCamSel Cam);
	virtual ~CCamEuresysGrablinkFull();


	virtual bool Open();
	virtual bool IsOpened();
	virtual void Close();
	virtual void Stop();
	virtual void Live();

	virtual bool SingleGrab();
	virtual bool ContinuousGrab();
	virtual bool IsGrabbing();

	virtual int GetExposureMin(){ return 20; }
	virtual int GetExposureMax(){ return 100000; }

	virtual int GetWidth();
	virtual int GetHeight();

	virtual bool ResetFrameCount();
	virtual __int64 GetFrameCount();

	virtual Ravid::Algorithms::CRavidImage* CloneGrabBuffer();
	virtual void ClearGrabBuffer();
	virtual void CreateGrabBuffer(Ravid::Algorithms::CRavidImage* buffer);
	
	virtual void ClearLiveBuffer();
	virtual void CreateLiveBuffer(Ravid::Algorithms::CRavidImage* buffer);

	virtual void SetExposure(int val);
	virtual int GetExposure();


	virtual int GetShotCount(){ return (int)m_nFrameCount;};
	virtual void SetShotCount(int nCount) {m_nFrameCount = nCount; };

	virtual int GetTotalShotCount(){ return (int)m_nShotCount;};
	virtual int GetPage_Ln() 
	{
		int nLenght =0;
		m_pDev->GetPageLength_Ln(&nLenght);

		return nLenght;
	};


	virtual bool GetGrabbing() {return m_bIsGrabbing;};

	virtual void SetLive(bool bLive) { m_bIsLive = bLive; }
	virtual bool GetLive() { return m_bIsLive; }

private:
	virtual void OnAcquisition(_In_ Ravid::Algorithms::CRavidImage* pImgInfo, _In_ int nChannel, _In_opt_ Ravid::Framework::CRavidImageView* pView = nullptr, _In_opt_ Ravid::Device::CDeviceBase* pDevice = nullptr);

	CCriticalSection m_cs;
	ELineCamSel m_ECamSel;
	CDeviceEuresysGrablinkFull* m_pDev;
	CRavidImage* m_pGrabBuffer;
	//CRavidImage* m_pLiveBuffer;

	bool m_bIsGrabbing;
	bool m_bWaitingSingleGrab;
	bool m_bIsLive = false;


	__int64 m_nFrameCount;
	__int64 m_nShotCount;

	//Add....

	CRavidImage* m_pLiveBuffer;


};

