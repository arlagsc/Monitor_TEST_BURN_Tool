#if !defined(AFX_MYEDIT1_H__C652ED75_C854_426F_81F3_328C9EB79CE1__INCLUDED_)
#define AFX_MYEDIT1_H__C652ED75_C854_426F_81F3_328C9EB79CE1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MyEdit1.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMyEdit1 window

class CMyEdit1 : public CEdit
{
// Construction
public:
	CMyEdit1();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMyEdit1)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMyEdit1();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMyEdit1)
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MYEDIT1_H__C652ED75_C854_426F_81F3_328C9EB79CE1__INCLUDED_)
