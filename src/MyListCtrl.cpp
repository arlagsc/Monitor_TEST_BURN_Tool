// MyListCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "COMM.h"
#include "MyListCtrl.h"

#include "TestIdMap.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMyListCtrl


IdMapBuf Idmapbuf;

CMyListCtrl::CMyListCtrl()
{
}

CMyListCtrl::~CMyListCtrl()
{
}


BEGIN_MESSAGE_MAP(CMyListCtrl, CListCtrl)
	//{{AFX_MSG_MAP(CMyListCtrl)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_LBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMyListCtrl message handlers
static void CALLBACK TimerProc(HWND hwnd,UINT uMsg,UINT_PTR idEvent,DWORD dwTime);//头文件中定义的

void CALLBACK TimerProc(HWND hwnd,UINT uMsg,UINT_PTR idEvent, DWORD dwTime)
{
	CString cstrCombo,cstrList;
	CMyListCtrl *pMyListCtrl = (CMyListCtrl *)CMyListCtrl::FromHandle(hwnd);

	if(pMyListCtrl->m_Row != -1)
	{
		if(pMyListCtrl->m_Combox.m_hWnd != NULL)
			pMyListCtrl->m_Combox.GetWindowText(cstrCombo);
		cstrList = pMyListCtrl->GetItemText(pMyListCtrl->m_Row, pMyListCtrl->m_Col);
		if(cstrCombo != cstrList)
		{
			if((pMyListCtrl->m_Col == TEST_ITEM_ID)&&(cstrCombo.GetLength() < 2))
			{
				return;			
			}
			if((pMyListCtrl->m_Col == TEST_ITEM_IR)&&(cstrCombo.GetLength() < 6))
			{
				return;			
			}
			pMyListCtrl->SetItemText(pMyListCtrl->m_Row, pMyListCtrl->m_Col, cstrCombo);
			pMyListCtrl->UpdateCmd(pMyListCtrl->m_Row);
			if(pMyListCtrl->m_Combox.m_hWnd != NULL)
				pMyListCtrl->m_Combox.ShowWindow(0);
			KillTimer(hwnd,1);
		}
	}
}

void CMyListCtrl::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	LVHITTESTINFO hi;
	hi.pt = point;

	if(SubItemHitTest(&hi) != -1 )
	{
		m_Row = hi.iItem;
		m_Col = hi.iSubItem;
		if(m_Combox.m_hWnd == NULL)
		{
			RECT rect;
			rect.left = rect.top = 0;
			rect.bottom = 20;
			rect.right = 100;
			m_Combox.Create( WS_CHILD | WS_VISIBLE| WS_VSCROLL| ES_WANTRETURN  | CBS_DISABLENOSCROLL| CBS_DROPDOWN, rect, this, IDC_MY_LIST_EDITBOX);
			set_DropDownSize(m_Combox,20);
			m_Combox.SetFont(this->GetFont(), FALSE);
		}
		int iCursor,iStart=0;
		CString cstrTest;
		m_Combox.ResetContent();
		vector<TestIdMap>::iterator iter;

		switch(m_Col)
		{
			case TEST_ITEM_ID:
				/*for(iCursor=0;iCursor<sizeof(aTestIdDesc)/sizeof(TestIdDesc);iCursor++)
				{
					cstrTest.Format("%s,%s",aTestIdDesc[iCursor].szTestId,aTestIdDesc[iCursor].szTestDesc);
					m_Combox.AddString(cstrTest);
				}
				*/
				
				
				for(iter = Idmapbuf.idmapbuf.begin();iter != Idmapbuf.idmapbuf.end();iter++)
				{
					cstrTest.Format("%x,%s",iter->testID,iter->name);
					m_Combox.AddString(cstrTest);
				}
				
				break;
			case TEST_ITEM_BOARD:
				for(iCursor=0;iCursor<2;iCursor++)
					m_Combox.AddString(aTestBoard[iCursor]);
				break;
			case TEST_ITEM_CH:
				for(iCursor=0;iCursor<TEST_VOLTAGE_TOTAL+TEST_VIDEO_TOTAL;iCursor++)
				{
					cstrTest.Format("%s,%s",aTestChVoltVideo[iCursor].szTestId,aTestChVoltVideo[iCursor].szTestDesc);
					m_Combox.AddString(cstrTest);
				}
				cstrTest = GetItemText(m_Row, TEST_ITEM_BOARD);
				if(cstrTest == aTestBoard[1])//"02"
				{
					iStart = 4;
				}
				for(iCursor=iStart;iCursor<iStart+TEST_AUDIO_TOTAL/2;iCursor++)
				{
					cstrTest.Format("%s,%s",aTestChAudio[iCursor].szTestId,aTestChAudio[iCursor].szTestDesc);
					m_Combox.AddString(cstrTest);
				}
				break;
			case TEST_ITEM_IR:
				for(iCursor=0;iCursor<48;iCursor++)
					m_Combox.AddString(aTestIR_NEC[iCursor]);
				break;
			case TEST_ITEM_DELAY:
				for(iCursor=0;iCursor<100;iCursor++)
				{
					CString cstrDelay;
					cstrDelay.Format("%02x",iCursor);
					m_Combox.AddString(cstrDelay);
				}
				break;
		}
		//m_Combox.SetCurSel(1); //设置选中的项

		m_uTimer = ::SetTimer(this->m_hWnd,1,10,(TIMERPROC)TimerProc);

		CRect rect;
		GetSubItemRect(hi.iItem, hi.iSubItem, LVIR_BOUNDS, rect);
		m_Combox.SetWindowText(this->GetItemText(hi.iItem, hi.iSubItem));
		m_Combox.MoveWindow(&rect, TRUE);
		m_Combox.ShowWindow(1);
		m_Combox.SetFocus();
	}
	CListCtrl::OnLButtonDblClk(nFlags, point);
}

void CMyListCtrl::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if(m_Combox.m_hWnd != NULL)
	{
		m_Combox.ShowWindow(0);
		if(m_Row != -1)
		{
			CString cstrCombo;
			m_Combox.GetWindowText(cstrCombo);
			this->SetItemText(m_Row, m_Col, cstrCombo);
			this->UpdateCmd(m_Row);
			::PostMessage(GetParent()->m_hWnd, LVN_ITEMCHANGED, (WPARAM)MAKELONG(m_Row, m_Col), (LPARAM)this->m_hWnd);
		}
	}
	m_Col = m_Row = -1;
	CListCtrl::OnLButtonDown(nFlags, point);
}

BOOL CMyListCtrl::PreTranslateMessage(MSG* pMsg) 
{
 BOOL bHandledMsg = FALSE;

 if(pMsg->hwnd == m_Combox.m_hWnd)
 {
  switch (pMsg->message)
  {
   case WM_KEYDOWN:
   {
    switch (pMsg->wParam)
    {
	case VK_LBUTTON://VK_RETURN://回车
      if(m_Row != -1)
      {
       CString ItemText;
       m_Combox.GetWindowText(ItemText);
       this->SetItemText(m_Row, m_Col, ItemText);
		this->UpdateCmd(m_Row);
       ::PostMessage(GetParent()->m_hWnd, LVN_ITEMCHANGED, (WPARAM)MAKELONG(m_Row, m_Col), (LPARAM)this->m_hWnd);
      }
     case VK_ESCAPE://ESC键
      m_Combox.ShowWindow(0);
      m_Col = m_Row = -1;
      bHandledMsg = TRUE;
      break;
     default:
      break;
    }
   }// case WM_KEYDOWN
   break;
   default:
    break;
  }// switch(pMsg->message)
 }// if(pMsg->hwnd
 return (bHandledMsg ? TRUE : CListCtrl::PreTranslateMessage(pMsg));          
}

void CMyListCtrl::set_DropDownSize(CComboBox &box, UINT LinesToDisplay)
{ 
    ASSERT(IsWindow(box)); // Window must exist or SetWindowPos won't work 

    CRect cbSize; // current size of combo box 
    int Height; // new height for drop-down portion of combo box 

    box.GetClientRect(cbSize); 
    Height = box.GetItemHeight(-1); // start with size of the edit-box portion 
    Height += box.GetItemHeight(0) * LinesToDisplay; // add height of lines of text 

    // Note: The use of SM_CYEDGE assumes that we're using Windows '95 
    // Now add on the height of the border of the edit box 
    Height += GetSystemMetrics(SM_CYEDGE) * 2; // top & bottom edges 

    // The height of the border of the drop-down box 
    Height += GetSystemMetrics(SM_CYEDGE) * 2; // top & bottom edges 

    // now set the size of the window 
    box.SetWindowPos(NULL, // not relative to any other windows 
					0, 0, // TopLeft corner doesn't change 
					cbSize.right, Height, // existing width, new height 
					SWP_NOMOVE | SWP_NOZORDER // don't move box or change z-ordering. 
					); 
} 

void CMyListCtrl::UpdateCmd(int nRow)
{
	if(nRow != -1)
	{
		//更新cmd栏
		int nBoard = 0,nItem = 0,iCursor = 0;
		CString cstrItem,cstrHead,cstrTest="",cstrTemp="",newId;
		for(nItem = TEST_ITEM_ID;nItem < TEST_ITEM_CMD;nItem++)
		{
			cstrItem = GetItemText(nRow, nItem);
			if(cstrItem != "")
			{
				if(nItem == TEST_ITEM_ID)
				{
					cstrHead.Format("%02x",CMD_TYPE);
					newId = Idmapbuf.oldIdToNew(cstrItem.Left(2));					
					SetItemText(nRow, nItem, newId);					
					cstrTest += cstrHead + newId.Left(2);	
#if 0
					cstrTest += cstrHead + cstrItem.Left(2);

					//更新ID栏
					for(iCursor=0;iCursor<sizeof(aTestIdDesc)/sizeof(TestIdDesc);iCursor++)
					{
						if(cstrItem == aTestIdDesc[iCursor].szTestId)
						{
							cstrTemp.Format("%s,%s",aTestIdDesc[iCursor].szTestId,aTestIdDesc[iCursor].szTestDesc);
							SetItemText(nRow, nItem, cstrTemp);
						}
					}
#endif
				}
				else if(nItem == TEST_ITEM_BOARD)
				{
					cstrHead.Format("%02x",CMD_CURB);
					nBoard = atoi(cstrItem);
					cstrTest += cstrHead + cstrItem;
					//更新CH栏声音项
					cstrTemp = GetItemText(nRow, TEST_ITEM_CH);
					cstrTemp = cstrTemp.Left(4);
					for(iCursor=0;iCursor<TEST_AUDIO_TOTAL;iCursor++)
					{
						if(cstrTemp == aTestChAudio[iCursor].szTestId)
						{
							break;
						}
					}
					if(iCursor!=TEST_AUDIO_TOTAL)
					{
						if((nBoard == 1)&&(iCursor >= TEST_AUDIO_TOTAL/2)&&(iCursor < TEST_AUDIO_TOTAL))
						{
							iCursor -= TEST_AUDIO_TOTAL/2;
							cstrTemp.Format("%s,%s",aTestChAudio[iCursor].szTestId,aTestChAudio[iCursor].szTestDesc);
							SetItemText(nRow, TEST_ITEM_CH, cstrTemp);
						}
						if((nBoard == 2)&&(iCursor >= 0)&&(iCursor < TEST_AUDIO_TOTAL/2))
						{
							iCursor += TEST_AUDIO_TOTAL/2;
							cstrTemp.Format("%s,%s",aTestChAudio[iCursor].szTestId,aTestChAudio[iCursor].szTestDesc);
							SetItemText(nRow, TEST_ITEM_CH, cstrTemp);
						}
					}
				}
				else if(nItem == TEST_ITEM_CH)
				{
					cstrTest += cstrItem.Left(4);
					//更新CH栏
					for(iCursor=0;iCursor<TEST_VOLTAGE_TOTAL+TEST_VIDEO_TOTAL;iCursor++)
					{
						if(cstrItem == aTestChVoltVideo[iCursor].szTestId)
						{
							cstrTemp.Format("%s,%s",aTestChVoltVideo[iCursor].szTestId,aTestChVoltVideo[iCursor].szTestDesc);
							SetItemText(nRow, nItem, cstrTemp);
						}
					}
					for(iCursor=0;iCursor<TEST_AUDIO_TOTAL;iCursor++)
					{
						if(cstrItem == aTestChAudio[iCursor].szTestId)
						{
							cstrTemp.Format("%s,%s",aTestChAudio[iCursor].szTestId,aTestChAudio[iCursor].szTestDesc);
							SetItemText(nRow, nItem, cstrTemp);
						}
					}
				}
				else if(nItem == TEST_ITEM_IR)
				{
					cstrHead.Format("%02x",CMD_IR);
					cstrTest += cstrHead + cstrItem;
				}
				else if(nItem == TEST_ITEM_DELAY)
				{
					cstrHead.Format("%02x",CMD_DLY);
					cstrTest += cstrHead + cstrItem;
				}
			}
		}
		cstrHead.Format("%02x",cstrTest.GetLength()/2);
		SetItemText(nRow, TEST_ITEM_CMD, cstrHead+cstrTest);
	}
}
