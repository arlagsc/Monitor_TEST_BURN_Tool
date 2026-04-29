// BurnMAC.cpp : 实现文件
//

#include "stdafx.h"
#include "COMM.h"
#include "BurnMAC.h"
#include "afxdialogex.h"
#include "COMMDlg.h"

#define CONFIGMEG			_T("ConfigMessage")
// CBurnMAC 对话框

CString lpstrName("");
CString lpstrName2("");
IMPLEMENT_DYNAMIC(CBurnMAC, CDialog)

CString cstrMesRESULTALL = _T("RESULTALL");//测试和烧录总结果       //
CString cstrMesCI = _T("");                                         //
CString cstrMesHDCP14 = _T("");                                     //
CString cstrMesHDCP20 = _T("");                                     //
CString cstrMesplayready25 = _T("");                                //
CString cstrMesplayready30 = _T("");                                //
CString cstrMesNETFLIX = _T("");                                    //
CString cstrMesWideVine = _T("WIDEVINE");                         //
//CString cstrMesKeyMaster = _T("MASTERKEY\n");                     //
//CString cstrMesHashKey = _T("HASHKEY\n");                         //
CString cstrMesCIs = _T("");                                        //
CString cstrMesHDCP14s = _T("");                                    //
CString cstrMesHDCP20s = _T("");                                    //
CString cstrMesplayready25s = _T("");                               //
CString cstrMesplayready30s = _T("");                               //
CString cstrMesNETFLIXs = _T("");                                   //
CString KeyOrder = _T(""); //拼接key命令                            //  
CString IscomTest1;
CString IsStopburnkey1;


CBurnMAC::CBurnMAC(CWnd* pParent /*=NULL*/)
	: CDialog(CBurnMAC::IDD, pParent)
{

}

CBurnMAC::~CBurnMAC()
{
}

void CBurnMAC::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_WR, m_CCombox_wr);
	DDX_Control(pDX, IDC_EDIT_CONFIG_PATH, m_CCombox_Path);
	DDX_Text(pDX, IDC_COMBO_WR, m_wr);
	DDX_Text(pDX, IDC_EDIT_CONFIG_PATH, m_Path);
}


BEGIN_MESSAGE_MAP(CBurnMAC, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_CONFIRM, &CBurnMAC::OnClickedButtonConfirm)
	ON_BN_CLICKED(IDC_BUTTON_SELECT_FILE, &CBurnMAC::OnClickedButtonSelectFile)
	ON_BN_CLICKED(IDC_BUTTON_SELECT_FILE2, &CBurnMAC::OnClickedButtonSelectFile2)
	ON_BN_CLICKED(IDC_CHECK_ISBURNKEY, &CBurnMAC::OnBnClickedCheckIsburnkey)
	ON_BN_CLICKED(IDC_CHECK_STOP_BURNKEY, &CBurnMAC::OnBnClickedCheckStopBurnkey)
END_MESSAGE_MAP()

//class CCOMMDlg *COMM = new CCOMMDlg();

BOOL CBurnMAC::OnInitDialog()
{
	CDialog::OnInitDialog();
	InitData();
	GetCurrentDirectory(300,m_strConfigFile.GetBuffer(300));  //取得当前运行路径
	m_strConfigFile.ReleaseBuffer();
	m_strConfigFile += "\\config.ini";

	CString strConfigData("");
	::GetPrivateProfileString(CONFIGMEG, _T("CHECK_ISBURNKEY"), _T(""), strConfigData.GetBuffer(20), 20, m_strConfigFile);
	if (strConfigData == "Y")
	{
		((CButton *)GetDlgItem(IDC_CHECK_ISBURNKEY))->SetCheck(TRUE);//主键默认勾选
	}
	else
	{
		((CButton *)GetDlgItem(IDC_CHECK_ISBURNKEY))->SetCheck(FALSE);
	}

	::GetPrivateProfileString(CONFIGMEG, _T("CHECK_STOP_BURNKEY"), _T(""), strConfigData.GetBuffer(20), 20, m_strConfigFile);
	if (strConfigData == "Y")
	{
		((CButton *)GetDlgItem(IDC_CHECK_STOP_BURNKEY))->SetCheck(TRUE);//主键默认勾选
	}
	else
	{
		((CButton *)GetDlgItem(IDC_CHECK_STOP_BURNKEY))->SetCheck(FALSE);
	}
	
	OnBnClickedCheckIsburnkey();
	OnBnClickedCheckStopBurnkey();
	GetBurnConfigData();
	//GetDlgItem(IDC_CHECK_ISBURNKEY)->ShowWindow(SW_HIDE);
	return FALSE;  // 除非将焦点设置到控件，否则返回 TRUE

}

void CBurnMAC::InitData()
{
m_CCombox_wr.AddString(_T("MAC/CustomerSN"));
m_CCombox_wr.AddString(_T("MAC"));
m_CCombox_wr.AddString(_T("NULL"));
}



// CBurnMAC 消息处理程序

void CBurnMAC::GetBurnConfigData()
{
	CString strConfigData("");

	::GetPrivateProfileString(CONFIGMEG, _T("strWriteMeg"), _T(""), strConfigData.GetBuffer(20), 20, m_strConfigFile);
	SetDlgItemText(IDC_COMBO_WR,strConfigData);

	::GetPrivateProfileString(CONFIGMEG, _T("BurnMACfilePath"), _T(""), strConfigData.GetBuffer(300), 300, m_strConfigFile);
	//	ReadFileData(strConfigData);//读取脚步文件数据
	SetDlgItemText(IDC_EDIT_CONFIG_PATH,strConfigData);
	::GetPrivateProfileString(CONFIGMEG, _T("BurnKEYfilePath"), _T(""), strConfigData.GetBuffer(300), 300, m_strConfigFile);
	//	ReadFileData(strConfigData);//读取脚步文件数据
	SetDlgItemText(IDC_EDIT_CONFIG_PATH2, strConfigData);
}

void CBurnMAC::WriteBurnConfigData()
{
	CString strConfigData;
	GetDlgItemText(IDC_COMBO_WR,strConfigData);
	::WritePrivateProfileString(CONFIGMEG,_T("strWriteMeg"),strConfigData,m_strConfigFile);
	//COMM->strWriteMeg = strConfigData;
}


void CBurnMAC::OnClickedButtonSelectFile(){
	// TODO: 在此添加控件通知处理程序代码
//	CCOMMDlg *Sel = (CCOMMDlg*)lpParam;
	CFileDialog FileDlg(//配置文件选择
		TRUE, 
		NULL,
		NULL,
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		_T("文本文件(*.txt)|*.txt|所有文件(*.*)|*.*||"),
		this);

	if( FileDlg.DoModal() ==IDOK )
	{
		lpstrName =  FileDlg.GetPathName();
		SetDlgItemText(IDC_EDIT_CONFIG_PATH,lpstrName);
		//COMM->m_FileData.Empty();
		//COMM->ReadFileData(lpstrName);//读取脚步文件数据
		GetCurrentDirectory(300,m_strConfigFile.GetBuffer(300));  //取得当前运行路径
		m_strConfigFile.ReleaseBuffer();
		m_strConfigFile += "\\config.ini";
		::WritePrivateProfileString(CONFIGMEG,_T("BurnMACfilePath"),lpstrName,m_strConfigFile);
	}
}

void CBurnMAC::OnClickedButtonSelectFile2() {
	// TODO: 在此添加控件通知处理程序代码
	//	CCOMMDlg *Sel = (CCOMMDlg*)lpParam;
	CFileDialog FileDlg(//配置文件选择
		TRUE,
		NULL,
		NULL,
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		_T("文本文件(*.txt)|*.txt|所有文件(*.*)|*.*||"),
		this);

	if (FileDlg.DoModal() == IDOK)
	{
		lpstrName2 = FileDlg.GetPathName();
		SetDlgItemText(IDC_EDIT_CONFIG_PATH2, lpstrName2);
		//COMM->m_FileData.Empty();
		//COMM->ReadFileData(lpstrName);//读取脚步文件数据
		GetCurrentDirectory(300, m_strConfigFile.GetBuffer(300));  //取得当前运行路径
		m_strConfigFile.ReleaseBuffer();
		m_strConfigFile += "\\config.ini";
		::WritePrivateProfileString(CONFIGMEG, _T("BurnKEYfilePath"), lpstrName2, m_strConfigFile);
	}
}

void CBurnMAC::OnClickedButtonConfirm()
{
	// TODO: 在此添加控件通知处理程序代码
	//COMM->WriteConfigData();
	//COMM->UpdateControls();
	//COMM->GetIntoData();
	//UpdateData(TRUE);// 获取b对话框的值，保存在m_strB中
	CString WrData;
	GetDlgItemText(IDC_COMBO_WR,WrData);
	GetDlgItemText(IDC_EDIT_CONFIG_PATH,lpstrName);
	GetDlgItemText(IDC_EDIT_CONFIG_PATH2, lpstrName2);
//	SelectKey();//获取各个key命令
	
      CCOMMDlg com;
	  com.OnStartThread(lpstrName, IscomTest1, lpstrName2, IsStopburnkey1);
	WriteBurnConfigData();
	EndDialog(0);//关闭模式对话框
}

void CBurnMAC::SelectKey()
{
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN4))
	{
		cstrMesHDCP14 = _T("HDCP14");
	}
	else
	{
		cstrMesHDCP14 = _T("");
	}
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN6))

	{
		cstrMesHDCP20 = _T("HDCP20");
	}
	else
	{
		cstrMesHDCP20 = _T(""); 
	}
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN5))
	{
		cstrMesCI = _T("CI");
	}
	else
	{
		cstrMesCI = _T(""); 
	}
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN7))
	{
		cstrMesNETFLIX = _T("NETFLIX"); 
	}
	else
	{ 
		cstrMesNETFLIX = _T("");
	}

	//拼接KEY命令	
	if(cstrMesHDCP14==_T("HDCP14"))
	{
		cstrMesHDCP14s=","+cstrMesHDCP14;
	}
	else
	{
		cstrMesHDCP14s=cstrMesHDCP14;
	}
	if(cstrMesHDCP20==_T("HDCP20"))
	{
		cstrMesHDCP20s=","+cstrMesHDCP20;
	}
	else
	{
		cstrMesHDCP20s=cstrMesHDCP20;
	}
	if(cstrMesCI==_T("CI"))
	{
		cstrMesCIs=","+cstrMesCI;
	}
	else
	{
		cstrMesCIs=cstrMesCI;
	}
	if(cstrMesNETFLIX==_T("NETFLIX"))
	{
		cstrMesNETFLIXs=","+cstrMesNETFLIX;
	}
	else
	{
		cstrMesNETFLIXs=cstrMesNETFLIX;
	}

	KeyOrder=cstrMesWideVine+cstrMesHDCP14s+cstrMesHDCP20s+cstrMesNETFLIXs+cstrMesCIs;
	//	KeyOrder=cstrMesHDCP14s+cstrMesHDCP20s+cstrMesWideVine+cstrMesKeyMaster+cstrMesHashKey+cstrMesplayready25s+cstrMesplayready30s+cstrMesNETFLIXs+cstrMesCIs;

}

void CBurnMAC::OnBnClickedCheckIsburnkey()//是否测试com
{
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_ISBURNKEY))
	{
		IscomTest1 = "Y";
		GetDlgItem(IDC_EDIT_CONFIG_PATH)->EnableWindow(TRUE);		
	}
	else
	{
		IscomTest1 = "N";
		SetDlgItemText(IDC_EDIT_CONFIG_PATH, "");
		GetDlgItem(IDC_EDIT_CONFIG_PATH)->EnableWindow(FALSE);		
	}
	//AfxMessageBox(IscomTest1);
	::WritePrivateProfileString(CONFIGMEG, _T("CHECK_ISBURNKEY"), IscomTest1, m_strConfigFile);
}


void CBurnMAC::OnBnClickedCheckStopBurnkey()//是否烧key
{
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_STOP_BURNKEY))
	{
		IsStopburnkey1 = "Y";
		SetDlgItemText(IDC_EDIT_CONFIG_PATH2, "");
		GetDlgItem(IDC_EDIT_CONFIG_PATH2)->EnableWindow(FALSE);		
	}
	else
	{
		IsStopburnkey1 = "N";
		GetDlgItem(IDC_EDIT_CONFIG_PATH2)->EnableWindow(TRUE);
	}
	::WritePrivateProfileString(CONFIGMEG, _T("CHECK_STOP_BURNKEY"), IsStopburnkey1, m_strConfigFile);
}
