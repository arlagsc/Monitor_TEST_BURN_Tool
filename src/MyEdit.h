#if !defined(AFX_MYEDIT_H__1B2877AB_E869_4F25_81C2_48783FE7CD73__INCLUDED_)
#define AFX_MYEDIT_H__1B2877AB_E869_4F25_81C2_48783FE7CD73__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MyEdit.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMyEdit window

class CMyEdit : public CEdit
{
// Construction
public:
	CMyEdit();

// Attributes
//public:

// Operations
//public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMyEdit)
	//}}AFX_VIRTUAL

// Implementation
//public:
	void SetBackground(COLORREF);
	void SetTextColor(COLORREF clrText);
	virtual ~CMyEdit();

protected:
	//CFont m_font;
	COLORREF m_clrText; //   foreground   color  
	COLORREF m_clrBkgnd; //background   color  
	CBrush	m_brBkgnd; //background   brush

	// Generated message map functions
protected:
	//{{AFX_MSG(CMyEdit)
	afx_msg void OnPaint();
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

class MyRecEdit : public CMyEdit
{
public:
	MyRecEdit();
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MYEDIT_H__1B2877AB_E869_4F25_81C2_48783FE7CD73__INCLUDED_)
