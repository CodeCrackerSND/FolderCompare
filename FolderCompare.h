// FolderCompare.h : main header file for the FOLDERCOMPARE application
//

#if !defined(AFX_FOLDERCOMPARE_H__2A98088F_9A33_4C84_B79D_4583796F87AD__INCLUDED_)
#define AFX_FOLDERCOMPARE_H__2A98088F_9A33_4C84_B79D_4583796F87AD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CFolderCompareApp:
// See FolderCompare.cpp for the implementation of this class
//

class CFolderCompareApp : public CWinApp
{
public:
	CFolderCompareApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFolderCompareApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CFolderCompareApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FOLDERCOMPARE_H__2A98088F_9A33_4C84_B79D_4583796F87AD__INCLUDED_)
