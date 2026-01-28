#include "stdafx.h"
#include "UtilCommon.h"

#include "UtilStringManager.h"

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
// Replace _NORMAL_BLOCK with _CLIENT_BLOCK if you want the
// allocations to be of _CLIENT_BLOCK type
#else
#define DBG_NEW new
#endif
CUtilCommon::CUtilCommon()
{
}


CUtilCommon::~CUtilCommon()
{
}

CString CUtilCommon::ConvertRavidPointToString(CRavidGeometry * pGeo, CString strSeparator)
{
	CString strResult;
	strResult.Empty();
	do 
	{		
		ERavidGeometryTemplateType eType = pGeo->GetTemplateType();

		switch(eType)
		{
		case ERavidGeometryTemplateType_Unknown:
			break;
		case ERavidGeometryTemplateType_Int:
			{
				CRavidPoint<int>* pPoint = dynamic_cast<CRavidPoint<int>*>(pGeo);
				if(!pPoint)
					break;
				strResult.Format(_T("%d%s%d"), pPoint->x, strSeparator, pPoint->y);
			}
			break;
		case ERavidGeometryTemplateType_LongLong:
			{
				CRavidPoint<long long>* pPoint = dynamic_cast<CRavidPoint<long long>*>(pGeo);
				if(!pPoint)
					break;
				strResult.Format(_T("%lld%s%lld"), pPoint->x, strSeparator, pPoint->y);
			}
			break;
		case ERavidGeometryTemplateType_Float:
			{
				CRavidPoint<float>* pPoint = dynamic_cast<CRavidPoint<float>*>(pGeo);
				if(!pPoint)
					break;
				strResult.Format(_T("%.1f%s%.1f"), pPoint->x, strSeparator, pPoint->y);
			}
			break;
		case ERavidGeometryTemplateType_Double:
			{
				CRavidPoint<double>* pPoint = dynamic_cast<CRavidPoint<double>*>(pGeo);
				if(!pPoint)
					break;
				strResult.Format(_T("%.1f%s%.1f"), pPoint->x, strSeparator, pPoint->y);
			}
			break;
		default:
			break;
		}


	} while (false);

	return strResult;
}


CString CUtilCommon::ConvertRavidLineToString(CRavidGeometry * pGeo, CString strSeparator, CString strDelimiter)
{
	CString strResult;
	strResult.Empty();
	do
	{
		ERavidGeometryTemplateType eType = pGeo->GetTemplateType();

		switch(eType)
		{
		case ERavidGeometryTemplateType_Unknown:
			break;
		case ERavidGeometryTemplateType_Int:
		{
			CRavidLine<int>* pLine = dynamic_cast<CRavidLine<int>*>(pGeo);
			if(!pLine)
				break;
			strResult.Format(_T("%d%s%d%s%d%s%d"),
							 pLine->rpPoints[0].x, strSeparator, pLine->rpPoints[0].y,
							 strDelimiter,
							 pLine->rpPoints[1].x, strSeparator, pLine->rpPoints[1].y);
		}
		break;
		case ERavidGeometryTemplateType_LongLong:
		{
			CRavidLine<long long>* pLine = dynamic_cast<CRavidLine<long long>*>(pGeo);
			if(!pLine)
				break;
			strResult.Format(_T("%lld%s%lld%s%lld%s%lld"),
							 pLine->rpPoints[0].x, strSeparator, pLine->rpPoints[0].y,
							 strDelimiter,
							 pLine->rpPoints[1].x, strSeparator, pLine->rpPoints[1].y);
		}
		break;
		case ERavidGeometryTemplateType_Float:
		{
			CRavidLine<float>* pLine = dynamic_cast<CRavidLine<float>*>(pGeo);
			if(!pLine)
				break;
			strResult.Format(_T("%.1f%s%.1f%s%.1f%s%.1f"),
							 pLine->rpPoints[0].x, strSeparator, pLine->rpPoints[0].y,
							 strDelimiter,
							 pLine->rpPoints[1].x, strSeparator, pLine->rpPoints[1].y);
		}
		break;
		case ERavidGeometryTemplateType_Double:
		{
			CRavidLine<double>* pLine = dynamic_cast<CRavidLine<double>*>(pGeo);
			if(!pLine)
				break;
			strResult.Format(_T("%.7f%s%.7f%s%.7f%s%.7f"),
							 pLine->rpPoints[0].x, strSeparator, pLine->rpPoints[0].y,
							 strDelimiter,
							 pLine->rpPoints[1].x, strSeparator, pLine->rpPoints[1].y);
		}
		break;
		default:
			break;
		}
	}
	while(false);

	return strResult;
}

CString CUtilCommon::ConvertRavidRectToString(CRavidGeometry * pGeo, CString strSeparator)
{
	CString strResult;
	strResult.Empty();
	do
	{
		ERavidGeometryTemplateType eType = pGeo->GetTemplateType();

		switch(eType)
		{
		case ERavidGeometryTemplateType_Unknown:
			break;
		case ERavidGeometryTemplateType_Int:
		{
			CRavidRect<int>* pRect = dynamic_cast<CRavidRect<int>*>(pGeo);
			if(!pRect)
				break;
			strResult.Format(_T("%d%s%d%s%d%s%d"), 
							 pRect->left, strSeparator,
							 pRect->top, strSeparator,
							 pRect->right, strSeparator,
							 pRect->bottom);
		}
		break;
		case ERavidGeometryTemplateType_LongLong:
		{
			CRavidRect<long long>* pRect = dynamic_cast<CRavidRect<long long>*>(pGeo);
			if(!pRect)
				break;
			strResult.Format(_T("%lld%s%lld%s%lld%s%lld"),
							 pRect->left, strSeparator,
							 pRect->top, strSeparator,
							 pRect->right, strSeparator,
							 pRect->bottom);
		}
		break;
		case ERavidGeometryTemplateType_Float:
		{
			CRavidRect<float>* pRect = dynamic_cast<CRavidRect<float>*>(pGeo);
			if(!pRect)
				break;
			strResult.Format(_T("%.1f%s%.1f%s%.1f%s%.1f"),
							 pRect->left, strSeparator,
							 pRect->top, strSeparator,
							 pRect->right, strSeparator,
							 pRect->bottom);
		}
		break;
		case ERavidGeometryTemplateType_Double:
		{
			CRavidRect<double>* pRect = dynamic_cast<CRavidRect<double>*>(pGeo);
			if(!pRect)
				break;
			strResult.Format(_T("%.1f%s%.1f%s%.1f%s%.1f"),
							 pRect->left, strSeparator,
							 pRect->top, strSeparator,
							 pRect->right, strSeparator,
							 pRect->bottom);
		}
		break;
		default:
			break;
		}


	}
	while(false);

	return strResult;
}

CString CUtilCommon::ConvertRavidQuadangleToString(CRavidGeometry * pGeo, CString strSeparator, CString strDelimiter)
{
	CString strResult;
	strResult.Empty();
	do
	{
		ERavidGeometryTemplateType eType = pGeo->GetTemplateType();

		CString strPoint;
		int nPoints = 4;
		switch(eType)
		{
		case ERavidGeometryTemplateType_Unknown:
			break;
		case ERavidGeometryTemplateType_Int:
		{
			CRavidQuadrangle<int>* pQuadangle = dynamic_cast<CRavidQuadrangle<int>*>(pGeo);
			if(!pQuadangle)
				break;
			
			for(int i = 0; i < nPoints; ++i)
			{
				strPoint.Format(_T("%d%s%d"), pQuadangle->rpPoints[i].x, strSeparator, pQuadangle->rpPoints[i].y);
				strResult += strPoint;
				if(i < (nPoints - 1))
					strResult += strDelimiter;
			}
		}
		break;
		case ERavidGeometryTemplateType_LongLong:
		{
			CRavidQuadrangle<long long>* pQuadangle = dynamic_cast<CRavidQuadrangle<long long>*>(pGeo);
			if(!pQuadangle)
				break;

			for(int i = 0; i < nPoints; ++i)
			{
				strPoint.Format(_T("%lld%s%lld"), pQuadangle->rpPoints[i].x, strSeparator, pQuadangle->rpPoints[i].y);
				strResult += strPoint;
				if(i < (nPoints - 1))
					strResult += strDelimiter;
			};
		}
		break;
		case ERavidGeometryTemplateType_Float:
		{
			CRavidQuadrangle<float>* pQuadangle = dynamic_cast<CRavidQuadrangle<float>*>(pGeo);
			if(!pQuadangle)
				break;

			for(int i = 0; i < nPoints; ++i)
			{
				strPoint.Format(_T("%.1f%s%.1f"), pQuadangle->rpPoints[i].x, strSeparator, pQuadangle->rpPoints[i].y);
				strResult += strPoint;
				if(i < (nPoints - 1))
					strResult += strDelimiter;
			}
		}
		break;
		case ERavidGeometryTemplateType_Double:
		{
			CRavidQuadrangle<double>* pQuadangle = dynamic_cast<CRavidQuadrangle<double>*>(pGeo);
			if(!pQuadangle)
				break;

			for(int i = 0; i < nPoints; ++i)
			{
				strPoint.Format(_T("%.1f%s%.1f"), pQuadangle->rpPoints[i].x, strSeparator, pQuadangle->rpPoints[i].y);
				strResult += strPoint;
				if(i < (nPoints - 1))
					strResult += strDelimiter;
			}
		}
		break;
		default:
			break;
		}
	}
	while(false);

	return strResult;
}

CString CUtilCommon::ConvertRavidCircleToString(CRavidGeometry * pGeo, CString strSeparator, CString strDelimiter)
{
	CString strResult;
	strResult.Empty();
	do
	{
		ERavidGeometryTemplateType eType = pGeo->GetTemplateType();

		CString strPoint;
		int nPoints = 4;
		switch(eType)
		{
		case ERavidGeometryTemplateType_Unknown:
			break;
		case ERavidGeometryTemplateType_Int:
		{
			CRavidCircle<int>* pCircle = dynamic_cast<CRavidCircle<int>*>(pGeo);
			if(!pCircle)
				break;

			strResult.Format(_T("%d%s%d%s%d"),
							 pCircle->rpCenter.x, strSeparator, pCircle->rpCenter.y,
							 strDelimiter,
							 pCircle->radius);
		}
		break;
		case ERavidGeometryTemplateType_LongLong:
		{
			CRavidCircle<long long>* pCircle = dynamic_cast<CRavidCircle<long long>*>(pGeo);
			if(!pCircle)
				break;

			strResult.Format(_T("%lld%s%lld%s%lld"),
							 pCircle->rpCenter.x, strSeparator, pCircle->rpCenter.y,
							 strDelimiter,
							 pCircle->radius);
		}
		break;
		case ERavidGeometryTemplateType_Float:
		{
			CRavidCircle<float>* pCircle = dynamic_cast<CRavidCircle<float>*>(pGeo);
			if(!pCircle)
				break;

			strResult.Format(_T("%.1f%s%.1f%s%.1f"),
							 pCircle->rpCenter.x, strSeparator, pCircle->rpCenter.y,
							 strDelimiter,
							 pCircle->radius);
		}
		break;
		case ERavidGeometryTemplateType_Double:
		{
			CRavidCircle<double>* pCircle = dynamic_cast<CRavidCircle<double>*>(pGeo);
			if(!pCircle)
				break;

			strResult.Format(_T("%.1f%s%.1f%s%.1f"),
							 pCircle->rpCenter.x, strSeparator, pCircle->rpCenter.y,
							 strDelimiter,
							 pCircle->radius);
		}
		break;
		default:
			break;
		}
	}
	while(false);

	return strResult;
}


CString CUtilCommon::ConvertRavidEllipseToString(CRavidGeometry * pGeo, CString strSeparator, CString strDelimiter)
{
	CString strResult;
	strResult.Empty();
	do
	{
		ERavidGeometryTemplateType eType = pGeo->GetTemplateType();

		CString strPoint;
		int nPoints = 4;
		switch(eType)
		{
		case ERavidGeometryTemplateType_Unknown:
			break;
		case ERavidGeometryTemplateType_Int:
		{
			CRavidEllipse<int>* pEllipse = dynamic_cast<CRavidEllipse<int>*>(pGeo);
			if(!pEllipse)
				break;

			strResult.Format(_T("%d%s%d%s%d%s%d%s%.3f%s%.3f%s%.3f"),
							 pEllipse->rpCenter.x, strSeparator, pEllipse->rpCenter.y,
							 strDelimiter,
							 pEllipse->radius1,
							 strDelimiter,
							 pEllipse->radius2,
							 strDelimiter,
							 pEllipse->angle,
							 strDelimiter,
							 pEllipse->startDeg,
							 strDelimiter,
							 pEllipse->deltaDeg);
		}
		break;
		case ERavidGeometryTemplateType_LongLong:
		{
			CRavidEllipse<long long>* pEllipse = dynamic_cast<CRavidEllipse<long long>*>(pGeo);
			if(!pEllipse)
				break;

			strResult.Format(_T("%lld%s%lld%s%lld%s%lld%s%.3f%s%.3f%s%.3f"),
							 pEllipse->rpCenter.x, strSeparator, pEllipse->rpCenter.y,
							 strDelimiter,
							 pEllipse->radius1,
							 strDelimiter,
							 pEllipse->radius2,
							 strDelimiter,
							 pEllipse->angle,
							 strDelimiter,
							 pEllipse->startDeg,
							 strDelimiter,
							 pEllipse->deltaDeg);
		}
		break;
		case ERavidGeometryTemplateType_Float:
		{
			CRavidEllipse<float>* pEllipse = dynamic_cast<CRavidEllipse<float>*>(pGeo);
			if(!pEllipse)
				break;

			strResult.Format(_T("%.3f%s%.3f%s%.3f%s%.3f%s%.3f%s%.3f%s%.3f"),
							 pEllipse->rpCenter.x, strSeparator, pEllipse->rpCenter.y,
							 strDelimiter,
							 pEllipse->radius1,
							 strDelimiter,
							 pEllipse->radius2,
							 strDelimiter,
							 pEllipse->angle,
							 strDelimiter,
							 pEllipse->startDeg,
							 strDelimiter,
							 pEllipse->deltaDeg);
		}
		break;
		case ERavidGeometryTemplateType_Double:
		{
			CRavidEllipse<double>* pEllipse = dynamic_cast<CRavidEllipse<double>*>(pGeo);
			if(!pEllipse)
				break;

			strResult.Format(_T("%.7f%s%.7f%s%.7f%s%.7f%s%.7f%s%.7f%s%.7f"),
							 pEllipse->rpCenter.x, strSeparator, pEllipse->rpCenter.y,
							 strDelimiter,
							 pEllipse->radius1,
							 strDelimiter,
							 pEllipse->radius2,
							 strDelimiter,
							 pEllipse->angle,
							 strDelimiter,
							 pEllipse->startDeg,
							 strDelimiter,
							 pEllipse->deltaDeg);
		}
		break;
		default:
			break;
		}
	}
	while(false);

	return strResult;
}

CString CUtilCommon::ConvertRavidPolygonToString(CRavidGeometryArray * pGeoArray, CString strSeparator, CString strDelimiter, CString strShapeSeparator, CString strArraySeparator)
{
	CString strResult;
	strResult.Empty();
	do
	{
		int nArray = pGeoArray->GetCount();

		CString strShape;

		for(int i = 0; i < nArray; ++i)
		{
			ERavidGeometryShapeType eType = pGeoArray->GetAt(i)->GetShapeType();

			strShape.Empty();
			strShape.Format(_T("%d%s"), eType, strShapeSeparator);

			switch(eType)
			{
			case ERavidGeometryShapeType_Unknown:
				break;
			case ERavidGeometryShapeType_Point:
				break;
			case ERavidGeometryShapeType_Line:
				strResult += strShape;
				strResult += ConvertRavidLineToString(pGeoArray->GetAt(i), strSeparator, strDelimiter);
				break;
			case ERavidGeometryShapeType_Rectangle:
				break;
			case ERavidGeometryShapeType_Quadrangle:
				break;
			case ERavidGeometryShapeType_Circle:
				break;
			case ERavidGeometryShapeType_Ellipse:
				strResult += strShape;
				strResult += ConvertRavidEllipseToString(pGeoArray->GetAt(i), strSeparator, strDelimiter);
				break;
			case ERavidGeometryShapeType_Polygon:
				break;
			case ERavidGeometryShapeType_Array:
				break;
			default:
				break;
			}

			if(i < (nArray -1))
				strResult += strArraySeparator;
		}

	}
	while(false);

	return strResult;
}


bool CUtilCommon::ConvertStringToRavidPoint(CString strParam, CString strSeprator, CRavidPoint<int>* pResult)
{
	bool bReturn = false;
	do 
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strSeprator) != 2)
			break;

		if(sm.GetSplit(1).IsEmpty())
			break;

		pResult->x = _ttol(sm.GetSplit(0));
		pResult->y = _ttol(sm.GetSplit(1));

		bReturn = true;

	} while (false);

	return bReturn;
}


bool CUtilCommon::ConvertStringToRavidPoint(CString strParam, CString strSeprator, CRavidPoint<long long>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strSeprator) != 2)
			break;

		if(sm.GetSplit(1).IsEmpty())
			break;

		pResult->x = _ttoll(sm.GetSplit(0));
		pResult->y = _ttoll(sm.GetSplit(1));

		bReturn = true;

	}
	while(false);

	return bReturn;
}



bool CUtilCommon::ConvertStringToRavidPoint(CString strParam, CString strSeprator, CRavidPoint<float>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strSeprator) != 2)
			break;

		if(sm.GetSplit(1).IsEmpty())
			break;

		pResult->x = (float)_ttof(sm.GetSplit(0));
		pResult->y = (float)_ttof(sm.GetSplit(1));



		bReturn = true;

	}
	while(false);

	return bReturn;
}



bool CUtilCommon::ConvertStringToRavidPoint(CString strParam, CString strSeprator, CRavidPoint<double>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strSeprator) != 2)
			break;

		if(sm.GetSplit(1).IsEmpty())
			break;

		pResult->x = _ttof(sm.GetSplit(0));
		pResult->y = _ttof(sm.GetSplit(1));

		bReturn = true;

	}
	while(false);

	return bReturn;
}



bool CUtilCommon::ConvertStringToRavidLine(CString strParam, CString strSeprator, CString strDelimiter, CRavidLine<int>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(strDelimiter.IsEmpty())
			break;
		if(!pResult)
			break;

		int nPoint = 2;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nPoint)
			break;

		if(sm.GetSplit(nPoint - 1).IsEmpty())
			break;

		bReturn = true;
		
		for(int i = 0; i < nPoint; ++i)
		{
			bReturn &= ConvertStringToRavidPoint(sm.GetSplit(i), strSeprator, &pResult->rpPoints[i]);			
		}

	}
	while(false);

	return bReturn;
}



bool CUtilCommon::ConvertStringToRavidLine(CString strParam, CString strSeprator, CString strDelimiter, CRavidLine<long long>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(strDelimiter.IsEmpty())
			break;
		if(!pResult)
			break;

		int nPoint = 2;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nPoint)
			break;

		if(sm.GetSplit(nPoint - 1).IsEmpty())
			break;

		bReturn = true;

		for(int i = 0; i < nPoint; ++i)
		{
			bReturn &= ConvertStringToRavidPoint(sm.GetSplit(i), strSeprator, &pResult->rpPoints[i]);
		}

	}
	while(false);

	return bReturn;
}


bool CUtilCommon::ConvertStringToRavidLine(CString strParam, CString strSeprator, CString strDelimiter, CRavidLine<float>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(strDelimiter.IsEmpty())
			break;
		if(!pResult)
			break;

		int nPoint = 2;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nPoint)
			break;

		if(sm.GetSplit(nPoint - 1).IsEmpty())
			break;

		bReturn = true;

		for(int i = 0; i < nPoint; ++i)
		{
			bReturn &= ConvertStringToRavidPoint(sm.GetSplit(i), strSeprator, &pResult->rpPoints[i]);
		}

	}
	while(false);

	return bReturn;
}


bool CUtilCommon::ConvertStringToRavidLine(CString strParam, CString strSeprator, CString strDelimiter, CRavidLine<double>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(strDelimiter.IsEmpty())
			break;
		if(!pResult)
			break;

		int nPoint = 2;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nPoint)
			break;

		if(sm.GetSplit(nPoint - 1).IsEmpty())
			break;

		bReturn = true;

		for(int i = 0; i < nPoint; ++i)
		{
			bReturn &= ConvertStringToRavidPoint(sm.GetSplit(i), strSeprator, &pResult->rpPoints[i]);
		}

	}
	while(false);

	return bReturn;
}

bool CUtilCommon::ConvertStringToRavidRect(CString strParam, CString strSeprator, CRavidRect<int>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strSeprator) != 4)
			break;

		if(sm.GetSplit(3).IsEmpty())
			break;

		pResult->left = _ttol(sm.GetSplit(0));
		pResult->top = _ttol(sm.GetSplit(1));
		pResult->right = _ttol(sm.GetSplit(2));
		pResult->bottom = _ttol(sm.GetSplit(3));

		bReturn = true;

	}
	while(false);

	return bReturn;
}

bool CUtilCommon::ConvertStringToRavidRect(CString strParam, CString strSeprator, CRavidRect<long long>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strSeprator) != 4)
			break;

		if(sm.GetSplit(3).IsEmpty())
			break;

		pResult->left = _ttoll(sm.GetSplit(0));
		pResult->top = _ttoll(sm.GetSplit(1));
		pResult->right = _ttoll(sm.GetSplit(2));
		pResult->bottom = _ttoll(sm.GetSplit(3));

		bReturn = true;

	}
	while(false);

	return bReturn;
}


bool CUtilCommon::ConvertStringToRavidRect(CString strParam, CString strSeprator, CRavidRect<float>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strSeprator) != 4)
			break;

		if(sm.GetSplit(3).IsEmpty())
			break;

		pResult->left = (float)_ttof(sm.GetSplit(0));
		pResult->top = (float)_ttof(sm.GetSplit(1));
		pResult->right = (float)_ttof(sm.GetSplit(2));
		pResult->bottom = (float)_ttof(sm.GetSplit(3));

		bReturn = true;

	}
	while(false);

	return bReturn;
}


bool CUtilCommon::ConvertStringToRavidRect(CString strParam, CString strSeprator, CRavidRect<double>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strSeprator) != 4)
			break;

		if(sm.GetSplit(3).IsEmpty())
			break;

		pResult->left = _ttof(sm.GetSplit(0));
		pResult->top = _ttof(sm.GetSplit(1));
		pResult->right = _ttof(sm.GetSplit(2));
		pResult->bottom = _ttof(sm.GetSplit(3));

		bReturn = true;

	}
	while(false);

	return bReturn;
}

bool CUtilCommon::ConvertStringToRavidQuadangle(CString strParam, CString strSeprator, CString strDelimiter, CRavidQuadrangle<int>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(strDelimiter.IsEmpty())
			break;
		if(!pResult)
			break;

		int nPoint = 4;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nPoint)
			break;

		if(sm.GetSplit(nPoint - 1).IsEmpty())
			break;

		bReturn = true;

		for(int i = 0; i < nPoint; ++i)
		{
			bReturn &= ConvertStringToRavidPoint(sm.GetSplit(i), strSeprator, &pResult->rpPoints[i]);
		}

	}
	while(false);

	return bReturn;
}


bool CUtilCommon::ConvertStringToRavidQuadangle(CString strParam, CString strSeprator, CString strDelimiter, CRavidQuadrangle<long long>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(strDelimiter.IsEmpty())
			break;
		if(!pResult)
			break;

		int nPoint = 4;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nPoint)
			break;

		if(sm.GetSplit(nPoint - 1).IsEmpty())
			break;

		bReturn = true;

		for(int i = 0; i < nPoint; ++i)
		{
			bReturn &= ConvertStringToRavidPoint(sm.GetSplit(i), strSeprator, &pResult->rpPoints[i]);
		}

	}
	while(false);

	return bReturn;
}


bool CUtilCommon::ConvertStringToRavidQuadangle(CString strParam, CString strSeprator, CString strDelimiter, CRavidQuadrangle<float>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(strDelimiter.IsEmpty())
			break;
		if(!pResult)
			break;

		int nPoint = 4;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nPoint)
			break;

		if(sm.GetSplit(nPoint - 1).IsEmpty())
			break;

		bReturn = true;

		for(int i = 0; i < nPoint; ++i)
		{
			bReturn &= ConvertStringToRavidPoint(sm.GetSplit(i), strSeprator, &pResult->rpPoints[i]);
		}

	}
	while(false);

	return bReturn;
}


bool CUtilCommon::ConvertStringToRavidQuadangle(CString strParam, CString strSeprator, CString strDelimiter, CRavidQuadrangle<double>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(strDelimiter.IsEmpty())
			break;
		if(!pResult)
			break;

		int nPoint = 4;

		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nPoint)
			break;

		if(sm.GetSplit(nPoint - 1).IsEmpty())
			break;

		bReturn = true;

		for(int i = 0; i < nPoint; ++i)
		{
			bReturn &= ConvertStringToRavidPoint(sm.GetSplit(i), strSeprator, &pResult->rpPoints[i]);
		}

	}
	while(false);

	return bReturn;
}

bool CUtilCommon::ConvertStringToRavidCircle(CString strParam, CString strSeprator, CString strDelimiter, CRavidCircle<int>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		int nCount = 2;
		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nCount)
			break;

		if(sm.GetSplit((nCount-1)).IsEmpty())
			break;

		// P1 / radius....
		CUtilStringManager sm2;
		if(sm2.SetSplit(sm.GetSplit(0), strSeprator) != 2)
			break;
		if(sm2.GetSplit(1).IsEmpty())
			break;

		pResult->rpCenter.x = _ttol(sm2.GetSplit(0));
		pResult->rpCenter.y = _ttol(sm2.GetSplit(1));

		pResult->radius = _ttol(sm.GetSplit(1));

		bReturn = true;

	}
	while(false);

	return bReturn;
}


bool CUtilCommon::ConvertStringToRavidCircle(CString strParam, CString strSeprator, CString strDelimiter, CRavidCircle<long long>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		int nCount = 2;
		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nCount)
			break;

		if(sm.GetSplit((nCount - 1)).IsEmpty())
			break;

		// P1 / radius....
		CUtilStringManager sm2;
		if(sm2.SetSplit(sm.GetSplit(0), strSeprator) != 2)
			break;
		if(sm2.GetSplit(1).IsEmpty())
			break;

		pResult->rpCenter.x = _ttoll(sm2.GetSplit(0));
		pResult->rpCenter.y = _ttoll(sm2.GetSplit(1));

		pResult->radius = _ttoll(sm.GetSplit(1));

		bReturn = true;

	}
	while(false);

	return bReturn;
}



bool CUtilCommon::ConvertStringToRavidCircle(CString strParam, CString strSeprator, CString strDelimiter, CRavidCircle<float>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		int nCount = 2;
		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nCount)
			break;

		if(sm.GetSplit((nCount - 1)).IsEmpty())
			break;

		// P1 / radius....
		CUtilStringManager sm2;
		if(sm2.SetSplit(sm.GetSplit(0), strSeprator) != 2)
			break;
		if(sm2.GetSplit(1).IsEmpty())
			break;

		pResult->rpCenter.x = (float)_ttof(sm2.GetSplit(0));
		pResult->rpCenter.y = (float)_ttof(sm2.GetSplit(1));

		pResult->radius = (float)_ttof(sm.GetSplit(1));

		bReturn = true;

	}
	while(false);

	return bReturn;
}


bool CUtilCommon::ConvertStringToRavidCircle(CString strParam, CString strSeprator, CString strDelimiter, CRavidCircle<double>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		int nCount = 2;
		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nCount)
			break;

		if(sm.GetSplit((nCount - 1)).IsEmpty())
			break;

		// P1 / radius....
		CUtilStringManager sm2;
		if(sm2.SetSplit(sm.GetSplit(0), strSeprator) != 2)
			break;
		if(sm2.GetSplit(1).IsEmpty())
			break;

		pResult->rpCenter.x = _ttof(sm2.GetSplit(0));
		pResult->rpCenter.y = _ttof(sm2.GetSplit(1));

		pResult->radius = _ttof(sm.GetSplit(1));

		bReturn = true;

	}
	while(false);

	return bReturn;
}

bool CUtilCommon::ConvertStringToRavidEllipse(CString strParam, CString strSeprator, CString strDelimiter, CRavidEllipse<int>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		// P1 / radius1 / radius2 / angle / startDeg / deltaDeg
		int nCount = 6;
		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nCount)
			break;

		if(sm.GetSplit((nCount - 1)).IsEmpty())
			break;
		
		CUtilStringManager sm2;
		if(sm2.SetSplit(sm.GetSplit(0), strSeprator) != 2)
			break;
		if(sm2.GetSplit(1).IsEmpty())
			break;

		pResult->rpCenter.x = _ttol(sm2.GetSplit(0));
		pResult->rpCenter.y = _ttol(sm2.GetSplit(1));

		pResult->radius1 = _ttol(sm.GetSplit(1));
		pResult->radius2 = _ttol(sm.GetSplit(2));

		pResult->angle = _ttof(sm.GetSplit(3));
		pResult->startDeg = _ttof(sm.GetSplit(4));
		pResult->deltaDeg = _ttof(sm.GetSplit(5));

		bReturn = true;

	}
	while(false);

	return bReturn;
}

bool CUtilCommon::ConvertStringToRavidEllipse(CString strParam, CString strSeprator, CString strDelimiter, CRavidEllipse<long long>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		// P1 / radius1 / radius2 / angle / startDeg / deltaDeg
		int nCount = 6;
		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nCount)
			break;

		if(sm.GetSplit((nCount - 1)).IsEmpty())
			break;

		CUtilStringManager sm2;
		if(sm2.SetSplit(sm.GetSplit(0), strSeprator) != 2)
			break;
		if(sm2.GetSplit(1).IsEmpty())
			break;

		pResult->rpCenter.x = _ttoll(sm2.GetSplit(0));
		pResult->rpCenter.y = _ttoll(sm2.GetSplit(1));

		pResult->radius1 = _ttoll(sm.GetSplit(1));
		pResult->radius2 = _ttoll(sm.GetSplit(2));

		pResult->angle = _ttof(sm.GetSplit(3));
		pResult->startDeg = _ttof(sm.GetSplit(4));
		pResult->deltaDeg = _ttof(sm.GetSplit(5));

		bReturn = true;

	}
	while(false);

	return bReturn;
}


bool CUtilCommon::ConvertStringToRavidEllipse(CString strParam, CString strSeprator, CString strDelimiter, CRavidEllipse<float>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		// P1 / radius1 / radius2 / angle / startDeg / deltaDeg
		int nCount = 6;
		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nCount)
			break;

		if(sm.GetSplit((nCount - 1)).IsEmpty())
			break;

		CUtilStringManager sm2;
		if(sm2.SetSplit(sm.GetSplit(0), strSeprator) != 2)
			break;
		if(sm2.GetSplit(1).IsEmpty())
			break;

		pResult->rpCenter.x = (float)_ttof(sm2.GetSplit(0));
		pResult->rpCenter.y = (float)_ttof(sm2.GetSplit(1));

		pResult->radius1 = (float)_ttof(sm.GetSplit(1));
		pResult->radius2 = (float)_ttof(sm.GetSplit(2));

		pResult->angle = _ttof(sm.GetSplit(3));
		pResult->startDeg = _ttof(sm.GetSplit(4));
		pResult->deltaDeg = _ttof(sm.GetSplit(5));

		bReturn = true;

	}
	while(false);

	return bReturn;
}



bool CUtilCommon::ConvertStringToRavidEllipse(CString strParam, CString strSeprator, CString strDelimiter, CRavidEllipse<double>* pResult)
{
	bool bReturn = false;
	do
	{
		if(strParam.IsEmpty())
			break;
		if(strSeprator.IsEmpty())
			break;
		if(!pResult)
			break;

		// P1 / radius1 / radius2 / angle / startDeg / deltaDeg
		int nCount = 6;
		CUtilStringManager sm;
		if(sm.SetSplit(strParam, strDelimiter) != nCount)
			break;

		if(sm.GetSplit((nCount - 1)).IsEmpty())
			break;

		CUtilStringManager sm2;
		if(sm2.SetSplit(sm.GetSplit(0), strSeprator) != 2)
			break;
		if(sm2.GetSplit(1).IsEmpty())
			break;

		pResult->rpCenter.x = _ttof(sm2.GetSplit(0));
		pResult->rpCenter.y = _ttof(sm2.GetSplit(1));

		pResult->radius1 = _ttof(sm.GetSplit(1));
		pResult->radius2 = _ttof(sm.GetSplit(2));

		pResult->angle = _ttof(sm.GetSplit(3));
		pResult->startDeg = _ttof(sm.GetSplit(4));
		pResult->deltaDeg = _ttof(sm.GetSplit(5));

		bReturn = true;

	}
	while(false);

	return bReturn;
}

bool CUtilCommon::ConvertStringToRavidPolygon(CString strParam, CString strSeparator, CString strDelimiter, CString strShapeSeparator, CString strArraySeparator, CRavidGeometryArray * pResult)
{
	bool bReturn = false;
	do 
	{
		if(strParam.IsEmpty())
			break;
		if(strSeparator.IsEmpty())
			break;
		if(strDelimiter.IsEmpty())
			break;
		if(strShapeSeparator.IsEmpty())
			break;
		if(strArraySeparator.IsEmpty())
			break;
		if(!pResult)
			break;

		CUtilStringManager sm1;
		int nArray = (int)sm1.SetSplit(strParam, strArraySeparator);
		if(!nArray)
			break;

		for(int i = 0; i < nArray; ++i)
		{
			CUtilStringManager sm2;
			if(sm2.SetSplit(sm1.GetSplit(i), strShapeSeparator) != 2)
				break;
			if(sm2.GetSplit(1).IsEmpty())
				break;

			int nShape = _ttol(sm2.GetSplit(0));

			switch(nShape)
			{
				case ERavidGeometryShapeType_Unknown:
					break;
				case ERavidGeometryShapeType_Point:
					break;
				case ERavidGeometryShapeType_Line:
					{
						CRavidLine<double> rLine;
						if(ConvertStringToRavidLine(sm2.GetSplit(1), strSeparator, strDelimiter, &rLine))
						{
							pResult->Add(&rLine);
						}
					}
					break;
				case ERavidGeometryShapeType_Rectangle:
					break;
				case ERavidGeometryShapeType_Quadrangle:
					break;
				case ERavidGeometryShapeType_Circle:
					break;
				case ERavidGeometryShapeType_Ellipse:
					{
						CRavidEllipse<double> rE;
						if(ConvertStringToRavidEllipse(sm2.GetSplit(1), strSeparator, strDelimiter, &rE))
						{
							pResult->Add(&rE);
						}
					}
					break;
				case ERavidGeometryShapeType_Polygon:
					break;
				case ERavidGeometryShapeType_Array:
					break;
				default:
					break;
			}
		}


		if(!pResult->GetCount())
			break;


		bReturn = true;

	} while (false);

	return bReturn;
}

const CString & CUtilCommon::GetRootPath()
{
	// TODO: 여기에 반환 구문을 삽입합니다.

	static CString strTemp;

	if(strTemp.IsEmpty())
	{
		GetModuleFileName(NULL, strTemp.GetBuffer(MAX_PATH), MAX_PATH);
		strTemp.ReleaseBuffer();
		strTemp = strTemp.Left(strTemp.ReverseFind('\\'));
		strTemp = strTemp.Left(strTemp.ReverseFind('\\'));
	}

	return strTemp;
}

