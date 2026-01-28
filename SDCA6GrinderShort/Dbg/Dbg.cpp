/*=============================================================================

  DEBUG MODULE
  
  FILE: Dbg.c
  
  DESCRIPTION

	Debug module implementation

  FLATFORM

    Windows 98/NT/2000/XP

  EXTERNALIZED FUNCTIONS

    Dbg_Init(): initialize the debug module
    Dbg_Close(): close the debug module
    Dbg_Print(): print a formatted string to debug window

  Copyright (c) DISSEM. All rights reserved.
  
=============================================================================*/
/*=============================================================================

  EDIT HISTORY

  ---------  -------  -------------------------------------------------------
    when       who       what, where, why
  ---------  -------  -------------------------------------------------------
   11/17/02   nso4th    Initial version
   03/03/03   nso4th    Release 1.0
   01/02/04   nso4th    Change Naming-Convention & Clean-Up
    
=============================================================================*/

/*=============================================================================
  HEADER INCLUSION
=============================================================================*/
#include "stdafx.h"
#include "Dbg.h"

/*----------------------------------------------------------------------------------
  LOCAL VARIABLES
----------------------------------------------------------------------------------*/
#define 		DBG_MAXLEN			2048
static boolean	gDbgInit = FALSE;
static HWND		gDbgHwnd = NULL;
static wchar_t		gDbgBuf[DBG_MAXLEN];
static CRITICAL_SECTION	dbgCS;


/*----------------------------------------------------------------------------------
  LOCAL FUNCTION DEFINITION
----------------------------------------------------------------------------------*/
static BOOL __stdcall dbgw_handler(DWORD type);

/*----------------------------------------------------------------------------------
  EXTERNALIZED FUNCTION IMPLEMENTATION
----------------------------------------------------------------------------------*/

/* Initialize */
void Dbg_Init(mcxt pCxt)
{
	HWND	hWnd;
		
	if(pCxt == NULL)
	{
		hWnd = GetActiveWindow();  //It has problem
	}
	else
	{
		hWnd = (HWND)pCxt;
	}
	
	if(!gDbgInit)
	{
		if(AllocConsole())
		{		
			if(!SetConsoleCtrlHandler((PHANDLER_ROUTINE)dbgw_handler, TRUE))
			{
				return;
			}
			if(InitializeCriticalSectionAndSpinCount(&dbgCS, 0x00020000) == FALSE)
			{
				return;
			}
			
			gDbgHwnd = (HWND)hWnd;
			gDbgInit = TRUE;
			return;
		}
	}

	return;
}

/* close */
void Dbg_Close(void)
{
	if(gDbgInit)
	{
		FreeConsole();
		gDbgInit = FALSE;

		DeleteCriticalSection(&dbgCS);
		return;
	}
	return;
}

/* formatted string out */
void Dbg_Print(LPCTSTR szFormat,...)
{
	DWORD	fwrite;
	va_list	args;

	if(gDbgInit)
	{
	EnterCriticalSection(&dbgCS);
	
		//Make buffer
		va_start(args, szFormat);
		_vsnwprintf_s(gDbgBuf, sizeof(gDbgBuf) + 1, szFormat, args);
		va_end(args);

		//Display
		WriteConsole(GetStdHandle(STD_OUTPUT_HANDLE), gDbgBuf, \
				(DWORD)wcslen(gDbgBuf), &fwrite, NULL);
		//WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), gDbgBuf, \
		//		(DWORD)wcslen(gDbgBuf), &fwrite, NULL);
		
	LeaveCriticalSection(&dbgCS);

	}
}

/*----------------------------------------------------------------------------------
  LOCAL FUNCTION IMPLEMENTATION
----------------------------------------------------------------------------------*/
BOOL __stdcall dbgw_handler(DWORD type)
{
	switch(type)
	{ 
	case CTRL_C_EVENT:
	case CTRL_CLOSE_EVENT:
	{
		if(gDbgHwnd)
		{
			gDbgInit = FALSE;
			SendMessage(gDbgHwnd, WM_CLOSE, 0, 0);
			Sleep(500);
		}
		return	TRUE;
	}
	case CTRL_BREAK_EVENT:
	case CTRL_LOGOFF_EVENT:
	case CTRL_SHUTDOWN_EVENT:		
	default:
		return FALSE;
	}
	return	TRUE;
} 

/*
#include <windows.h>
#include <iostream>

int main() {
	// Get the handle for the standard output (console)
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	if (hConsole == INVALID_HANDLE_VALUE) {
		std::cerr << "Error getting console handle" << std::endl;
		return 1;
	}

	// Set the text color to red
	SetConsoleTextAttribute(hConsole, FOREGROUND_RED);

	// Print colored text
	std::cout << "This is red text in Command Prompt!" << std::endl;

	// Reset the text color to default (white on black)
	SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

	return 0;
}
*/

/*--- END OF Dbg.c ---*/
