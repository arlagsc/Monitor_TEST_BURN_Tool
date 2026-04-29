// COMM.h : main header file for the COMM application
//

#if !defined(AFX_COMM_H__01AB77F6_DCE0_4017_BD5F_8A052E61B67D__INCLUDED_)
#define AFX_COMM_H__01AB77F6_DCE0_4017_BD5F_8A052E61B67D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CCOMMApp:
// See COMM.cpp for the implementation of this class
//

class CCOMMApp : public CWinApp
{
public:
	CCOMMApp();
	CString cstrCfgFile;
    void *pDlg;                   // ***** 生成指向运用程序类的指针*****

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCOMMApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CCOMMApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMM_H__01AB77F6_DCE0_4017_BD5F_8A052E61B67D__INCLUDED_)
