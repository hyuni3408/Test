#pragma once


class CModelCtrl 
{

public:
	CModelCtrl();
	virtual ~CModelCtrl();



public:
	
	CModelInfo * GetOpenedModelInfo();

	bool SaveLastModel();
	bool OpenLastModel();

#ifndef DF_PG_SHORT
	bool SaveModelParam(SParameterModelParam sParam);
	bool GetModelParam(SParameterModelParam &sParam);
#else
	bool SaveModelParam(SParameterModelParam sParam);
	bool GetModelParam(SParameterModelParam&sParam);
#endif
};

