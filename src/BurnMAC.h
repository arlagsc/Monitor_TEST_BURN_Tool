#pragma once


// CBurnMAC 对话框

class CBurnMAC : public CDialog
{
	DECLARE_DYNAMIC(CBurnMAC)

public:
	CBurnMAC(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CBurnMAC();

// 对话框数据
	enum { IDD = IDD_DIALOGBURN_SN_MAC };

protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClickedButtonConfirm();
	void CBurnMAC::InitData();
	CComboBox m_CCombox_wr;// 选择操作动作
	CString m_wr;
	CComboBox m_CCombox_Path;// 选择文件路径
	CString m_Path;

	void CBurnMAC::WriteBurnConfigData();
	void CBurnMAC::GetBurnConfigData();
	void CBurnMAC::SelectKey();
    CString m_strConfigFile; //configburn
	
	afx_msg void OnClickedButtonSelectFile();
	afx_msg void OnClickedButtonSelectFile2();
	afx_msg void OnBnClickedCheckIsburnkey();
	afx_msg void OnBnClickedCheckStopBurnkey();
};
