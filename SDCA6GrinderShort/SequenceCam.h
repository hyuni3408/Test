#pragma once
#include "CInspector_Crack.h"

class CSequenceCam : public CSequenceInfo
{
public:
	enum eStep
	{
		eStep_Ready = 0,
		eStep_Wait,
		eStep_CheckGrab,
		eStep_InspectRun,
		eStep_InspectEnd_Act,
		eStep_InspectEnd,
		eStep_Report,
		eStep_TimeOut,

		eStep_End,
		eStep_Count,
	};

	CSequenceCam();
	virtual ~CSequenceCam();


protected:
	virtual void OnStart();
	virtual void OnPause();
	virtual void OnStop();
	virtual bool Work();

	void FreeInspectData(sImageInspectInfo* sInspectData);

private:
	CPerformanceCounter m_pcTimeOut;
};

