#pragma once

#if 1
class CSequenceMain : public Ravid::Framework::CSequenceInfo
{
public:
	CSequenceMain();
	virtual ~CSequenceMain();

	enum EStep
	{
		eIble = 0,
		eReady,
		eWait,

		eStart,
		eGrabStart,
		eCheckGrabing,
		eGrabEnd,

		eInspectStart,
		eInspectStartCheck,
		eInspectEnd,
		eInspectEndCheck,
		eMsgDataRefresh,

		eTimeOut,
		eCameraStop,

		eError,

	};

protected:

	virtual void OnStart();
	virtual void OnPause();
	virtual void OnStop();

	virtual bool Work();

	EStep m_eStep = eReady;

private:
	CPerformanceCounter m_pcTimeOut;

};


#else

class CSequenceMain : public Ravid::Framework::CSequenceInfo
{
public:
	CSequenceMain();
	virtual ~CSequenceMain();

	enum eStep
	{

		eStep_Idle = 0,
		eStep_Wait_Sig_Start,		//서버 Start 신호 대기

		eStep_Wait_Sig_GrabStart,	//서버 Grab Start 대기
		eStep_Check_GrabStart,		//Camera 2ea가 Grab을 정상적으로 했는지?

		eStep_Check_GrabEnd,		//영상 Grab 완료 상태 체크
		eStep_Write_GrabEnd,		//영상 Grab 완료 전송

		eStep_Write_InspectStart,	//Inspect 시작 전송
		eStep_Read_InspectStart,	//Inspect 시작 Read

		eStep_Check_InspectEnd,		//검사 완료 상태 체크
		eStep_Write_InspectEnd,		//검사 완료 전송
		eStep_Read_InspectEnd,		//검사 완료 Read

		eStep_MsgDataRefresh,		//결과 데이터 전송

		eStep_TimeOut
	};

	enum eTimeOut
	{
		eTimeOut_Graqb = 5000,
	};

protected:
	virtual void OnStart();
	virtual void OnPause();
	virtual void OnStop();
	virtual bool Work();

private:
	eStep m_eStep;

private:
	CPerformanceCounter m_pcTackTime;


	// Time Out
private:
	CPerformanceCounter m_pcTimeOut;
	eTimeOut m_eTimeOut;
public:
	bool SetTimeOut(eTimeOut dblMS);
	bool IsTimeOut();

	//bool m_bTestFlag;

	bool m_bGrabEndFlag;
};

#endif // 0

