// COMMDlg.h : header file
//
//{{AFX_INCLUDES()
#include "mscomm.h"
//}}AFX_INCLUDES

#if !defined(AFX_COMMDLG_H__36042558_379D_45A1_A1FB_08F61347A840__INCLUDED_)
#define AFX_COMMDLG_H__36042558_379D_45A1_A1FB_08F61347A840__INCLUDED_

#include "mscomm.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


/////////////////////////////////////////////////////////////////////////////
// CCOMMDlg dialog
#define SKIP_VISTE_DATABASE 0

#include "PromptDlg.h"	// Added by ClassView
#include "MyEdit.h"
#include "MyEdit1.h"
#include "CfgDlg.h"


#include "vector"
using namespace std;
#include "TestIdMap.h"
struct Audio{
	int max;
	int min;
	int freq;
	bool flag;
};
#define TIMER_ORDER	0	
#define TIMER_GET_DATA	1
//#define TIMER_MAC	2
#define TIMER_TIME_RUN	3

#define SN_DATA		0
#define MAC_DATA	1
#define SNMAC_DATA	2

#define BLACK		0
#define RED			1
#define BLUE		2
#define GREEN		3
class CCOMMDlg : public CDialog
{
// Construction
public:
	CString Version_Right;
	CString MesVersion_Right;
	CString Version_Left;
	CString MesVersion_Left;
	bool CCOMMDlg::GetVersionFromMes(BOOL Left);

	void BasicItemInfor();
	bool setSystemTime();
	void DisableButton(bool flag);
	void OnStartTimer();
	void OnStopTimer();
	bool WriteVoltageSetting(CString standard="");
	bool ReadVoltageSetting(CString gongdanhao);
	bool WriteToDB(CString tableName,int boardNum);
	bool caculateAudioADC(Audio t,int boardnum);
	void saveResultToBuf(int boardNum,BYTE _testid,bool OKorNg);
	bool createTable(CString order);
	void showFaild(int nNum);
	bool caculateADC(int adc);
	bool caculateADC2(int adc);
	bool caculateADC_Helper(int adc, CString& strSend, CString& strAdc, BYTE currentTestId);
	bool ProcessError();
	bool ProcessError2();
	BOOL InitComm2();
	BOOL InitComm3();
	BOOL InitComm4();
	BOOL InitComm5();
	BOOL InitComm6();
	void ReadConfig1();
	void ShowPass(int nNum);
	void ClearEdit();
	void StopSend();
	void StopSend2();
	void InitEditFont();  //初始化Edit字体
	void WriteConfig();
	void ReadConfig();  //读配置文件
	void InitData();
	//int GetSuccessSum();  //取测试成功的板数目
	void EndTest();  //结束测试
	void ShowInfo(CString strInfo, int nNum = -1);  //显示信息，strInfo：信息，nNum：板号
	void ScrollEditText(int nID);  //滚动Edit文本
	void EnableEdit(BOOL bFlag);
	void CloseDataBase();
	BOOL WriteDB(CString strErrCode);
	CString FetchData(char cStartMark, char cEndMark);  //取得指定标识的数据
	void SendBoard(CString content="");
	void SendBoard2(CString content="");
	BOOL ReadFile1(CString sFileName); //从文件中读取总数据至m_sendData
	void AutoSend();
	void SendData(CString sData);//发送数据到串口(数据最终的出口), sData:待发送的数据
	void SendData2(CString sData);//发送数据到串口(数据最终的出口), sData:待发送的数据
	void SendRightTestData(CString sData);//显示器串口通讯，发送测试端口数据
	void SendLeftTestData(CString sData);
	void SendStopData(CString sData);
	void SendStopData2(CString sData);
	int String2Hex(CString stWriteDBr, CByteArray &senddata);
	char ConvertHexChar(char ch);
	BYTE * CharToByte(BYTE *data,UINT len);
	CString ConvertStr(BYTE data);
	BYTE ConvertByte(CString data);
	BOOL InitComm();
	CCOMMDlg(CWnd* pParent = NULL);	// standard constructor  标准构造函数
	void Send_ReadSN_Command(CString sData);
	void CCOMMDlg::SendComData(CString str,CString board);

	//
	UINT m_nTimer;
	UINT m_CurTimer;
	CFont m_fontTime;
	//****db*****************
/*	MYSQL mysql;    //数据库连接句柄
	MYSQL_RES *result;
	MYSQL_FIELD *field;
	MYSQL_ROW row;
	*/
// Dialog Data
	//{{AFX_DATA(CCOMMDlg)
	enum { IDD = IDD_COMM_DIALOG };
	CButton	m_Log;
	CMyEdit1	m_danbuContent;
	CButton	m_checkBoard3;
	CButton	m_checkBoard2;
	CButton	m_checkBoard1;
	MyRecEdit m_edtRXData2;
	CMyEdit	m_edtBan2;
	CMyEdit	m_edtBan1;
	CMyEdit	m_edtRXData;
	CMSComm	m_Comm;
	CString	m_strRXData;
	CString	m_zujian;
	CString	m_gongdan;
	CString	m_laxian;
	CString	m_ceshigong;
	CString	m_ban1;
	CString	m_ban2;
	CString	m_port;
	CString	m_stopBit;
	CString	m_baud;
	CString m_currentport1;
	CString m_currentport2;
	BOOL	m_bRepair;
	CString	m_strRXData2;
	CMSComm	m_Comm2;
	CString	m_port2;
	CString	m_baud2;
	BOOL	m_bHex;
	BOOL	m_bDebug;

	CMSComm	m_Comm3;//com3 扫描1
	CString	m_port3;
	CString	m_baud3;
	CString m_strSNData;

	CMSComm	m_Comm4;//com4 扫描2
	CString	m_port4;
	CString	m_baud4;
	CString m_strSNData2;

	CMSComm	m_Comm5;//com4 扫描2
	CString	m_port5;
	CString	m_baud5;

	CMSComm	m_Comm6;//com4 扫描2
	CString	m_port6;
	CString	m_baud6;

	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCOMMDlg)
	public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL
	POINT Old;
	void resize();
// Implementation
protected:
//	CMSComm m_Comm;
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CCOMMDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnComm();
	afx_msg void OnButtonSend();
	afx_msg void OnBtnOpen();
	afx_msg void OnBtnClear();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnBtnOpenfile();
	afx_msg void OnBtnModify();
	afx_msg void OnBtnApply();
	afx_msg void OnDestroy();
	afx_msg void OnBtnManual();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnChkRepair();
	afx_msg void OnComm2();
	afx_msg void OnComm3();
	afx_msg void OnComm4();
	afx_msg void OnComm5();
	afx_msg void OnComm6();
	afx_msg void OnButtonOpen2();
	afx_msg void OnButtonOpen3();
	afx_msg void OnButtonOpen4();
	afx_msg void OnButtonOpen5();
	afx_msg void OnButtonOpen6();
	afx_msg void OnChkHex();
	afx_msg void OnChkDebug();
	afx_msg void OnBtnClear2();
#ifdef USBSCAN
	afx_msg void OnBtnModify2();
	afx_msg void OnBtnApply2();
#endif

	afx_msg void OnBtnConfig();
	afx_msg void OnButtonSetting();
	afx_msg void OnSetfocusEditManulSend();
	afx_msg void OnKillfocusEditManulSend();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnChangeEditReceive2();
	afx_msg void OnChangeEditReceive();
	afx_msg void OnStaticFile();
	afx_msg void OnChangeEdtBan1();
	afx_msg void OnChangeEdtBan2();
	afx_msg void OnButtonPowerSend();
	afx_msg void OnChangeEDITtest();
	afx_msg void OnButtonPowerSend2();

	afx_msg void SN_Read_Open();
	afx_msg void SN_Read_Close();
	afx_msg BOOL GetSNinfo();
	DECLARE_EVENTSINK_MAP()  //important
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int m_nBoardCount;  //拼板数
	BOOL m_bLastDate; //某板的最后一条数据
	BOOL m_bLastDate2; 
	
	//CFile m_config;  //参数配置文件
	//CStringArray m_arrStrErrCode;
	CBrush m_brush;  //画刷
	CFont m_font;   //字体 
	CFont m_SuccFont; //成功字体
	CPromptDlg m_dlgPrompt; 
	CCfgDlg m_dlgConfig;
	BOOL m_bSend;  //发送状态标志，TRUE: 发送
	BOOL m_bSet;   //参数设置标志，TRUE: 参数设置完整
	CDatabase m_db;   //数据库
	CString m_sCurrData;  //当前板数据
	BYTE m_nBoardNum;  //待检测的板号
	BYTE m_nBoardNum2;  //待检测的板号
	CString m_strBoardNum;  //待检测的板号
	BYTE	testId;
	BYTE	testId2;
	CString  m_7490Adc;
	CString  m_7490Adc2;
	CString  m_audio;
	CString  m_zhubanhao1;
	CString  m_zhubanhao2;

	BOOL m_bRcvSucc;      //接收成功标志，TRUE：成功
	CString m_sendData;   //发送的总数据
	CString m_sendData2;   //发送的总数据 板二
	CString m_strSend;   //发送的单条数据
	CString m_strSend2;   //发送的单条数据
	//ly_add
	CString voltage_top;
	CString	voltage_bottom;
	CString five_voltage_top;
	CString	five_voltage_bottom;

	CString leftaudio_voltage_top;
	CString leftaudio_voltage_bottom;
	CString rightaudio_voltage_top;
	CString rightaudio_voltage_bottom;

	CString m_strEndData1;   //ly_add
	CString m_strEndData2;   //ly_add
	//ly	
	int m_nStart;
	int m_nStart2;
	bool boardfailed;
	bool boardfailed2;
	int erroCount;   //容错次数
	int erroCount2; 
	int erroFlag;	//出错处理标志，2：首次发现错误，1：出错后已经发送提起命令，0：已经收到AA指令并发送了测试数据
	int m_nErrPoint;  //出错点
	int m_nErrPoint2;  //出错点
	int m_nErrBoardNum; //出错板号

	///////////////////////mes接口函数///////////////////////
protected:

	// 生成的消息映射函数

#ifdef USBSCAN
	void parserADCCheckorSubmitXML(char* parserxml);
	void parserADCGetInterfaceParameterXML(char* PostCode, char* parserxml);
	BOOL GenTestDate(int MacInput);//MacInput参数预值为0或1.1代表是需要将MAC写入MES，0代表否
#endif


	CString ADCGetResourceName();
	void parserADCCheckorSubmitXML(char* parserxml, int Board_No);
	void parserADCGetInterfaceParameterXML(char* PostCode, char* parserxml, int Board_No);
	BOOL GenTestDate(int MacInput, CString TestResult, CString TestValue, int Board_No);

public://dingyi add
	CListCtrl m_list;// list control的控件变量
	CImageList     m_Image;
	CComboBox m_CCombox_Line;// 选择线体

	CComboBox m_CCombox_model;// 机型

	CComboBox m_CCombox_wr;// 选择操作动作

	CString m_strComm5;

	typedef struct TAG_CONFIG_LABEL {
		int index;
		CString source;
		int btime;
		bool bhaveSignal;
	} CONFIG_LABEL;

	CONFIG_LABEL SourceConfig[20];

	CString sMacAddr_config;

	CString strLastSource;

	CString sVersion_config;

	CEdit m_userid;// 工号
	

	CStatic m_psdinfo;//打印提示信息的静态文本框
	CStatic m_psdinfo1;//右板打印提示信息的静态文本框


	CEdit m_IntoEdit;// USB扫描输入的SN

	int Order_Flag;//用来标识订单号是第几次输入
	CString cstrHelp;//用来帮助判断两次订单号是否一致

	CButton m_Button_in;// 点击进入按钮

//	CButton m_checkUsb;//USB扫描枪
	CString m_strUser;
	CString m_strDeley;
	CString mstr_showmsg;
	CString mstr_showmsg1;
#ifdef USBSCAN
	CEdit m_Check_MAC1;// 检查SN
	CEdit m_Check_MAC2;// 检查MAC地址前几位的第二个对话框
	CEdit m_Check_CusSN; //检查客户SN
#endif
	CEdit m_SN_length;// SN的长度-数据长度-检查扫描的SN合法性

	CEdit m_public_data;// 公共数据--检查SN中都包含的一部分

	void CCOMMDlg::myDeleteDirectory(CString directory_path);//删除已存在的key文件夹
	BOOL CCOMMDlg::IsResultOK(bool result, int i);//判断双板是否都OK

	////////////////////////////////////////////
	UINT	m_uTimerPsd;           // 监控员工工号和订单号输入的定时器
	UINT	m_uTimerGetData;	   //一个定时器用来检测USB扫描枪扫描到的数据
	INT SN_Handle();  //定义一个函数对扫描到的SN进行处理判断，该函数用于监控SN的定时器中
	CString Old_SN;//用来判断存储扫描到的SN  判断是否是新扫描到的SN
	UINT	m_uTimerGetMAC;			//一个定时器用来检测获取电视机MAC
	INT MAC_Handle();//用来在定时器中对MAC处理
	INT MAC_SN_flag;//一个标记标志着MAC和SN只能一对一处理，防止一个MAC对应了两个SN的情况出现
	CString MAC1;
	CString MAC2;
	int number;//统计有多少成功写入MES，并显示
	int numberTestItems;
	int numberTestItemsOK;
	UINT intSNLen,intMACLen,intCusSNLen;
	UINT intSNLen1,intMACLen1,intCusSNLen1;
#ifdef USBSCAN	
	CString m_strSNData;
#endif
	CString	m_strSNDataLength;//sn长度限定
	CString m_strMACData, m_strDEVKEYData, m_strCusSNData;
	CString m_strSNData1,m_strMACData1,m_strDEVKEYData1,m_strCusSNData1;
	CWinThread *myThread;
	CWinThread *pThread;
	CWinThread *testThread;
	CWinThread *GetkeyThread;
	CWinThread *SignalGetkeyThread;
	UINT ControlID_Flag;
	UINT ControlID_Flag1;
	CFont m_ftCtrl;
	CFont m_ftCtrl1;
//	CString m_strConfigFile; //配置和打印文件
	
	UINT n_StartData;// 字符串搜索起始位置
	CString m_strReTest;//脚本文件数据
	BYTE n_KeyNum;
	BYTE n_GetKeyNum;
	UINT n_ReTest;// 字符串搜索起始位置

	CString m_CutData;
	CString m_CutData1;
public:
	CString SelectFilePath();
	//void CCOMMDlg::TestResult();
	BOOL R_HDMIVGA_TEST=FALSE;
	BOOL L_HDMIVGA_TEST=FALSE;
	BOOL voltage_audio=FALSE;
	BOOL voltage_adc=FALSE;
	BOOL bVoltageTest_l = FALSE;
	BOOL bVoltageTest_r = FALSE;
	BOOL voltage_audio_l=FALSE;
	BOOL voltage_adc_l=FALSE;
	//add by hjy
	int iKeyNum = 0;
	int iKeyMax = 999;

	CString m_strConfigFile; //配置文件
	CString m_strConfigFile14;

	BOOL bBurnKEY_LOCAL = FALSE;
	CString m_strExecute;
	CString m_strKeyCommand;
	BOOL CCOMMDlg::ExecuteBurnMac(int board_no);
	BOOL CCOMMDlg::ExecuteCheckMac(int board_no);
	CString CCOMMDlg::ReplaceBar(CString CmdLogMac);
	CString CCOMMDlg::RemoveBar(CString CmdLogMac);
	CString Command_burnMac_eFuse;
	CString Command_ReadAdapter;
	CString Command_RemoveAdapter;
	CString Command_Rescan;
	CString CCOMMDlg::ExecuteCmd(CString str);
	TCHAR* CCOMMDlg::StringToChar(CString& str);
	CString Command_rm;
	CString Command_burnmac;
	BOOL bTest;
	BOOL IsBurnMac=FALSE;
	BOOL boolIsBurnMac = FALSE;
	BOOL boolIsBurnMac1 = FALSE;
	BOOL IsSingleBurn = FALSE;
	BOOL IsBurnMac1=FALSE;
	BOOL boolIsSingleBurn = FALSE;
	CString CCOMMDlg::ReadHdcp22Data(CString KeyFilePath_Name, CString board);//新增22key
	CString CCOMMDlg::ReadHdcp22Data_Local(CString KeyFilePath_Name, CString board);//新增22key
	CString CCOMMDlg::ReadHdcp14Data_Local(CString KeyFilePath_Name, CString board);//新增22key
	CString CCOMMDlg::ReadHdcp14Data(CString KeyFilePath_Name, CString board);

	BOOL CCOMMDlg::CheckMonitorAdapterSingle();
	int iTest=0;
	BOOL CheckMonitorAdapter();
	CString strNum1;
	CString strNum2;
	BOOL IsRightFirstConnect;
	CString strMarker;
//////////////////////////MES交互函数////////////////////
#ifdef USBSCAN
	afx_msg BOOL ADCCheckLotSN(char* PostCode, char* LotSN, char* FieldName, char* UserParameterA);
	afx_msg BOOL ADCGetInterfaceParameter(char* PostCode, char* LotSN, char* FieldName);
	afx_msg BOOL ADCSubmitTestData(char* PostCode, char* LotSN, char* FieldName, int MacInput);//MacInput表示是否需要将MAC写入MES
#endif
	afx_msg BOOL CCOMMDlg::ADCCheckLotSN(char* PostCode, char* LotSN, char* FieldName, char* UserParameterA, int Board_No);
	afx_msg BOOL CCOMMDlg::ADCGetInterfaceParameter(char* PostCode, char* LotSN, char* FieldName, int Board_No);
	afx_msg BOOL CCOMMDlg::ADCSubmitTestData(char* PostCode, char* LotSN, char* FieldName, int MacInput, CString TestResult, CString TestValue, int Board_No);

	afx_msg void OnBnClickedButtonInto();
	afx_msg void OnEnChangeEditSn1();
	afx_msg void OnEnChangeEditSn2();
#ifdef USBSCAN
	BOOL CCOMMDlg::WriteResultMES(CString strVerData,int intoMac);
	void CCOMMDlg::ScanData();
	void CCOMMDlg::ScanData1();
#endif
	BOOL CCOMMDlg::WriteResultMES(CHAR* LOTSN, CString Result, CString Value, int Board_No);
	//	BOOL CCOMMDlg::DataVerification(CString strVerData, UINT intFlag);
	BOOL CCOMMDlg::MACVerification(CString strVerData);
	BOOL CCOMMDlg::MACVerification1(CString strVerData);
	void CCOMMDlg::GetMESData(char LSH[50], int Board_No);
//	void CCOMMDlg::StartBurn();
//	void CCOMMDlg::StartBurn1();

	//	CStatic m_time;// 显示跑秒，表示软件在运行中
///////////////////烧SN/MAC函数//////////////////////
	afx_msg void OnBnClickedButtonStop();
	afx_msg void OnBnClickedButtonReset();
#ifdef USBSCAN
	afx_msg void OnBnClickedCheckSn();
	afx_msg void OnBnClickedCheckMac();
	afx_msg void OnBnClickedCheckCusSN();
#endif


	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnClickedButtonBurn();
	void CCOMMDlg::selectmode();
	BOOL ADCGetKeyA(CString sendSN,CString strgetkey,CString strpid);//向mes索取key
	BOOL ADCGetKeyB(CString sendSN, CString strgetkey, CString strpid);//向mes索取key
	CString NetflixComandExplain(CString getstr);

	UINT	m_uTimer_RUN;
	void CCOMMDlg::time_run();
	//void CCOMMDlg::WriteConfigData();
	void CCOMMDlg::UpdateControls();
	void CCOMMDlg::GetIntoData();
	void CCOMMDlg::GetIntoData1();
	void CCOMMDlg::GetConfigData();
	void CCOMMDlg::ShowMessage(UINT iColor, CString cstrMessage, UINT idelay);
	void CCOMMDlg::ShowMessage1(UINT iColor, CString cstrMessage, UINT idelay);
	void CCOMMDlg::ShowResult(UINT iColor, CString cstrMessage, UINT idelay);
	void CCOMMDlg::ShowResult1(UINT iColor, CString cstrMessage, UINT idelay);
//	void CCOMMDlg::ShowResult(UINT iColor, CString cstrMessage, UINT idelay);
	//void CMES1Dlg::WriteResultMES(CString strVerData,BOOL intoMac);
	bool CCOMMDlg::InforCheck(CString strTVMeg);
	void CCOMMDlg::FontSetting();
	void CCOMMDlg::DeleteTestItemsData();
	void CCOMMDlg::CleanWindow();
	BOOL CCOMMDlg::ReadFileData(CString sFileName);
	CString CCOMMDlg::ReadTestFileData(CString sFileName);
	BOOL CCOMMDlg::ReadKeyFileData(CString sFilekeyName);
	CString CCOMMDlg::SendData();
	CString CCOMMDlg::SendAgainData();
	void CCOMMDlg::EndTest(bool boolTestRet);
	void CCOMMDlg::SendLineAnalusis(CString strLineData);
	BOOL CCOMMDlg::StringAnalysis(CString strTVToPC,int nTime);
	BOOL CCOMMDlg::StringAnalysis1(CString strTVToPC,int nTime);     
	//	BOOL CMES1Dlg::KeyStringAnalysis(CString strTVToPC);
	void CCOMMDlg::MinSize(int cx, int cy);
	void CCOMMDlg::WriteLogMessage(int logNum,CString strMessage);
	void CCOMMDlg::WriteLogMessage01(int logNum,CString strMessage);
	void CCOMMDlg::WriteLogMessage14(int logNum, CString strMessage);
	void CCOMMDlg::OnStartThread(CString parameter1,CString parameter2,CString parameter3, CString parameter4);
	void CCOMMDlg::SelectKey();
	void CCOMMDlg::WriteGetkey(CString keymsg, CString strGetkey);
	void CCOMMDlg::WriteGetkey1(CString keymsg, CString strGetkey);
	FILE *CCOMMDlg::OpenKeyFile(CString FilePath);
	//void CCOMMDlg::GetHostAddress(CString &strIPAddr);
	CString m_strLocalIP; //本机计算机IP
	CString m_strLocalName; //本机计算机名
	CString m_strLocalIP1; //本机计算机IP
	int GetLocalHostIPName(CString &sLocalName, CString &sIpAddress,CString &sIpAddress1); //获取本机名称IP
	
	CString m_Show_Comfig_Data;
	POINT old;
	int mytimer;
	afx_msg void OnBnClickedButtonConfirm();
	afx_msg void OnBnClickedButtonGetdata();
	afx_msg void OnBnClickedButtonStartBurnT();
	afx_msg void OnBnClickedCloseBurnT();
	unsigned short GetCrc16(CString strData, unsigned int len);

	afx_msg void OnBnClickedButtonOpen5();
	afx_msg void OnBnClickedButtonOpen6();
	afx_msg void OnBnClickedButtonDebugTest();
	afx_msg void OnBnClickedButtonExecute();
	afx_msg void OnBnClickedButton7();
	afx_msg void OnBnClickedButton8();
	afx_msg void OnBnClickedButton6();
	afx_msg void OnBnClickedCheckBurnmac();
	afx_msg void OnBnClickedCheckSingleBurn();
	afx_msg void OnBnClickedButtonBurnkey();
	afx_msg void OnBnClickedButtonKeyfile();
	afx_msg void OnBnClickedCheckKeytype();

	void CCOMMDlg::PrintLog(CString cstrMessage, BOOL bLeft);//打印日志
};


/*
   data  MODAL
  */
class Item{//
public:
	CString name;
	CString data;
	CString _max; //voltage maximum value 
	CString _min; //voltage minmun value
	int testType;//存入每一项测试值的类型 默认0：实际电压，设为 1：OK/NG。
	int voltageRange;//电压测试是否需要范围  默认0(no need)， 需要电压范围时设为 1.
	Item():name(""),data(""),_max(""),_min(""),testType(0),voltageRange(0){}
	void clear(){
		name = "";
		data = "";
		_max = "";
		_min = "";
        testType = 0;
		voltageRange = 0;
	}
};
class BoardItem{
public:
      vector<Item> Items; 
	  BoardItem()
	  {
		  InitatItems();
	  }
	  void clearVolageRange()
	  {
		  vector<Item>::iterator iter;
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
			 if(iter->voltageRange == 1  && iter->_max != "" &&  iter->_min != "" )
			 {
				iter->_max = "";
				iter->_min = "";
			 }
		  }
	  }
	  bool whetherVoltageHasSetType(CString name)
	  {
		  vector<Item>::iterator iter;
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
			 if(iter->voltageRange == 1 && iter->name == name)
			 {
				 return true;
			 }
		  }
		  return false;
	  }
	  bool judgeVoltage(CString name,double voltage)
	  {
		  vector<Item>::iterator iter;
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
			 if(iter->voltageRange == 1 && iter->name == name && iter->_max != "" &&  iter->_min != "" )
			 {
				 if( voltage >= atof(iter->_min) && voltage <= atof(iter->_max) )
					 return true;
				 else 
					 return false;
			 }
		  }
		  return false;
	  }

	  CString  findVoltageRange(CString name)
	  {
		  vector<Item>::iterator iter;
		  CString range;
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
			 if(iter->voltageRange == 1 && iter->name == name && iter->_max != "" &&  iter->_min != "" )
			 {
				 //if( voltage >= atof(iter->_min) && voltage <= atof(iter->_max) )
				range ="[" + iter->_min  + "-->" + iter->_max  +"]";
				return range;
			 }
		  }
		  return "";
	  }


	  void	ReadVoltageRangeToBuf(CString columnName,CString & voltage,int inOrout=0)
		  //inOrout =0 （读入到buf，从数据库或UI的值）inOrout =1 时buf的值给UI
	  {
		  vector<Item>::iterator iter;
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
			 if(iter->voltageRange == 1)//需要保存电压范围的
			 {
				 if(inOrout == 0)
				 {	 
					 if(columnName.Find(iter->name) != -1 && voltage != "")
					 {
						 if(columnName.Find("max") != -1)
							 iter->_max = voltage;
						 if(columnName.Find("min") != -1)
							 iter->_min = voltage;
					 }
				 }
				 if(inOrout == 1)
				 {	 
					 if(columnName.Find(iter->name) != -1 && iter->_max != "" && iter->_min != "")
					 {
						 if(columnName.Find("max") != -1)
							voltage = iter->_max ;//buf to UI
						 if(columnName.Find("min") != -1)
							voltage =  iter->_min ;//buf to UI
					 }
				 }
			 }			
		  }
	  }
	  // return insert sql string
	  CString insertString(CString tableName)
	  {
		  vector<Item>::iterator iter;
		  CString sql="",columns="",values="",tem;
		  bool flag = false;
		  sql.Format("insert into %s",tableName);
		  columns = "(";
		  values = "(";
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
				if(iter->data != "")
				{
					if(!flag)
						flag = true;
					//column
					columns+=iter->name;
					columns +=",";
					//values
					tem.Format("'%s'",iter->data);
					values += tem;
					values +=",";
				}
		  }

		  if(!flag)
			  return "";
		  //remove the last ","   if there is no ,
		  columns.Delete(columns.GetLength()-1,1);
		  values.Delete(values.GetLength()-1,1);

		  columns += ")";
		  values += ")";

		  sql += columns;
		  sql += "values";
		  sql += values;
		  return sql;
	  }
	  CString insertVoltageString(CString type)
	  {
		  vector<Item>::iterator iter;
		  CString sql="",columns="",values="",tem;
		  bool flag = false;
		  sql.Format("insert into pcba_setting");
		  columns = "(parameterType,";
	      tem.Format("'%s'",type);
		  values = "(" +tem +","; 
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
			  if(iter->voltageRange == 1)
			  {
				    if(iter->_max != "" && iter->_min != "" && iter->name != "")
					{
					  if(!flag)
						 flag = true;
						//column
						columns+=iter->name+"_min";
						columns +=",";
						columns+=iter->name+"_max";
						columns +=",";
						//values
						tem.Format("'%s'",iter->_min);
						values += tem;
						values +=",";
						tem.Format("'%s'",iter->_max);
						values += tem;
						values +=",";
					}
			  }
		  }

		  if(!flag)
			  return "";
		  //remove the last ","   if there is no ,
		  columns.Delete(columns.GetLength()-1,1);
		  values.Delete(values.GetLength()-1,1);

		  columns += ")";
		  values += ")";

		  sql += columns;
		  sql += "values";
		  sql += values;
		  return sql;
	  }

	  CString  updateVoltageString(CString type)
	  {
		  vector<Item>::iterator iter;
		  CString sql="",set="",values="",tem;
		  bool flag = false;
		  sql.Format("update pcba_setting set ");
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
			  if(iter->voltageRange == 1)
			  {
				    if(iter->_max != "" && iter->_min != "" && iter->name != "")
					{
					  if(!flag)
						 flag = true;
						//set
						tem.Format("'%s'",iter->_min);
						set+=iter->name+"_min=";
						set += tem + ",";
						//values
						tem.Format("'%s'",iter->_max);
						set+=iter->name+"_max=";
						set += tem + ",";
					}
			  }
		  }

		  if(!flag)
			  return "";
		  //remove the last ","   if there is no ,
		  set.Delete(set.GetLength()-1,1);
	      values.Format(" where parametertype='%s'",type);
		  set += values;
		  sql += set;
		  return sql;
	  }

	  void AddItem(CString name,CString data)
	  {
	      if(data == "")
			return;
		  vector<Item>::iterator iter;
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
			  if(iter->name == name)
			  {
				  iter->data = data;
					return;
			  }
		  }
	  }
	 
	  Item findItem(CString name)
	  {
		  Item tem;
		  tem.testType = -1;
		  vector<Item>::iterator iter;
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
			 if(iter->name == name)
				 return *iter;
		  }
		  return tem;
	  }
	  void clearData()
	  {
	      vector<Item>::iterator iter;
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
			  if(iter->data != "")
				iter->data = "";
		  }
	  }
	  CString createTableString(CString tableName)
	  {
		  vector<Item>::iterator iter;
		  CString sql="",columns="",values="",tem;
		  sql.Format("create table if not exists %s",tableName);
		  columns = "(";
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
			  if(iter->name != "")
			  {
				  columns += iter->name;
				  if(iter->name == "global_status" ||iter->name == "global_status_result")
					columns += " varchar(300),";
				  else
					  columns += " varchar(30),";
			  }
		  }
		  	  //remove the last ","   if there is no ,
		  columns.Delete(columns.GetLength()-1,1);
		  columns += ")";
          sql += columns;
          return sql;
	  }
	  CString createRangSettingTableString()//call this function if voltage range table does not exist.
	  {
		  vector<Item>::iterator iter;
		  CString sql="",columns="",values="",max,min;
		  sql.Format("create table if not exists %s","pcba_setting");
		  columns = "(";
		  columns +="parameterType varchar(30) not null primary key, audio_scale varchar(30),";
		  for(iter = Items.begin();iter != Items.end();iter++)
		  {
			  if(iter->voltageRange == 1)
			  {
				  max = iter->name + "_max" + " varchar(30),";
				  min = iter->name + "_min" + " varchar(30),";
				  columns += max;
				  columns += min;
			  }
		  }
		  //remove the last ","   if there is no ,
		  columns.Delete(columns.GetLength()-1,1);
		  columns += ")";
          sql += columns;
          return sql;
	  }
	  void InitatItems()
	  {
		  Item item;
		  // 对应数据库的列 数据库这里创建 注：只能增加，不能减少（减少会影响以创建表单的操作,也会失败）
		  item.name = "gongdanhao";             
		  Items.push_back(item);
		  item.clear();
		  item.name = "dingdanhao";  
		  Items.push_back(item); 
		  item.clear();
		  item.name = "zhubanhao";        
		  Items.push_back(item);
		  item.clear();
		  item.name = "zujianhao";          
		  Items.push_back(item);
		  item.clear();
		  item.name = "jihuahao";         
		  Items.push_back(item); 
		  item.clear();
		  item.name = "xianbie";          
		  Items.push_back(item);
          item.clear();
		  item.name = "ceshiwei";
		  Items.push_back(item);
		  item.clear();
		  item.name = "ceshiren";
		  Items.push_back(item);
		  item.clear();
		  item.name = "datetime";
		  Items.push_back(item);
		  item.clear();
		  item.name = "lnb_18v";
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  item.name = "lnb_13v";
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  //20 
		  item.name = "power_12v";
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();         
		  item.name = "power_5v";
          item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();  
		  item.name = "power_5v_tuner"; 
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item); 
		  item.clear();
		  item.name = "power_5v_con";    
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();     
		  item.name = "power_5v_led"; 
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);  
		  item.clear();      
		  item.name = "power_5v_hdmi"; 
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();    
		  item.name = "power_5v_plug"; 
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  item.name = "power_3_3v";
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  item.name = "power_3_3v_button";
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  item.name = "power_3_3v_con";
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  item.name = "power_3_3v_tuner";
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  //30	
     	  item.name = "power_2_5v";
		  item.voltageRange = 1;// need voltage range
     	  Items.push_back(item);
		  item.clear();
     	  item.name = "power_1_8v";
		  item.voltageRange = 1;// need voltage range
     	  Items.push_back(item);
		  item.clear();
     	  item.name = "power_1_5v";
		  item.voltageRange = 1;// need voltage range
    	  Items.push_back(item);
		  item.clear();
		  item.name = "power_1_35v";  
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
  		  item.name = "power_1_2v";
		  item.voltageRange = 1;// need voltage range
    	  Items.push_back(item);
		  item.clear();
   		  item.name = "power_1_1v";
		  item.voltageRange = 1;// need voltage range
  		  Items.push_back(item);
		  item.clear();
		  item.name = "power_1v";     
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  item.name = "eth_ledl_on";
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  item.name = "eth_ledl_off";
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  item.name = "eth_ledr_on";
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  item.name = "eth_ledr_off";
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  item.name = "scart_cvbs";
		  item.voltageRange = 1;// need voltage range
		  Items.push_back(item);
		  item.clear();
		  //40
		  item.name = "scart_rgb";
		  item.voltageRange = 1;// need voltage range
    	  Items.push_back(item);
		  item.clear();
     	  item.name = "scart_43";
		  item.voltageRange = 1;// need voltage range
    	  Items.push_back(item);
		  item.clear();
   		  item.name = "scart_169";
		  item.voltageRange = 1;// need voltage range
  		  Items.push_back(item);
		  item.clear();
          item.name = "audio_left";
		  item.voltageRange = 1;// need voltage range
          Items.push_back(item);
		  item.clear();
   		  item.name = "audio_right";
		  item.voltageRange = 1;// need voltage range
   		  Items.push_back(item);
		  item.clear();
     	  item.name = "eth";
		  Items.push_back(item);
		  item.clear();
		  item.name = "wifi";
		  Items.push_back(item);
		  item.clear();
		  item.name = "smart_card";
		  Items.push_back(item);
		  item.clear();
		  item.name = "nand_flash";
		  Items.push_back(item);
		  item.clear();
		  item.name = "norflash";
		  Items.push_back(item);
		  item.clear();
		  //50 
		  item.name = "ddr";
          Items.push_back(item);
		  item.clear();
          item.name = "mute";
          Items.push_back(item);
		  item.clear();
          item.name = "maxvol";
          Items.push_back(item);
		  item.clear();
          item.name = "hdmit_out";
		  item.testType = 1;//写ok/NG
          Items.push_back(item);
		  item.clear();
          item.name = "cvbs_out";
		  item.testType = 1;//写ok/NG
   		  Items.push_back(item);
		  item.clear();
		  item.name = "rgb_out";
		  item.testType = 1;//写ok/NG
   		  Items.push_back(item);
		  item.clear();
  		  item.name = "ypbpr_out";
		  item.testType = 1;//写ok/NG
		  Items.push_back(item);
		  item.clear();
		  item.name = "lnb_22khz";
		  Items.push_back(item);
		  item.clear();
		  item.name = "version";
		  Items.push_back(item);
		  item.clear();
		  item.name = "lowpowerwakeup";
		  Items.push_back(item);
		  item.clear();
		  item.name = "global_status";
		  Items.push_back(item);
		  item.clear();
		  //60
		  item.name = "global_status_result";
		  Items.push_back(item);
		  item.clear();
		  //add for audio frequence 20150418
		  item.name = "audio_freq";
		  item.voltageRange = 1;// need  range
		  Items.push_back(item);
		  item.clear();

		  item.name = "";
		  item.voltageRange = 1;// need voltage range
          Items.push_back(item);
		  item.clear();

	  }                                                                                                                                                      
};




//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMMDLG_H__36042558_379D_45A1_A1FB_08F61347A840__INCLUDED_)

/*
//10
dingdanhao   
zhubanhao   
zujianhao   
jihuahao    
xianbie     
ceshiwei    
ceshiren    
datetime    
lnb_18v     
lnb_13v     
/20	   
power_12v         
power_5v          
power_5v_con      
power_5v_led      
power_5v_hdmi     
power_5v_plug     
power_3_3v        
power_3_3v_button 
power_3_3v_con    
power_3_3v_tuner 
/30
power_2_5v        
power_1_8v        
power_1_5v        
power_1_2v        
power_1_1v        
eth_ledl_on       
eth_ledl_off  
eth_ledr_on           
eth_ledr_off        
scart_cvbs  
 /40       
scart_rgb           
scart_43            
scart_169           
audio_left          
audio_right         
eth                 
wifi                
smart_card          
nand_flash          
norflash      
 /50     
ddr                 
mute                
maxvol              
hdmit_out           
cvbs_out            
ypbpr_out           
lnb_22khz           
version             
lowpowerwakeup      
global_status  
 60    
global_status_result
  */
