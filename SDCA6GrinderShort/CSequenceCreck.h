#pragma once
class CSequenceCreck : public CSequenceInfo
{
public:

	CSequenceCreck();
	virtual ~CSequenceCreck();


protected:
	virtual void OnStart();
	virtual void OnPause();
	virtual void OnStop();
	virtual bool Work();


};

