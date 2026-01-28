#pragma once
#include "Definition.h"
#include "stdafx.h"

#include "TcpPacket.h"
#include "LightCtrl.h"
#include "ModelCtrl.h"
//#include "include/xxEnc852Serial.h"
#include "FormViewTop.h"
#include "CInspector_Crack.h"

#include "BackgroundDeviceCheck.h"
#include "BackgroundInterface.h"
#include "CCamEuresysGrablinkFull.h"

#include "UtilClass/VisionSvcFileCleaner.h"


//#include "Device/CLightCustom.h"

using namespace Ravid;
using namespace Ravid::Framework;

class CEventHandlerMain : public CEventHandlerBase
{
public:
	CEventHandlerMain();
	virtual ~CEventHandlerMain();

	virtual void OnInspect(_In_ Algorithms::CRavidImage* pImgInfo, _In_ int nInspectionType, _In_opt_ CRavidImageView* pView = nullptr, _In_opt_ int nChannel = -1);
	virtual void OnTeach(_In_ Algorithms::CRavidImage* pImgInfo, _In_ CTeachingObject* pTeachingObject, _In_opt_ CRavidImageView* pView = nullptr, _In_opt_ int nChannel = -1);
	virtual void OnReceivingPacket(_In_ Ravid::Framework::CPacket* pPacket, _In_ Ravid::Device::CDeviceBase* pDevice);

	virtual void OnSequenceStart();
	virtual void OnSequencePause();
	virtual void OnSequenceStop();

	virtual void OnOpenModel(_In_ CModelInfo* pModelInfo);
	virtual void OnCloseModel(_In_ CModelInfo* pModelInfo) { }
	virtual void OnModelParameterSaveChanged();
	virtual void OnCloseModelManager();

	virtual void OnTerminate();
	virtual EEventHandlerCloseMethod OnClose();

//////////////////////////////////////////////////////////////////////////
// PC
private:
	CInspector_Crack * m_InspectCrack;
public:
	CInspector_Crack* GetCrackInspector() { return m_InspectCrack; };

//////////////////////////////////////////////////////////////////////////
// Device
private:
	//CDeviceEuresysGrablinkFull* m_pCamera[eEventHandler_Count] = { nullptr, };
	CDeviceTcpClient* m_pClient[(int)ESocketHead::eSocketCount];


public:
	bool InitDevice();
	bool TerminateDevice();

//////////////////////////////////////////////////////////////////////////
// TCP
private:
	CCriticalSection m_cs_Dev;

	CTcpPacket* m_Tcp = nullptr;//

	SInterfacePacket m_sRecvData;//
	SInterfacePacket m_sSendData;//

	std::list<SInterfacePacket*> m_InterFacePaketData;
	SAutoRunInfo	m_sAutoGlassInfo;

	//Inspect Image Data
	InpectImageData	m_InspImgData[(int)EInpLineCam::COUNT];

	void SocketInit();


	void SocketTerminate()
	{
		int nCnt = (int)_countof(m_pClient);

		for (int i = 0; i < nCnt; i++)
		{
			if (m_pClient[i] != nullptr)
			{
				if (m_pClient[i]->IsInitialized() == true)
					m_pClient[i]->Terminate();
				Sleep(100);
				m_pClient[i] = nullptr;
			}
		}
	}

	void SetPaketData_Dev(SInterfacePacket* pData)
	{
		int	nOld = 0;
		int	nNew = 0;
		CString	stCmd = _T("");
		SInterfacePacket* pNewData = new SInterfacePacket;
		*pNewData = *pData;

		if (pNewData->chChannel == EChannel_Short)
		{
			nOld = (int)m_InterFacePaketData.size();

			m_cs_Dev.Lock();
			m_InterFacePaketData.push_back(pNewData);
			m_cs_Dev.Unlock();
			nNew = (int)m_InterFacePaketData.size();

			for (int i = 0; i < (int)EInterface::EInterface_Count; i++)
			{
				if (pNewData->chData[i] == (char)true)
				{
					GetPacketName(i, stCmd);
					CLogManager::Write(0, _T("[CEventHandlerMain] 수신 데이터 (입력) : %s (%d)"), stCmd, i);

					break;
				}
			}
			//CLogManager::Write(0, _T("[CEventHandlerMain] (입력) Interface Data Count : %d /%d "), nOld, nNew);

		}
		else
		{
			delete pNewData;
			pNewData = nullptr;
		}

	}

public:
	CDeviceTcpClient* GetSocket(int nSocket)
	{
		return m_pClient[nSocket];
	};


	////////////////////////////////////////////////////////////////////////
	//Glass Info
	CString	m_stFlowID;
	CString	m_stStepID;
	CString	m_stLotID;
	CString	m_stGlassID;
	CString	m_stKindID;
	CString	m_stPPID;

	void	ClearGlassInfo() { m_sAutoGlassInfo.Init(); };
	void	FillGlassInfo(SAutoRunInfo& sGlassInfo) { 
		
		m_sAutoGlassInfo = sGlassInfo; 
		m_stFlowID.Format(_T("%s"), m_sAutoGlassInfo.lpszFlowID);
		m_stStepID.Format(_T("%s"), m_sAutoGlassInfo.lpszStepID);
		m_stLotID.Format(_T("%s"), m_sAutoGlassInfo.lpszLotID);
		m_stGlassID.Format(_T("%s"), m_sAutoGlassInfo.lpszGlassID);
		m_stKindID.Format(_T("%s"), m_sAutoGlassInfo.lpszProductkind);
		m_stPPID.Format(_T("%s"), m_sAutoGlassInfo.lpszPPID);
	};
	SAutoRunInfo GetGlassInfo() { return m_sAutoGlassInfo; };

	CString	GetFlowD() { 	return m_stFlowID; }
	CString	GetStepID() { 	return m_stStepID; }
	CString	GetLotID() { 	return m_stLotID; }
	CString	GetGlassID() { 	return m_stGlassID; }
	CString	GetKindD() { 	return m_stKindID; }
	CString	GetPPID() { 	return m_stPPID; }

	////////////////////////////////////////////////////////////////////////
	//Interface
	void PrintPacketList(int nChannel);
	void GetPacketName(int nID, CString& stCmd);
	bool ReadInterface(int nChannel, EInterface eIO);
	bool WriteInterface(EInterface eIO, bool bOn);
	bool WritePcState(EInterface eIO, const word& wPcTemp, const CString& pcVersion);

	int* ReadModelNo();
	CString ReadFlowID();
	////////////////////////////////////////////////////////////////////////
	//Inpection Result Crack Data
	//deque<ResultCrackData>	m_vecResult;
	//void SetResultCrack(EInpLineCam eCam, CRACK_DATA& crackData);
	//bool WriteCrackData();

	//volatile bool	m_bThreadReault;
	//ThreadContext*	m_pThreadReault;
	//bool			StartThreadResult();
	//void			StopThreadResult();

	////////////////////////////////////////////////////////////////////////
	//Inpection Image Data
	deque<InpectImageData>	m_vecInspImgData;
	bool WriteInspImageData(EInpLineCam eCam, CRavidImage* rvImg);

	volatile bool	m_bThreadImgData;
	ThreadContext*	m_pThreadImgData;
	bool			StartThreadImgData();
	void			StopThreadImgData();

	////////////////////////////////////////////////////////////////////////
	//Pc State
	volatile bool	m_bThreadPcState;
	ThreadContext*	m_pThreadPcState;
	bool			StartThreadPcState();
	void			StopThreadPcState();

	bool			ResponcePcState();
	bool			ResponceStartStop();

	word			m_wPreTemplature;
	CString			m_strPreVersion;

public:
	void SetInspectFlag(int nCh, bool bOn){m_bInspectFlag[nCh] = bOn;}
	bool GetInspectFlag(int nCh){return m_bInspectFlag[nCh];}
private:
	bool m_bInspectFlag[2] = {false, };
	
	////////////////////////////////////////
	// Camera
private:
	void CameraInit();
	void CameraTerminate();
	bool m_bInspectCrackEnd[int(ELineCamSel::LINE_VISONCOUNT)] = { false, };

public:
	concurrency::concurrent_unordered_map<ELineCamSel, CCamEuresysGrablinkFull*> LineCam;

	void SetInspectCrackEnd(int nCamera, bool bSet) { m_bInspectCrackEnd[nCamera] = bSet; };
	bool GetInspectCrackEnd(int nCamera) { return m_bInspectCrackEnd[nCamera]; };


	//////////////////////////////////////////////////////////////////////////
	//Light Class
public:
	CLightCtrl m_Light;
public:
	CLightCtrl::PageData SetLightData();
	//CLightCtrl GetLight() { return m_Light; }




////////////////////////////////////////////////////////////////////////////
//// Light Class
//private:
//	CLightCustom* m_pLight;
//
//public:
//	CLightCustom* GetLight() { return m_pLight; };

//////////////////////////////////////////////////////////////////////////
//Model
private:
#ifndef DF_PG_SHORT
	SParameterModelParam m_modelParam;
public:
	SParameterModelParam GetModelParam() const { return m_modelParam; }
#else
	SParameterModelParam m_modelParam;
public:
	SParameterModelParam GetModelParam() const { return m_modelParam; }
#endif
	CModelCtrl m_modelCtrl;

	CModelCtrl GetModelCtrl() const { return m_modelCtrl; }
//////////////////////////////////////////////////////////////////////////
// Insepct
public:
	// Crack
	// Chipping
	// C-cut


	//  Save Data
public:
	//bool SaveJpeg(CRavidImage* rImage, int quality);
	// 이미지
	// 데이터
	// 압축 이미지

	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	//Log
private:
	CString m_strLogTime;
	CString m_strLogTime2;
	CString m_strLogDate;
public:
	void	SetLogDateTime();
	void	SetLogTime();

	CString GetLogTime() { return m_strLogTime; }
	CString GetLogTime2() { return m_strLogTime2; }

	void	SetLogDate() { CTime tm = CTime::GetCurrentTime(); m_strLogDate.Format(_T("%04d%02d%02d"), tm.GetYear(), tm.GetMonth(), tm.GetDay()); }
	CString GetLogDate() { return m_strLogDate; }

	CString GetLogPath(eLogPath eLogPath);


	bool SaveImage(CString strID, ELineCamSel eCam, CRavidImage* pImage, int count);
	//bool SaveData(int nCh);

//////////////////////////////////////////////////////////////////////////
//Sequence
private:
	bool m_bAutoMode = false;

	volatile bool m_bSeqStart;
	volatile bool m_bSeqGlassID;
	volatile bool m_bSeqGrab;
	volatile bool m_bSeqGrabEnd;
	volatile bool m_bSeqInspEnd;
	volatile bool m_bSeqData;
	volatile bool m_bSeqResult;

	bool bDeviceNumFlag = false;

public:
	void SetAutoMode(const bool bState) { m_bAutoMode = bState; }
	bool IsAutoMode() { return m_bAutoMode; }

	void SetSeqStart(const bool bState) { m_bSeqStart = bState; }
	bool GetSeqStart() { return m_bSeqStart; }
	void SetSeqGlassID(bool bState) { m_bSeqGlassID = bState; }
	bool GetSeqGlassID() { return			m_bSeqGlassID; }
	void SetSeqGrab(const bool bState) { m_bSeqGrab = bState; }
	bool GetSeqGrab() { return				m_bSeqGrab; }
	void SetSeqGrabEnd(const bool bState) { m_bSeqGrabEnd = bState; }
	bool GetSeqGrabEnd() { return			m_bSeqGrabEnd; }
	void SetSeqInspEnd(const bool bState) { m_bSeqInspEnd = bState; }
	bool GetSeqInspEnd() { return			m_bSeqInspEnd; }
	void SetSeqData(const bool bState) { m_bSeqData = bState; }
	bool GetSeqData() { return				m_bSeqData; }
	void SetSeqResult(const bool bState) { m_bSeqResult = bState; }
	bool GetSeqResult() { return			m_bSeqResult; }
	
	bool ResetSocketStatus();

	void SetDeviceNumFlag(bool bFlag) { bDeviceNumFlag = bFlag; }
	bool GetDeviceNumFlag() { return bDeviceNumFlag; }

public:
	bool Initialize();
	bool Terminate();
private:
	CBackgroundDeviceCheck* m_pBgDeviceCheck = nullptr;
	CBackgroundInterface* m_pBgInterface = nullptr;

public:
	//CString LoadFolder();
	bool LoadImageInfo(int nChannel, CString strPath);

	void SocketClear()
	{
		m_cs_Dev.Lock();

		do
		{
			if (m_InterFacePaketData.size() == 0)
				break;

			for (SInterfacePacket* pData : m_InterFacePaketData)
			{
				CLogManager::Write(0, _T("Data...??"));

				delete pData;
			}
		} while (false);

		m_InterFacePaketData.clear();
		m_cs_Dev.Unlock();
	};

	bool SendResultData(GLASS_DATA::eInspectType eType/*,GLASS_DATA *pData*/);

	void GetObjectName(int nObjID, CString& stName);

	CRavidRect<double> m_pDrawRect[(int)ELineCamSel::LINE_VISONCOUNT][DF_MASK_COUNT];

	void FillMaskRect(IN const int& nChannel);
	void DrawMaskInfo(IN const int& nChannel, IN CRavidImageView* pView);

private:
	CVisionSvcFileCleaner m_FileCleaner;

public:
	bool FileCleaner();

public:
	bool LoadMergeImage(OUT CRavidImage* pImg, IN const int& nID, IN const CString& strImgPath);


};

