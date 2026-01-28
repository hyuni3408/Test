#pragma once

// [2018/7/23 JGKIM] 
// Dissem 전용 Critical Section class

#ifdef _WIN32
#include <windows.h>
#endif

class CMVCriticalSection
{
public:
	void Initialize()
	{
#ifdef _WIN32
		InitializeCriticalSection(&m_critical);
#endif
	}

	void Delete()
	{
#ifdef _WIN32
		DeleteCriticalSection(&m_critical);
#endif
	}

	void Enter()
	{
#ifdef _WIN32
		EnterCriticalSection(&m_critical);
#endif
	}

	void Leave()
	{
#ifdef _WIN32
		LeaveCriticalSection(&m_critical);
#endif
	}
	void ReadLock()
	{
#ifdef _WIN32
		EnterCriticalSection(&m_critical);
#endif
	}
	void ReadUnlock()
	{
#ifdef _WIN32
		LeaveCriticalSection(&m_critical);
#endif
	}
	void WriteLock()
	{
#ifdef _WIN32
		EnterCriticalSection(&m_critical);
#endif
	}
	void WriteUnlock()
	{
#ifdef _WIN32
		LeaveCriticalSection(&m_critical);
#endif
	}
private:
#ifdef _WIN32
	CRITICAL_SECTION m_critical;
#endif
};

class CAutoCriticalSection
{
public:
	CAutoCriticalSection(CMVCriticalSection* pCritical)
	{
		m_pCriticalSection = pCritical;
		if (m_pCriticalSection)
			m_pCriticalSection->Enter();
	}
	~CAutoCriticalSection()
	{
		if (m_pCriticalSection)
			m_pCriticalSection->Leave();
	}

private:
	CMVCriticalSection *m_pCriticalSection;
};


// [2018/7/23 JGKIM] Read Lock / Write Lock에 맞춰 별도 제작해야 하나, 일반 Critical section으로 사용함.
class CAutoCriticalSectionRW
{
public:
	CAutoCriticalSectionRW(CMVCriticalSection* pCritical, bool isWritable=false)
	{
		m_pCriticalSection = pCritical;
		m_isWritableCS = isWritable;
		if (m_pCriticalSection)
		{
			if (m_isWritableCS)
				m_pCriticalSection->WriteLock();
			else
				m_pCriticalSection->ReadLock();
		}
	}
	~CAutoCriticalSectionRW()
	{
		if (m_pCriticalSection)
		{
			if (m_isWritableCS)
				m_pCriticalSection->WriteUnlock();
			else
				m_pCriticalSection->ReadUnlock();
		}
	}

private:
	CMVCriticalSection *m_pCriticalSection;
	bool m_isWritableCS;
};