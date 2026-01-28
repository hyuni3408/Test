#pragma once

#include "Definition.h"

class CBackgroundInterface : public CSequenceInfo
{
public:
	enum eStep
	{
		eStep_Ready = 0,
		eStep_Dowork,
		eStep_End,
	};

	CBackgroundInterface();
	virtual ~CBackgroundInterface();


protected:
	virtual void OnStart();
	virtual void OnPause();
	virtual void OnStop();
	virtual bool Work();

private:
	bool m_bFlag[(long)EInterface::EInterface_Count] = {false, };
};

