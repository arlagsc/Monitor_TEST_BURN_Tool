#if !defined(AFX_CFGDLG_H__1932DA84_4518_48F4_A784_C24EA42FFD0C__INCLUDED_)
#define AFX_CFGDLG_H__1932DA84_4518_48F4_A784_C24EA42FFD0C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CfgDlg.h : header file
//
#include "MyListCtrl.h"

/////////////////////////////////////////////////////////////////////////////
// CCfgDlg dialog
class CCfgDlg : public CDialog
{
// Construction
public:
	void ParseCmd();
	int String2Hex(CString str, CByteArray &senddata);
	CCfgDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CCfgDlg)
	enum { IDD = IDD_DIALOG_CONFIG };
	CStatic	m_StaticPathFile;
	CMyListCtrl	m_ListCfg;
	int nListItem;
	CString m_TestID;
	CString m_TestBoard;
	CString m_TestCh;
	CString m_TestIR;
	CString m_TestDelay;
	CString m_TestCmd;
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCfgDlg)
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CCfgDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnRclickListConfig(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnUpdateInsertCopy(CCmdUI* pCmdUI);
	afx_msg void OnUpdateInsertEmpty(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDelete(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CFGDLG_H__1932DA84_4518_48F4_A784_C24EA42FFD0C__INCLUDED_)
