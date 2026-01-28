/*=============================================================================

  DEBUG MODULE
  
  FILE: Dbg.h
  
  DESCRIPTION

	Debug module definition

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


#ifndef _DBG_H_
#define _DBG_H_

#define _DBGPRINT_
/*=============================================================================
  HEADER INCLUSION
=============================================================================*/

/*=============================================================================
  MACRO DEFINITION
=============================================================================*/
#ifdef _DBGPRINT_
#define DBGINIT			Dbg_Init
#define DBGCLOSE		Dbg_Close
#define DBGPRINT		Dbg_Print
#else
#define DBGINIT(a)			{}
#define DBGCLOSE()		{}
#define DBGPRINT(a)		{}
#endif

/*=============================================================================
  EXTERNALIZED FUNCION DEFINITION
=============================================================================*/

typedef void*  mcxt;  //module context


#if defined(__cplusplus)
extern "C"
{
#endif



void Dbg_Init(mcxt pCxt);
void Dbg_Print(LPCTSTR szFormat,...);
void Dbg_Close(void);

#if defined(__cplusplus)
}
#endif

#endif //_DBG_H_


/*=============================================================================
  EXTERNALIZED FUNCTION DESCRPTIONS
=============================================================================*/
/*-----------------------------------------------------------------------------

  FUNCTION
  
    Dbg_init()

  DESCRIPTION

    Initialize debug module

  PARAMETERS
  
    void Dbg_Init(mcxt pCxt);

       pCxt [in] : Context for debug initialization
                     ** In window, you must set cxt with Window Handle (HWND).

  RETURN VALUE

    None

-----------------------------------------------------------------------------*/
/*-----------------------------------------------------------------------------

  FUNCTION
  
    Dbg_close()

  DESCRIPTION

    Close debug module

  PARAMETERS
  
    None

  RETURN VALUE

    None

-----------------------------------------------------------------------------*/
/*-----------------------------------------------------------------------------

  FUNCTION
  
    Dbg_print()

  DESCRIPTION

    Print formatted output to the standard output stream(Debug window).

  PARAMETERS
  
    void Dbg_Print(const char* szFormat,...);

      szFormat [in] : Formatted string
                    ** Same to printf(..)

  RETURN VALUE

    None

-----------------------------------------------------------------------------*/

/*--- END OF Dbg.h ---*/
