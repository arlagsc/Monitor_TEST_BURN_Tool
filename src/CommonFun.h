#pragma once


// CCommonFun 对话框

class CCommonFun : public CDialog
{
	DECLARE_DYNAMIC(CCommonFun)

public:
	CCommonFun(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CCommonFun();
	DWORD WinExecAndWait32(LPCTSTR lpszAppPath, 
	LPCTSTR lpParameters, 
	LPCTSTR lpszDirectory, 
	DWORD dwMilliseconds,
	BOOL bIsWait,
	int nShow);
// 对话框数据
	enum { IDD = IDD_COMM_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonStop();
};
