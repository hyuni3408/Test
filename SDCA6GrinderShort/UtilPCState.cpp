#include "stdafx.h"
#include "UtilPCState.h"


ULONGLONG CUtilPCState::GetSubtractTimes(const FILETIME & ftSys, const FILETIME & ftPre)
{
	ULONGLONG ullSys = 0, ullPre = 0;

	memcpy(&ullSys, &ftSys, sizeof(ULONGLONG));
	memcpy(&ullPre, &ftPre, sizeof(ULONGLONG));

	return ullSys - ullPre;
}

double CUtilPCState::GetCPUUsage() 
{
	Ravid::Miscellaneous::CHardwareInfo hwi;

	return hwi.GetCPUUsage();

	double dblReturn = 0.;

	FILETIME ftSysIdle, ftSysKernel, ftSysUser = { 0 };

	if (!GetSystemTimes(&ftSysIdle, &ftSysKernel, &ftSysUser))
		return dblReturn;

	if (!IsCPUUsageFirstRun())
	{
		ULONGLONG ftSysKernelDiff = GetSubtractTimes(ftSysKernel, m_ftPrevSysKernel);
		ULONGLONG ftSysUserDiff = GetSubtractTimes(ftSysUser, m_ftPrevSysUser);
		ULONGLONG ftSysIdleDiff = GetSubtractTimes(ftSysIdle, m_ftPrevSysIdle);
		ULONGLONG nTotalSys = ftSysKernelDiff + ftSysUserDiff;

		dblReturn = double(nTotalSys) - double(ftSysIdleDiff);
		dblReturn *= 100.0;
		dblReturn /= double(nTotalSys);

		dblReturn = __max(__min(dblReturn, 100.), 0.);
	}

	m_ftPrevSysKernel = ftSysKernel;
	m_ftPrevSysUser = ftSysUser;
	m_ftPrevSysIdle = ftSysIdle;

	m_bIsCPUUsageFirstRun = false;

	return dblReturn;
}

double CUtilPCState::GetMemoryUsage()
{
	MEMORYSTATUS memoryStatus;
	GlobalMemoryStatus(&memoryStatus);

	double dblUsedMemory = (double)memoryStatus.dwAvailPhys / 1073741824.;
	double dblTotalMemory = (double)memoryStatus.dwTotalPhys / 1073741824.;
	
	return (dblTotalMemory - dblUsedMemory) / dblTotalMemory * 100;
}

double CUtilPCState::GetDriveUsage(CString strDrive)
{

	ULARGE_INTEGER  avail, total, free;
	
	double dReturn = 0.;
	if (GetDiskFreeSpaceEx(strDrive, &avail, &total, &free))
	{
		double dblTotalSize = (double)total.QuadPart / 1099511627776.;
		double dblFreeSize = (double)free.QuadPart / 1099511627776.;

		dReturn = (dblTotalSize - dblFreeSize) / dblTotalSize * 100.;
	}

	return dReturn;
}
