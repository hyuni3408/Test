#pragma once
class CUtilPCState
{

	enum eLabelProgress
	{
		eLabelProgress_CPU = 0,
		eLabelProgress_CPUValue,
		eLabelProgress_Memory,
		eLabelProgress_MemoryValue,
		eLabelProgress_C,
		eLabelProgress_CValue,
		eLabelProgress_D,
		eLabelProgress_DValue,

		eLabelProgress_Count,
	};

private:
	bool m_bIsCPUUsageFirstRun;

	FILETIME    m_ftPrevSysKernel;
	FILETIME    m_ftPrevSysUser;
	FILETIME    m_ftPrevSysIdle;
	
protected:
	bool IsCPUUsageFirstRun()  { return m_bIsCPUUsageFirstRun; }
	ULONGLONG GetSubtractTimes(const FILETIME& ftSys, const FILETIME& ftPre);

public:
	double GetCPUUsage() ;
	double GetMemoryUsage() ;
	double GetDriveUsage(CString strDrive) ;

};


