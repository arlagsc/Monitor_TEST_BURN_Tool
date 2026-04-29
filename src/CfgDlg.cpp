// CfgDlg.cpp : implementation file
//
//#include <stdlib.h>
//#include <stdio.h>
#include "stdafx.h"
#include "COMM.h"
#include "COMMDlg.h"
#include "CfgDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCfgDlg dialog


CCfgDlg::CCfgDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCfgDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCfgDlg)
	//}}AFX_DATA_INIT
}


void CCfgDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCfgDlg)
	DDX_Control(pDX, IDC_STATIC_PATH_FILE, m_StaticPathFile);
	DDX_Control(pDX, IDC_LIST_CONFIG, m_ListCfg);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCfgDlg, CDialog)
	//{{AFX_MSG_MAP(CCfgDlg)
	ON_NOTIFY(NM_RCLICK, IDC_LIST_CONFIG, OnRclickListConfig)
	ON_UPDATE_COMMAND_UI(ID_INSERT_COPY, OnUpdateInsertCopy)
	ON_UPDATE_COMMAND_UI(ID_INSERT_EMPTY, OnUpdateInsertEmpty)
	ON_UPDATE_COMMAND_UI(ID_DELETE_ONE, OnUpdateDelete)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCfgDlg message handlers

BOOL CCfgDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_ListCfg.ModifyStyle(LVS_TYPEMASK,LVS_REPORT);
	m_ListCfg.SetExtendedStyle(LVS_EX_FULLROWSELECT|LVS_EX_FLATSB|LVS_EX_TWOCLICKACTIVATE |LVS_EX_GRIDLINES);
	m_ListCfg.InsertColumn(0,"",LVCFMT_LEFT,1);
	m_ListCfg.InsertColumn(TEST_ITEM_ID,"测试项",LVCFMT_LEFT,160);
	m_ListCfg.InsertColumn(TEST_ITEM_BOARD,"板号",LVCFMT_LEFT,45);
	m_ListCfg.InsertColumn(TEST_ITEM_CH,"通道",LVCFMT_LEFT,200);
	m_ListCfg.InsertColumn(TEST_ITEM_IR,"遥控码",LVCFMT_LEFT,80);
	m_ListCfg.InsertColumn(TEST_ITEM_DELAY,"延时",LVCFMT_LEFT,45);
	m_ListCfg.InsertColumn(TEST_ITEM_CMD,"测试命令",LVCFMT_LEFT,330);
	//m_ListCfg.SetFont(&m_ftCtrlList);

    CCOMMApp  *papp = (CCOMMApp*)AfxGetApp();                   // ***** 生成指向运用程序类的指针*****
	CFile myFile;
	CFileException fileException;
    BYTE *szInBuff;
	int  nStart,nEnd, nComment, nRN; 
	CString m_sendData;   //发送的总数据

	if( !myFile.Open( papp->cstrCfgFile,  CFile::modeReadWrite , &fileException ))
	{
		MessageBox("配置文件打开失败！");
		return false;
	}
	m_StaticPathFile.SetWindowText(papp->cstrCfgFile);

	myFile.Seek( 0, CFile::begin );
    int nLen = myFile.GetLength();
    szInBuff = new BYTE[nLen];

	myFile.Read(szInBuff, nLen); 
	myFile.Close(); 
	  
	m_sendData = (const char*)szInBuff;	
    delete []szInBuff;

	nEnd = m_sendData.ReverseFind(')');
	if (nEnd == -1)
	{
		return false;
	}
	m_sendData = m_sendData.Left(nEnd + 1);
	m_sendData.Remove(' ');

	//取得拼板数
	int n = m_sendData.Find('<');
	int m = m_sendData.Find('>');
	CString strBoardCount = m_sendData.Mid(n+1, m-n-1);
	int m_nBoardCount = atoi(strBoardCount); 

	nComment = m_sendData.Find("//"); //注释
	while (nComment != -1 )  //有注释
	{
		nRN = m_sendData.Find(")",nComment);
		m_sendData.Delete(nComment, nRN-nComment+1); //去掉注释行，包括"\r\n"
		nComment = m_sendData.Find("//");
	}

	nStart = m_sendData.Find('(');
	if (nStart == -1)
		return false;

	int nLeft, nRight;
	int nLeft2, nRight2;
	int m_nStart = 0;
	bool m_bLastDate = FALSE;
	char cLastDate; //板的最后一条数据

	nListItem = 0;

	while(1)
	{	
		nLeft = m_sendData.Find('(', m_nStart);  
		nRight = m_sendData.Find(')', nLeft);
		if(nLeft == -1 || nRight == -1)				//所有数据发送完
		{	
			break;
		}
		cLastDate = m_sendData.GetAt(nLeft+1);
		if (cLastDate == '+')   //是否有板最后一条数据标志
		{
			nLeft++;
			m_bLastDate = TRUE;
		}
		m_TestCmd = m_sendData.Mid(nLeft+1, nRight-nLeft-1);
		if (m_TestCmd.IsEmpty())
		{
			MessageBox("无效数据！");
			break;
		}

		//解析测试内容
		ParseCmd();
		m_ListCfg.InsertItem(nListItem, "", 0);
		m_ListCfg.SetItemText(nListItem,TEST_ITEM_ID,m_TestID);
		m_ListCfg.SetItemText(nListItem,TEST_ITEM_BOARD,m_TestBoard);
		m_ListCfg.SetItemText(nListItem,TEST_ITEM_CH,m_TestCh);
		m_ListCfg.SetItemText(nListItem,TEST_ITEM_IR,m_TestIR);
		m_ListCfg.SetItemText(nListItem,TEST_ITEM_DELAY,m_TestDelay);
		m_ListCfg.SetItemText(nListItem,TEST_ITEM_CMD,m_TestCmd);
		nListItem++;
		m_nStart = nRight + 1; 
	}
	for(int iRow=0;iRow<nListItem;iRow++)
	{
		m_ListCfg.UpdateCmd(iRow);
	}

	//以下两个函数获取的是显示屏幕的大小，不包括任务栏等区域
	int screenwidth=GetSystemMetrics(SM_CXFULLSCREEN);
	int screenheight=GetSystemMetrics(SM_CYFULLSCREEN)+30;
	//以下两个函数获取的是真正屏幕的大小，即实际的大小
	int screenwidth_real=GetSystemMetrics(SM_CXSCREEN);
	int screenheight_real=GetSystemMetrics(SM_CYSCREEN);
	//前两个函数获取的大小可能是1440*844 ，后两个获取的就是1440*900

	SetWindowPos(FromHandle(GetSafeHwnd()),0,0,screenwidth,screenheight,SWP_NOZORDER);//具体大小自己设置

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CCfgDlg::ParseCmd()
{
    CCOMMApp *papp = (CCOMMApp*)AfxGetApp();                   // ***** 生成指向运用程序类的指针*****
    CCOMMDlg *pdlg;
	CByteArray cbTestCmd;
	BYTE i;

	pdlg = (CCOMMDlg *)papp->pDlg;

	pdlg->String2Hex(m_TestCmd,cbTestCmd);

	m_TestID = m_TestBoard = m_TestCh = m_TestIR = m_TestDelay = "";

	if(cbTestCmd[0] > 1)
	{	
		for(i=1;i<cbTestCmd.GetSize();i++)
		{
			switch(cbTestCmd[i])
			{
				case CMD_BURN:
					m_TestID.Format("%02x",cbTestCmd[i]);
					if(cbTestCmd[i+1] == 0x01)
					{
						m_TestDelay.Format("%02x",cbTestCmd[i+2]);
						i +=2;
					}
					break;
				case CMD_TYPE:
					m_TestID.Format("%02x",cbTestCmd[i+1]);
					i++;
					break;
				case CMD_CURB:
					m_TestBoard.Format("%02x",cbTestCmd[i+1]);
					i++;
					break;
				case CMD_VIDEO:
				case CMD_VOLTAGE:
				case CMD_AUDIO:
					m_TestCh.Format("%02x%02x",cbTestCmd[i],cbTestCmd[i+1]);
					i++;
					break;
				case CMD_IO:
					//忽略老通道选择的4个字节
					i +=3;
					break;
				case CMD_IR:	
				case CMD_IR_TOSHIBA:	
				case CMD_IR_PANASONIC:/* follwed 3 bytes */
					m_TestIR.Format("%02x%02x%02x",cbTestCmd[i+1],cbTestCmd[i+2],cbTestCmd[i+3]);
					i +=3;
					break;		
				case CMD_DLY:
					m_TestDelay.Format("%02x",cbTestCmd[i+1]);
					i++;
					break;
				default:
					break;
			}
		}
	}	
}

void CCfgDlg::OnOK() 
{
    CCOMMApp *papp = (CCOMMApp*)AfxGetApp();                   // ***** 生成指向运用程序类的指针*****
	CString cstrFileName;
	TCHAR   szPathName[_MAX_PATH];   
	memset(szPathName,   0,   _MAX_PATH*sizeof(TCHAR));   

	cstrFileName = papp->cstrCfgFile.Mid(0,papp->cstrCfgFile.ReverseFind('.'));
	cstrFileName += "_new.txt";
	_tcscpy(szPathName, cstrFileName);

	OPENFILENAME   ofn;   
	::memset(&ofn,   0,   sizeof(OPENFILENAME));   
	ofn.Flags   =   OFN_HIDEREADONLY   |   OFN_EXPLORER   |   OFN_ENABLESIZING   |   OFN_OVERWRITEPROMPT   ;   
	ofn.lStructSize   =   sizeof   ofn;   
	ofn.hInstance   =   AfxGetInstanceHandle();   
	ofn.hwndOwner   =   this->m_hWnd;   
	ofn.lpstrFilter   =   _T("Text files (*.txt)\0*.txt\0All files (*.*)\0*.*\0\0");
	ofn.lpstrTitle =   _T("请输入要另存为的文件名");   
	ofn.lpstrDefExt   =   _T("");   
	ofn.nMaxFile   =   sizeof(szPathName);   
	ofn.lpstrFile   =   szPathName;   
	if(::GetSaveFileName(&ofn))   
	{
		CString cstrTestCmd,cstrRow1,cstrRow2;
		CStdioFile cFileNew;
		CFileException e;

		if( cFileNew.Open(szPathName, CFile::modeCreate|CFile::modeReadWrite, &e) )
		{
			//清空文件内容
			cFileNew.SetLength(0);
			int iRow=0,iRow1=0,iRow2=0;
			cstrRow1.Format("%02x%s",CMD_CURB,aTestBoard[0]);
			cstrRow2.Format("%02x%s",CMD_CURB,aTestBoard[1]);
			for(iRow=0;iRow<nListItem;iRow++)
			{
				cstrTestCmd = m_ListCfg.GetItemText(iRow,TEST_ITEM_CMD);
				if(cstrTestCmd != "")
				{
					if(cstrTestCmd.Find(cstrRow1) != -1)//板1最后一条命令
						iRow1 = iRow;
					if(cstrTestCmd.Find(cstrRow2) != -1)//板2最后一条命令
						iRow2 = iRow;
				}
			}
			for(iRow=0;iRow<nListItem;iRow++)
			{
				cstrTestCmd = m_ListCfg.GetItemText(iRow,TEST_ITEM_CMD);
				if(cstrTestCmd != "")
				{
					if((iRow == iRow1)||(iRow == iRow2))//板1或板2最后一条命令
						cstrTestCmd = "(+" + cstrTestCmd + ")\n";
					else
						cstrTestCmd = "(" + cstrTestCmd + ")\n";
					cFileNew.Write(cstrTestCmd,cstrTestCmd.GetLength());
				}
			}
			cFileNew.Flush();                                           //强制滞留在缓冲区的数据写入文件
			cFileNew.Close();
		}
		AfxMessageBox(szPathName);
	}
}

void CCfgDlg::OnRclickListConfig(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR; 

	if(pNMListView->iItem != -1) 
	{ 
		DWORD dwPos = GetMessagePos(); 
		CPoint point( LOWORD(dwPos), HIWORD(dwPos) ); 
		CMenu menu; 
		VERIFY( menu.LoadMenu( IDR_MENU_POPUP ) ); 
		CMenu* popup = menu.GetSubMenu(0); 
		ASSERT( popup != NULL ); 
		popup->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, this ); 
	} 

	*pResult = 0;
}

void CCfgDlg::OnUpdateInsertCopy(CCmdUI* pCmdUI) 
{
	POSITION pos =  m_ListCfg.GetFirstSelectedItemPosition();     
	int iSeleted = m_ListCfg.GetNextSelectedItem(pos);   //取得当前行号   
	CString cstrTestID = _T("");
	CString cstrTestBoard = _T("");
	CString cstrTestCh = _T("");
	CString cstrTestIR = _T("");
	CString cstrTestDelay = _T("");
	CString cstrTestTestCmd = _T("");

	if(iSeleted != -1)
	{
		cstrTestID = m_ListCfg.GetItemText(iSeleted,TEST_ITEM_ID);//获取第1列的数值
		cstrTestBoard = m_ListCfg.GetItemText(iSeleted,TEST_ITEM_BOARD);//获取第2列的数值
		cstrTestCh = m_ListCfg.GetItemText(iSeleted,TEST_ITEM_CH);//获取第3列的数值
		cstrTestIR = m_ListCfg.GetItemText(iSeleted,TEST_ITEM_IR);//获取第4列的数值
		cstrTestDelay = m_ListCfg.GetItemText(iSeleted,TEST_ITEM_DELAY);//获取第5列的数值
		cstrTestTestCmd = m_ListCfg.GetItemText(iSeleted,TEST_ITEM_CMD);//获取第6列的数值

		m_ListCfg.InsertItem(iSeleted, "0", 0);
		m_ListCfg.SetItemText(iSeleted,TEST_ITEM_ID,cstrTestID);
		m_ListCfg.SetItemText(iSeleted,TEST_ITEM_BOARD,cstrTestBoard);
		m_ListCfg.SetItemText(iSeleted,TEST_ITEM_CH,cstrTestCh);
		m_ListCfg.SetItemText(iSeleted,TEST_ITEM_IR,cstrTestIR);
		m_ListCfg.SetItemText(iSeleted,TEST_ITEM_DELAY,cstrTestDelay);
		m_ListCfg.SetItemText(iSeleted,TEST_ITEM_CMD,cstrTestTestCmd);
		nListItem++;
	}
}

void CCfgDlg::OnUpdateInsertEmpty(CCmdUI* pCmdUI) 
{
	POSITION pos =  m_ListCfg.GetFirstSelectedItemPosition();     
	int iSeleted = m_ListCfg.GetNextSelectedItem(pos);   //取得当前行号   

	if(iSeleted != -1)
	{
		m_ListCfg.InsertItem(iSeleted, "0", 0);
		m_ListCfg.SetItemText(iSeleted,TEST_ITEM_ID,"");
		m_ListCfg.SetItemText(iSeleted,TEST_ITEM_BOARD,"");
		m_ListCfg.SetItemText(iSeleted,TEST_ITEM_CH,"");
		m_ListCfg.SetItemText(iSeleted,TEST_ITEM_IR,"");
		m_ListCfg.SetItemText(iSeleted,TEST_ITEM_DELAY,"");
		m_ListCfg.SetItemText(iSeleted,TEST_ITEM_CMD,"");
		nListItem++;
	}	
}

void CCfgDlg::OnUpdateDelete(CCmdUI* pCmdUI) 
{
	POSITION pos =  m_ListCfg.GetFirstSelectedItemPosition();     
	int iSeleted = m_ListCfg.GetNextSelectedItem(pos);   //取得当前行号   

	if(iSeleted != -1)
	{
		m_ListCfg.DeleteItem(iSeleted);
		if(nListItem > 0)
			nListItem--;
	}
}
