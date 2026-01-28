
// stdafx.h : 자주 사용하지만 자주 변경되지는 않는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이 
// 들어 있는 포함 파일입니다.

#pragma once

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // 거의 사용되지 않는 내용은 Windows 헤더에서 제외합니다.
#endif

#include "targetver.h"

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      // 일부 CString 생성자는 명시적으로 선언됩니다.

// MFC의 공통 부분과 무시 가능한 경고 메시지에 대한 숨기기를 해제합니다.
#define _AFX_ALL_WARNINGS

#include <afxwin.h>         // MFC 핵심 및 표준 구성 요소입니다.
#include <afxext.h>         // MFC 확장입니다.





#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>           // Internet Explorer 4 공용 컨트롤에 대한 MFC 지원입니다.
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>             // Windows 공용 컨트롤에 대한 MFC 지원입니다.
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxcontrolbars.h>     // MFC의 리본 및 컨트롤 막대 지원

#include <gdiplus.h>
using namespace Gdiplus;
#pragma comment (lib,"Gdiplus.lib")
//#pragma comment (lib,"Concurrency.lib")

#include <utility>
#include <concurrent_unordered_map.h>

#include<mmsystem.h>
#pragma comment(lib,"winmm.lib")
#include <xstring>

#include "Ravid.h"

#include "JHBiscuit.h"

#include "Open_eVision_1_2.h"
using namespace Euresys::Open_eVision_1_2;
#include "VDefinitionCls/Definition.h"

//#define DF_SIMUL_SAVE
#define DF_PG_SHORT

using namespace Ravid;
using namespace Ravid::Framework;
using namespace Ravid::Device;
using namespace Ravid::Algorithms;
using namespace Ravid::Mathematics;
using namespace Ravid::Miscellaneous;
//////////////////////////////////////////////////////////////////////////
// Util
#include "UtilClass/UtilLog.h"
#include "UtilClass/CtrlLabel.h"
#include "UtilClass/CtrlGradientButton.h"
#include "UtilClass/UtilCommFuncFile.h"
#include "UtilErrLog.h"
#include "UtilClass/MVCsvFile.h"

#include "Definition.h"
#include "InspectDefine.h"
#include "CustomException.h"


#include "FormViewMain.h"
#include "FormViewTop.h"
//#include "FormViewBar.h"
#include "CDlgImageView.h"
#include "CDlgEasyTool.h"

#include "SequenceMain.h"
#include "SequenceCam.h"
//#include "ImageViewMain.h"
#include "CImageViewCustom.h"
#include "CImageLiveView.h"

#include "EventHandlerMain.h"

#include "RavidTreeViewEx_Def.h"
#include "RavidTreeViewEx.h"
//////////////////////////////////////////////////////////////////////////
// Component

#include "TcpPacket.h"
#include "LightCtrl.h"
#include "ModelCtrl.h"

//////////////////////////////////////////////////////////////////////////
// DBG`
#include "Dbg/dbg.h"


#include "SDCA6GrinderShort.h"
//////////////////////////////////////////////////////////////////////////
extern CSDCA6GrinderShort theApp;

