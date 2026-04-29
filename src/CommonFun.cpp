// CommonFun.cpp : 实现文件
//

#include "stdafx.h"
#include "COMM.h"
#include "CommonFun.h"
#include "afxdialogex.h"


// CCommonFun 对话框

IMPLEMENT_DYNAMIC(CCommonFun, CDialogEx)

CCommonFun::CCommonFun(CWnd* pParent /*=NULL*/)
	: CDialog(CCommonFun::IDD, pParent)
{

}

CCommonFun::~CCommonFun()
{
}

void CCommonFun::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CCommonFun, CDialog)
//	ON_BN_CLICKED(IDC_BUTTON_STOP, &CCommonFun::OnBnClickedButtonStop)
END_MESSAGE_MAP()


// CCommonFun 消息处理程序
/******************************************************************
* 函数介绍：运行程序
* 输入参数：
* 输出参数：
* 返回值 ：
*******************************************************************/
DWORD CCommonFun::WinExecAndWait32(LPCTSTR lpszAppPath, 
LPCTSTR lpParameters, 
LPCTSTR lpszDirectory, 
DWORD dwMilliseconds,
BOOL bIsWait,
int nShow) 
{
SHELLEXECUTEINFO ShExecInfo = {0};
ShExecInfo.cbSize = sizeof(SHELLEXECUTEINFO);
ShExecInfo.fMask	= SEE_MASK_NOCLOSEPROCESS;
ShExecInfo.hwnd = NULL;
ShExecInfo.lpVerb = NULL;
ShExecInfo.lpFile = lpszAppPath; 
ShExecInfo.lpParameters = lpParameters; 
ShExecInfo.lpDirectory = lpszDirectory;
ShExecInfo.nShow = nShow;	//SW_SHOW
ShExecInfo.hInstApp = NULL; 
ShellExecuteEx(&ShExecInfo);

if ( ShExecInfo.hProcess == NULL)
return 1;

if ( !bIsWait )
return 0;

if (WaitForSingleObject(ShExecInfo.hProcess, dwMilliseconds) == WAIT_TIMEOUT)
{ 
TerminateProcess(ShExecInfo.hProcess, 0);
return 1; 
}

DWORD dwExitCode;
BOOL bOK = GetExitCodeProcess(ShExecInfo.hProcess, &dwExitCode);
ASSERT(bOK);

return dwExitCode;
}


