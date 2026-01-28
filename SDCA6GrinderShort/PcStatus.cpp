#include "stdafx.h"
#include "PcStatus.h"

double CPcStatus::GetCPUUsage()
{
	Ravid::Miscellaneous::CHardwareInfo hwi;

	return hwi.GetCPUUsage();

	double dblReturn = 0.;

	FILETIME ftSysIdle, ftSysKernel, ftSysUser;
	ftSysIdle = { 0, };
	ftSysKernel = { 0, };
	ftSysUser = { 0, };
	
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

ULONGLONG CPcStatus::GetSubtractTimes(const FILETIME & ftSys, const FILETIME & ftPre)
{
	ULONGLONG ullSys = 0, ullPre = 0;

	memcpy(&ullSys, &ftSys, sizeof(ULONGLONG));
	memcpy(&ullPre, &ftPre, sizeof(ULONGLONG));

	return ullSys - ullPre;
}

double CPcStatus::GetMemoryTotalSize()
{
	MEMORYSTATUS memoryStatus;
	GlobalMemoryStatus(&memoryStatus);
	double dblTotalMemory = (double)memoryStatus.dwTotalPhys / 1073741824.;

	return dblTotalMemory;
}

double CPcStatus::GetMemoryUsedSize()
{
	MEMORYSTATUS memoryStatus;
	GlobalMemoryStatus(&memoryStatus);
	double dblUsedMemory = (double)memoryStatus.dwAvailPhys / 1073741824.;

	return dblUsedMemory;
}

double CPcStatus::GetDriveSpaceC()
{
	ULARGE_INTEGER avail, total, free;
	
	GetDiskFreeSpaceEx(_T("C:\\"), &avail, &total, &free);

	double disk_size = (int)(total.QuadPart >> 20);
	double disk_free_size = (int)(free.QuadPart >> 20);

	double dbReturn = 100 - (disk_free_size / disk_size * 100);

	return dbReturn;
}

double CPcStatus::GetDriveSpaceD()
{
	ULARGE_INTEGER avail, total, free;

	GetDiskFreeSpaceEx(_T("D:\\"), &avail, &total, &free);

	double disk_size = (int)(total.QuadPart >> 20);
	double disk_free_size = (int)(free.QuadPart >> 20);

	double dbReturn = 100 - (disk_free_size / disk_size * 100);

	return dbReturn;
}

double CPcStatus::GetSelectDriveSpace(CString strDisk)
{
	ULARGE_INTEGER avail, total, free;

	GetDiskFreeSpaceEx(strDisk, &avail, &total, &free);

	double disk_size = (int)(total.QuadPart >> 20);
	double disk_free_size = (int)(free.QuadPart >> 20);

	double dbReturn = 100 - (disk_free_size / disk_size * 100);

	return dbReturn;
}