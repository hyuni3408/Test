#include "stdafx.h"
#include "MVCsvFile.h"
#include <string>

// [2018/8/24 JGKIM]


CAutoOfstream::CAutoOfstream(ofstream* pOf, string filename)
{
	if(pOf != nullptr)
	{
		pOf->open(filename,  ios::out | ios::app);
		m_pOf = pOf;
	}
}

CAutoOfstream::~CAutoOfstream()
{
	if(m_pOf->is_open())
	{
		m_pOf->flush();
		m_pOf->close();
	}
}

bool CAutoOfstream::IsOpen() const
{
	if(m_pOf == nullptr)
		return false;

	return m_pOf->is_open();
}

CMVCsvWrite::CMVCsvWrite(const string& filename, const string separator /*= ","*/) : fs_()
	, m_filename(filename), separator_(separator)
{
	fs_.exceptions(ios::failbit | ios::badbit);
//	fs_.open(filename, ios::out | ios::app);

	m_cs.Initialize();
}

CMVCsvWrite::CMVCsvWrite(LPCTSTR lpFile, const string separator /*= ","*/) : fs_()
	, separator_(separator)
{
	m_filename = CT2A(lpFile);
	fs_.exceptions(ios::failbit | ios::badbit);
	m_cs.Initialize();
}

CMVCsvWrite::~CMVCsvWrite()
{
	if(fs_.is_open())
	{
		fs_.flush();
		fs_.close();
	}

	m_cs.Delete();
}

void CMVCsvWrite::SetLine(const string& line, const string* pf/*=nullptr*/)
{
	if(pf)	m_filename = *pf;

	CAutoCriticalSection cs(&m_cs);
	CAutoOfstream aof(&fs_, m_filename);
	if( aof.IsOpen() )
		fs_ << line << endl;
}

void CMVCsvWrite::SetLine(const vector<string>& vVal, const string* pf/*=nullptr*/)
{
	if(pf)	m_filename = *pf;

	CAutoCriticalSection cs(&m_cs);
	CAutoOfstream aof(&fs_, m_filename);
	if( aof.IsOpen() )
	{
		int pos = 0;
		//vector<string>::const_iterator it = vVal.begin();
		for(pos = 0; pos <(int)vVal.size()-1; pos++)
			fs_ << vVal[pos] << separator_;
		fs_ << vVal[pos] << endl;
	}
}

void CMVCsvWrite::SetLine(LPCTSTR lpVal, const string* pf/*=nullptr*/)
{
	string strVal = CT2A(lpVal);
	SetLine(strVal);
}

void CMVCsvWrite::SetLine(const CStringArray& vVal, const string* pf/*=nullptr*/)
{
	if(pf)	m_filename = *pf;

	CAutoCriticalSection cs(&m_cs);
	CAutoOfstream aof(&fs_, m_filename);
	if( aof.IsOpen() )
	{
		int nSize = (int)vVal.GetSize();
		for(int i=0; i<nSize-1; i++)
		{
			string strVal = CT2A(vVal[i]);
			fs_ << strVal << separator_;
		}
		string strEnd = CT2A(vVal[nSize-1]);
		fs_ << strEnd << endl;
	}
}

void CMVCsvWrite::SetFilename(const string& filename)
{
	m_filename = filename;
}

//////////////////////////////////////////////////////////////////////////////////////////////

// CAutoIfstream::CAutoIfstream(ifstream* pIf, string filename)
// {
// 	if(pIf != nullptr)
// 	{
// 		pIf->open(filename);
// 		m_pIf = pIf;
// 	}
// }
// 
// CAutoIfstream::~CAutoIfstream()
// {
// 	if(m_pIf->is_open())
// 		m_pIf->close();
// }
// 
// bool CAutoIfstream::IsOpen()
// {
// 	if(m_pIf = nullptr)
// 		return false;
// 
// 	return m_pIf->is_open();
// }

CMVCsvRead::CMVCsvRead(const string& filename, const char separator /*= ','*/)
	: separator_(separator)
{
	fs_.exceptions(ios::badbit);
	fs_.open(filename);
}

CMVCsvRead::~CMVCsvRead()
{
	if(fs_.is_open())
		fs_.close();
}

// open 후 한번에 전체를 읽어야 함
bool CMVCsvRead::GetLine(vector<string>& strArr)
{
	bool retv = false;
	if(fs_.is_open())
	{
		string line, token;
		if(std::getline(fs_, line))	// 파일에서 한줄 읽기
		{
			int nSize = (int)strArr.size();
			istringstream stm(line);
			while(getline(stm, token, separator_))	// tokenize by ','
				strArr.push_back(token);

			if(nSize < (int)strArr.size())	// 데이터가 있을 경우에만 return true
				retv = true;
		}
	}
	else
		strArr.clear();

	return retv;
}
