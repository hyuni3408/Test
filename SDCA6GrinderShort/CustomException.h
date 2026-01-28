#pragma once
#include <iostream>

class CCustomException :
	public std::exception
{

public:
	CCustomException::CCustomException() {}
	virtual CCustomException::~CCustomException() {}

	static int ReportError(eError e);



};
	

