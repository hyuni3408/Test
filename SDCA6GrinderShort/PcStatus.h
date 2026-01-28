#pragma once
class CPcStatus
{
private:
	bool m_bIsCPUUsageFirstRun;
	
	FILETIME	m_ftPrevSysKernel;
	FILETIME	m_ftPrevSysUser;
	FILETIME	m_ftPrevSysIdle;

public:
	// CPU Status
	double GetCPUUsage();
	bool IsCPUUsageFirstRun() { return m_bIsCPUUsageFirstRun; }
	ULONGLONG GetSubtractTimes(const FILETIME& ftSys, const FILETIME& ftPre);

	// Memory Status
	double GetMemoryTotalSize();
	double GetMemoryUsedSize();

	// Drive Space
	double GetDriveSpaceC();
	double GetDriveSpaceD();
	double GetSelectDriveSpace(CString strDisk);
};

