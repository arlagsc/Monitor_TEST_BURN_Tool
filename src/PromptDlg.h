#if !defined(AFX_PROMPTDLG_H__93138DC5_D5AC_4D50_A8FE_ACE1F9DEE901__INCLUDED_)
#define AFX_PROMPTDLG_H__93138DC5_D5AC_4D50_A8FE_ACE1F9DEE901__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PromptDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPromptDlg dialog

class CPromptDlg : public CDialog
{
// Construction
public:
	void Show(CString strText, BOOL bSucc = true);
	CPromptDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPromptDlg)
	enum { IDD = IDD_DIALOG_PROMPT };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPromptDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPromptDlg)
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	BOOL m_bSucc;  //true: ³É¹¦
	CString m_strText;
	CBrush m_brush;
	CFont m_font;

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROMPTDLG_H__93138DC5_D5AC_4D50_A8FE_ACE1F9DEE901__INCLUDED_)
