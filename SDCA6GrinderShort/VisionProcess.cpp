#include "stdafx.h"
#include "VisionProcess.h"

bool ProcessLineGauge(
	OUT CAlgOevLineGauge& lineGaugeObj,
	OUT float& fScore,
	OUT float& fMeasureAngle,
	OUT DPOINT&	dpMeasuredCneter,
	OUT unsigned long& lNumSamples,
	OUT unsigned long& lNumValidSamples,
	OUT std::vector<DPOINT>* pVctPoints,
	OUT SLine& MeasureLine,
	IN CImageInfo* pImgInfo,
	IN const float& fThreshold, 
	IN const bool& bKnownAngle,
	IN const float& fNumFilteringPass,
	IN const float& fSamplingStep,
	IN const unsigned long& ulSmoothing,
	IN const unsigned long& ulThickness,
	IN const unsigned long& ulMinAmplitude,
	IN const unsigned long& ulThreshold,
	IN const ETransitionChoice& eChoice,
	IN const float& fTolerance,
	IN const float& fLength,
	IN const float& fAngle,
	IN const ETransitionType& eType,
	IN const float& fX,
	IN const float& fY
	)
{
	lineGaugeObj.SetFilteringThreshold(fThreshold);
	lineGaugeObj.SetKnownAngle(bKnownAngle);
	lineGaugeObj.SetNumFilteringPasses((unsigned long)fNumFilteringPass);
	lineGaugeObj.SetSamplingStep(fSamplingStep);
	lineGaugeObj.SetSmoothing(ulSmoothing);
	lineGaugeObj.SetThickness(ulThickness);
	lineGaugeObj.SetMinAmplitude(ulMinAmplitude);
	lineGaugeObj.SetThreshold(ulThreshold);
	lineGaugeObj.SetTransitionChoice(eChoice);
	lineGaugeObj.SetTolerance(fTolerance);
	lineGaugeObj.SetLength(fLength);
	lineGaugeObj.SetAngle(fAngle);
	lineGaugeObj.SetTransitionType(eType);
	lineGaugeObj.SetCenterXY(fX, fY);

	lineGaugeObj.Measure(pImgInfo);

	////////////////////////////////////////////////////////////////////
	//result
	fScore = lineGaugeObj.GetScore();
	fMeasureAngle = lineGaugeObj.GetMeasuredAngle();
	dpMeasuredCneter = lineGaugeObj.GetMeasuredCenter();
	lNumSamples = lineGaugeObj.GetNumSamples();
	lNumValidSamples = lineGaugeObj.GetNumValidSamples();

	if (pVctPoints != nullptr)
	{
		pVctPoints->clear();
		lineGaugeObj.GetMeasuredValidPoints(pVctPoints, false);
	}

	MeasureLine = lineGaugeObj.GetMeasuredLine();
	////////////////////////////////////////////////////////////////////

	return true;
}