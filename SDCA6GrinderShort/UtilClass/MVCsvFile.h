#pragma once

#include <fstream>
#include <iostream>
#include <vector>
#include <sstream>
#include "MVCriticalSection.h"

#define DS_END_OF_LINE '\n'

using namespace std;

class CAutoOfstream 
{
public:
	CAutoOfstream(ofstream* pOf, string filename);
	~CAutoOfstream();
	bool IsOpen() const;
private:
	ofstream* m_pOf;
};

// 매 이벤트 발생시마다 file open하여 writing함
class CMVCsvWrite
{
public:
	CMVCsvWrite(const string& filename, const string separator = ",");
	CMVCsvWrite(LPCTSTR lpFile, const string separator = ",");
	~CMVCsvWrite();

	void SetLine(const string& line, const string* pf=nullptr);
	void SetLine(LPCTSTR lpVal, const string* pf=nullptr);

	void SetLine(const vector<string>& vVal, const string* pf=nullptr);
	void SetLine(const CStringArray& vVal, const string* pf=nullptr);

	void SetFilename(const string& filename);

private:
	ofstream fs_;
	const string separator_;
	string m_filename;
	CMVCriticalSection m_cs;
};

///////////////////////////////////////////////////////////////

// class CAutoIfstream 
// {
// public:
// 	CAutoIfstream(ifstream* pIf, string filename);
// 	~CAutoIfstream();
// 	bool IsOpen();
// private:
// 	ifstream* m_pIf;
// };

// 한번에 모든 line을 읽어들임.
class CMVCsvRead
{
public:
	CMVCsvRead(const string& filename, const char separator = ',');
	~CMVCsvRead();

	bool GetLine(vector<string>& strArr);

private:
	ifstream fs_;
	const char separator_;
	string m_filename;
};