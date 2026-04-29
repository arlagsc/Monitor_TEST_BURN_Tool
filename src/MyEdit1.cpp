// MyEdit1.cpp : implementation file
//

#include "stdafx.h"
#include "COMM.h"
#include "MyEdit1.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMyEdit1

CMyEdit1::CMyEdit1()
{
}

CMyEdit1::~CMyEdit1()
{
}


BEGIN_MESSAGE_MAP(CMyEdit1, CEdit)
	//{{AFX_MSG_MAP(CMyEdit1)
	ON_WM_MOUSEMOVE()
	ON_WM_SETFOCUS()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMyEdit1 message handlers

void CMyEdit1::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
//		CWnd *pPicCtrl = GetDlgItem(IDC_EDIT_MANUL_SEND);
	CRect rc;
	GetWindowRect(&rc);
//	ClientToScreen(&rc);
	ScreenToClient(&rc);
	
	if(rc.PtInRect(point))
	{
		CString help;
		GetLine(0, help.GetBuffer(100) ); 
		//GetDlgItemText(IDC_BTN_MANUAL,help);//IDC_EDIT_MANUL_SEND
		if(help == "")
		{
			//SetDlgItemText(IDC_EDIT_MANUL_SEND,"ƒ¨»œ∑¢ÀÕ≤‚ ‘Ω≈±æ√¸¡Ó")
			//SetWindowText("ƒ¨»œ∑¢ÀÕ≤‚ ‘Ω≈±æ√¸¡Ó");//,rc,DT_LEFT );
		}
	}
	CEdit::OnMouseMove(nFlags, point);
}

void CMyEdit1::OnSetFocus(CWnd* pOldWnd) 
{
	CEdit::OnSetFocus(pOldWnd);
/*	CString help;
    GetWindowText(help);
    if(help == "ƒ¨»œ∑¢ÀÕ≤‚ ‘Ω≈±æ√¸¡Ó")
		SetWindowText("");	
	// TODO: Add your message handler code here
*/	
}
