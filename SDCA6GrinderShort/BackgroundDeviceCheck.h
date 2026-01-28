#pragma once
class CBackgroundDeviceCheck : public CSequenceInfo
{
public:
	enum eStep
	{
		eStep_Ready = 0,
		eStep_Dowork,
		eStep_End,
	};

	CBackgroundDeviceCheck();
	virtual ~CBackgroundDeviceCheck();


protected:
	virtual void OnStart();
	virtual void OnPause();
	virtual void OnStop();
	virtual bool Work();

	int		m_nReconnect[(int)ESocketHead::eSocketCount];

private:

};

