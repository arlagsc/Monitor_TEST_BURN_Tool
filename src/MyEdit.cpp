// MyEdit.cpp : implementation file
//

#include "stdafx.h"
#include "MyEdit.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMyEdit

CMyEdit::CMyEdit()
{
	//Initialize   data   members   .  
	m_clrText  = RGB(0, 0, 0);   //yellow   text  
	m_clrBkgnd = RGB(255, 255, 255);   //   blue   background  
	m_brBkgnd.CreateSolidBrush(m_clrBkgnd);  
	//m_font.CreatePointFont(100, "宋体");
}

CMyEdit::~CMyEdit()
{
}


BEGIN_MESSAGE_MAP(CMyEdit, CEdit)
	//{{AFX_MSG_MAP(CMyEdit)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR_REFLECT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMyEdit message handlers

void CMyEdit::OnPaint() 
{
	//CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here

		//SetFont(&m_font);
		CEdit::OnPaint();

//	dc.SetTextColor(RGB(255, 0, 0));
	
	// Do not call CEdit::OnPaint() for painting messages
}

HBRUSH CMyEdit::CtlColor(CDC* pDC, UINT nCtlColor) 
{
	// TODO: Change any attributes of the DC here
	pDC->SetTextColor(m_clrText);   // text
	pDC->SetBkColor(m_clrBkgnd);   // text bkgnd
	//pDC->SelectObject(&m_font); 

	//return m_brush ;    
	
	// TODO: Return a non-NULL brush if the parent's handler should not be called
	return m_brBkgnd;
	//return NULL;
}

void CMyEdit::SetTextColor(COLORREF clrText)
{
	m_clrText = clrText;
}

void CMyEdit::SetBackground(COLORREF clrBackground)
{
	m_clrBkgnd = clrBackground;
	//m_brBkgnd.CreateSolidBrush(clrBackground); 
}

MyRecEdit::MyRecEdit()
{
	//m_clrText  = RGB(255, 255, 0);   //yellow   text  //ly_update_去除板二的黄字
	//m_clrBkgnd = RGB(127, 255, 212);   
	//m_clrBkgnd = RGB(25, 25, 150); //   blue   background  //ly_update_去除板二的蓝底
	//m_clrBkgnd = RGB(106, 90, 205);
	//m_clrBkgnd = RGB(255, 97, 0);   //   blue   background  
#ifdef _DEBUG
	;
#else
	m_brBkgnd.CreateSolidBrush(m_clrBkgnd);  
#endif
	//m_brBkgnd.CreateSolidBrush(m_clrBkgnd);  
}
