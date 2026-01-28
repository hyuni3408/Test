#pragma once

#include "VAlgorithmCls/AlgBase.h"
#include "VAlgorithmCls/AlgOevBase.h"
#include "VAlgorithmCls/AlgOevFind.h"
#include "VAlgorithmCls/AlgOevBlobSingle.h"
#include "VAlgorithmCls/AlgOevCircleGauge.h"
#include "VAlgorithmCls/AlgOevImage.h"
#include "VAlgorithmCls/AlgOevInitializer.h"
#include "VAlgorithmCls/AlgOevInitializer.h"
#include "VAlgorithmCls/AlgOevLineGauge.h"

extern bool ProcessLineGauge(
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
);
