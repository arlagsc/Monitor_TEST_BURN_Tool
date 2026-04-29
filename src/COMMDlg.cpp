// COMMDlg.cpp : implementation file
//

#include "stdafx.h"
#include "COMM.h"
#include "COMMDlg.h"
#include "Command.h"
#include "PromptDlg.h"
#include "MyEdit.h"
#include "RangSetting.h"
#include <math.h>
#include "afxdialogex.h"
#include <Sensapi.h>
#include "BurnMAC.h"
#include "CommonFun.h"
#include "md5.h"

#define TIMER_READ_ADAPTER 10			//add by hjy
#define TIMER_READ_ADAPTER1 11			//add by hjy

#pragma comment(lib, "Sensapi.lib")
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#define CONFIGMEG			_T("ConfigMessage")
#define RECVLEN				2048
CCommonFun m_CCommonFun;

//#define NO_FACTORY_TEST   //屏蔽->连接MES 打开->未连接MES
#define WRITE_MAC	//打开->写MAC进TV 屏蔽->从TV读MAC到MES

#define OPENBURNKEY  //打开->打开烧key功能
#define GET_MESKEY //打开->从MES获取key文件和keylog文件 

//#define USBSCAN    //打开->USB手动扫描 屏蔽->串口自动扫描
#define MES_CHECK   //屏蔽->只提示MES反馈的检查结果不影响测试流程   打开->MES反馈检查结果OK才能继续测试否则终止测试
//#define TEST_GETKEY  //打开->用清空按键测试从数据库获取key

//#define DEBUG_BURNKEY //打开->调试验证无mes烧key功能      屏蔽->关闭调试

//字符串宏定义
////////////////////////////////////////////////////////////////////
#define MAC_WIFI	_T("MacWifi5G")									
//下面是MES相关变量
//////////////////////////////////////////////////////////////////////
#include <mmsystem.h>												//
#pragma comment(lib,"winmm.lib")									//		
#include "WebService.h"												//
#include "Markup.h"													//
#include <map>														//
#include <vector>													//
#include <string>													//
#include "afxcmn.h"													//
#include "afxwin.h"													//
using namespace std;
using namespace System;//
                                                                    //
#ifdef GET_MESKEY                                                   //	
#using "GetDIPBinKeyA.dll"                                              //
using namespace GetDIPBinKeyA;                                          //
#using "GetDIPBinKeyB.dll"                                              //
using namespace GetDIPBinKeyB;
#endif		                                                        //
WebService  m_WebService;											//
                                                                    //
                                                                    //
CString Done;//用来判断执行的动作，主要是判断读MAC					//
char FieldName[30]={0};												//
char OrderID[20]={0};//LotSN 对应的订单号							//
char LotSN[60]={0};//为右板（板1）上的流水号值								//
//char LotSN1[32]={0};//为右板电视上的流水号值
char LotSN2[60] = { 0 };//为左板（板2）电视上的流水号值
char CusSNth[50];     //客户SN                                      //
char MacEth[32];//电视MAC地址										//
char EmmcId[50];//电视EmmcMAC地址                                   //
char UserParameterA[100];                                           //
char DeviceKey[50];//电视DeviceKey                                  //
//char* DeviceKey ="60f59b4cc8500LE517B1618330000001";              //
//char* LotSN="FUN484000084416230102996";//为电视上的SN值			//
                                                                    //
char* TestDevice="DIP 写号" ;//测试站点  该工具就用在写号站点		//
char UserName[32]  ;//用户名										//
char* ResourceName;//资源名称（电脑名称） --电脑名称				//
char WorkcenterName[8];//线体名										//
                                                                    //
std::map<CString, vector<CString> > mesSettingMap; //mes表格设置	//
std::map<CString, CString> mesDataMap;//mes订单数据					//
std::map<CString, CString> mesGetDataMap;//mes订单配置数据			//
std::map<CString, CString> mesGetWordMap;//mes订单预置数据			//
std::map<CString, CString> mesGetTimeMap;//获取服务器时间			//
std::map<CString, CString> mesCheckorSubmitMap;//mes检查数据		//
                                                                    //
multimap<string, vector<pair<string, string> > >multiMapTestData;	//
vector<pair<string, string> > vectorTestData;						//
char* charMesTestResult = "TestResult";								//
char* charMesTestItem = "TestItem";									//
char* charMesTestTime = "TestTime";									//
char* charMesTestValue = "TestValue";								//
char* charMesData = "Data";											//
char* charMesWriteData = "WriteData";								//
char* charMesWriteResult = "WriteResult";
char* charMesWrite = "Write";										//
CString cstrMesCusSNEth = _T("SN");                                 //
CString cstrMesMacEth = _T("MAC");									//
CString cstrMesMacWIFI = MAC_WIFI;							     	//
CString cstrMesEMMCId = _T("EMMCID");                               //
CString cstrMesdevicekey = _T("Rand");//乐融DeviceKey               //
char* cstrATV ="ATV"; 
CString strSubResult;
CString strSubResult1;

//
CString DEVICESN("");//右板osd升级用的SN，需上传mes
CString DEVICESN1("");//左板osd升级用的SN，需上传mes
bool ISdeviceSN = false;//判断板1是否提交deviceSN 
bool ISdeviceSN1 = false;//判断板2是否提交deviceSN 
bool Burnresult=false;
bool Burnresult1= false;
bool booldanban = false;
bool IsBurnresult = false;
bool IsBurnresult1 = false;
bool Getkeyresult = false;
bool Getkeysignalresult = false;
//bool Getkeyresult = false;
BOOL g_bExtiThread = FALSE;
BOOL g_bExtiThread1 = FALSE;
BOOL getkey_bExtiThread = FALSE;
BOOL signalgetkey_bExtiThread = FALSE;
BOOL IntoBurn = FALSE;
BOOL IntoBurn1 = FALSE;
BOOL QGcontrol = FALSE;  //线外烧录去掉与单片机通讯，取消抬气缸动作
//bool getmesdataSign;

//////////////////////网口烧录测试相变量//////////////////////////////
//bool IsPingSuccess(CString ipAddr);
//UINT SocketServerinit(LPVOID lpParam);
//UINT SocketServerinit1(LPVOID lpParam);
UINT Thread_GetKey(LPVOID lpParam);
UINT Thread_SignalGetkey(LPVOID lpParam);
UINT Thread_BurnKeyLeft(LPVOID lpParam);
UINT Thread_LocalBurnKey(LPVOID lpParam);
UINT Thread_BurnKeyRight(LPVOID lpParam);
//TCHAR* StringToChar(CString& str);
//BOOL KillProcessFromName(CString strProcessName);
BOOL MyIsNetworkAlive();
BOOL CheckNetIsOK(const CString sUpdateIP);
BOOL CheckNetIsOK1(const CString sUpdateIP);

SOCKADDR_IN addrSrv;//服务器地址
SOCKET sockSrv;//服务器socket
SOCKADDR_IN addrClient;//客户端
SOCKET sockConn;
SOCKADDR_IN addrSrv1;//服务器地址
SOCKET sockSrv1;//服务器socket
SOCKADDR_IN addrClient1;//客户端
SOCKET sockConn1;
//BOOL bSocketReset;
BOOL boolScanok = FALSE;
BOOL boolScanDataOK = FALSE ;
BOOL boolScanDataOK1 = FALSE;
BOOL boolTestOK = FALSE;
BOOL boolTestOK1 = FALSE;
BOOL boolCheckFail = FALSE;
BOOL boolScanSNDataOK = FALSE;
BOOL boolScanMACDataOK = FALSE;;
BOOL boolCheckRev = FALSE;
BOOL b_WifiMac = FALSE, b_emmcID = FALSE,b_deviceID = FALSE;
BOOL boolIsComTest = FALSE;
BOOL boolIsComTest1 = FALSE;
BOOL configFileLoadOk;
int intTimeOut = 3600000000;
CString strSWVersion("");
CString strBuildTime("");
CString strCheckMeg("");
CString strWriteMeg("");//烧录选择项
CString strReadMeg("");//从mes获取项
CString strMainKey("");
CString strMACMeg("");
CString strCheckFail("");
CString UserParameterA_MAC("");
CString UserParameterA_CusSN("");
CString CRCCHECKSUM;
BOOL boolSNRev = false;            //流水号检测结果
BOOL boolMACRev = false;           //MAC检测结果
BOOL boolCusSNRev = false;         //客户SN检测结果
BOOL boolSNRev1 = false;            //流水号检测结果
BOOL boolMACRev1 = false;           //MAC检测结果
BOOL boolCusSNRev1 = false;         //客户SN检测结果

CString strBurnFilePath("");           //burnSN/mac文件路径
CString m_FileData("");//脚本文件数据
CString KEYOrder("");
CString PIDData("");   //KeyOrder里读出的PID
CString DeviceIDData("");//KeyOrder里读出的DeviceID
CString strLotSN("");	//右板SN
CString strLotSN1("");	//左板SN
CString KeyFilePath("");     //Key path路径
CString KeyFilePath1("");     //Key path路径
CString CurrentDirectory(""); //当前软件进程位置
CString strGetData1("");
CString strGetData2("");
CString IscomTest("");//是否用串口方式测试端子
CString TestData("");
CString IsStopburnkey("");//是否停止烧key

CString	m_strCom5Data;
CString	m_strCom6Data;

CString m_strKeylog1; //右板Keylog文件
DWORD m_dwPos;

int intSnLength = 0; //SN数据长度
int deley = 0;          //抬气缸时间
bool SnReadOkFlag = false; //SN1读取OK
bool SnReadOkFlag2 = false; //SN2读取OK
bool SnClearFlag = false; //SN读取
bool IsIntoBurn = false;//确认是否进入烧录，判断是否要抬起气缸的标志量
bool IsIntoBurn1= false;



FILE *fpkey = NULL;
FILE *fpkey1 = NULL;
FILE *fpkey2 = NULL;
FILE *getkey = NULL;
/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

//bool arrBoardState[4] = {true,true,true,true};  //记录板的状态，false: 坏板
//bool arrBoard[4] = {false, false, false, false}; //记录板的数目，false:未测到此板号
int stradcChangInt(CString stradc);
Audio strAudioAdcChangInt(CString stradc);
bool caculateAudioADC(Audio t,int boardnum);
BoardItem  boardItem1;
BoardItem  boardItem2;
IdMapBuf idmapbuf;
static int TotalTime = 0;
BYTE testId1 = 0;//add by cy
//ly_add
bool ConnectSignOne = false;
bool ConnectSignTwo = false;
//ly_add
class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCOMMDlg dialog

CCOMMDlg::CCOMMDlg(CWnd* pParent /*=NULL*/)			//构造函数
	: CDialog(CCOMMDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCOMMDlg)
	m_strRXData = _T(""); 
	m_zujian = _T("");
	m_gongdan = _T("");
	m_laxian = _T("");
	m_ceshigong = _T("");
	m_ban1 = _T("");
	m_ban2 = _T("");
	m_currentport1 = _T("");
	m_currentport2 = _T("");
	m_port = _T("");
	m_stopBit = _T("");
	m_baud = _T("");
	m_bRepair = FALSE;
	m_strRXData2 = _T("");
	m_port2 = _T("");
	m_baud2 = _T("");
	m_port3 = _T("");
	m_baud3 = _T("");
	m_port4 = _T("");
	m_baud4 = _T("");
	m_port5 = _T("");
	m_baud5 = _T("");
	m_port6 = _T("");
	m_baud6 = _T("");
	m_bHex = FALSE;
	m_bDebug = FALSE;
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	m_brush.CreateSolidBrush(RGB(255,255,255));
	m_SuccFont.CreatePointFont(350,_T("Arial"));
	m_font.CreatePointFont(150,_T("宋体"));
	m_fontTime.CreatePointFont(150,_T("宋体"));
	/*
	m_font.CreateFont(50, // nHeight 
		30, // nWidth 
		0, // nEscapement 
		0, // nOrientation 
		FW_BOLD, // nWeight 
		FALSE, // bItalic 
		FALSE, // bUnderline 
		0, // cStrikeOut 
		ANSI_CHARSET, // nCharSet 
		OUT_DEFAULT_PRECIS, // nOutPrecision 
		CLIP_DEFAULT_PRECIS, // nClipPrecision 
		DEFAULT_QUALITY, // nQuality 
		DEFAULT_PITCH | FF_SWISS, // nPitchAndFamily 
		_T("Arial")); // lpszFac 
*/
}

/*	DDX_Text(pDX, IDC_EDIT1, m_ban);
	DDX_Text(pDX, IDC_EDIT2, m_zujian);
	DDX_Text(pDX, IDC_EDIT3, m_gongdan);
	DDX_Text(pDX, IDC_EDIT4, m_laxian);
	DDX_Text(pDX, IDC_EDIT5, m_ceshigong); */

void CCOMMDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCOMMDlg)
	DDX_Check(pDX, IDC_CHK_DEBUG, m_bDebug);
	DDX_Control(pDX, IDC_CHECK_LOG, m_Log);
	DDX_Control(pDX, IDC_EDIT_MANUL_SEND, m_danbuContent);
	DDX_Control(pDX, IDC_CHECK_BOARD3, m_checkBoard3);
	DDX_Control(pDX, IDC_CHECK_BOARD2, m_checkBoard2);
	DDX_Control(pDX, IDC_CHECK_BOARD1, m_checkBoard1);
	DDX_Control(pDX, IDC_EDIT_RECEIVE2, m_edtRXData2);
	DDX_Control(pDX, IDC_EDT_BAN2, m_edtBan2);
	DDX_Control(pDX, IDC_EDT_BAN1, m_edtBan1);
	DDX_Control(pDX, IDC_EDIT_RECEIVE, m_edtRXData);
	DDX_Control(pDX, IDC_MSCOMM, m_Comm);
	DDX_Text(pDX, IDC_EDIT_RECEIVE, m_strRXData);
	DDX_Text(pDX, IDC_EDT_ZUJIAN, m_zujian);
	DDX_Text(pDX, IDC_EDT_GONGDAN, m_gongdan);
	DDX_Text(pDX, IDC_EDT_LAXIAN, m_laxian);
	DDX_Text(pDX, IDC_EDT_CESHIGONG, m_ceshigong);
	DDX_Text(pDX, IDC_EDT_BAN1, m_ban1);
	DDX_Text(pDX, IDC_EDT_BAN2, m_ban2);
	DDX_CBString(pDX, IDC_COMBO_PORT, m_port);
	DDX_CBString(pDX, IDC_COMBO_STOP, m_stopBit);
	DDX_CBString(pDX, IDC_COMBO_BAUD, m_baud);
	DDX_Check(pDX, IDC_CHK_REPAIR, m_bRepair);
	DDX_Text(pDX, IDC_EDIT_RECEIVE2, m_strRXData2);
	DDX_Control(pDX, IDC_MSCOMM2, m_Comm2);
	DDX_CBString(pDX, IDC_COMBO_PORT2, m_port2);
	DDX_CBString(pDX, IDC_COMBO_BAUD2, m_baud2);
	DDX_Check(pDX, IDC_CHK_HEX, m_bHex);

	DDX_Control(pDX, IDC_LIST_DATA, m_list);
	DDX_Control(pDX, IDC_EDIT_SN2, m_IntoEdit);
	DDX_Control(pDX, IDC_BUTTON_INTO, m_Button_in);

	DDX_Text(pDX, IDC_EDIT_SN_LENGTH, m_strSNDataLength);
	DDX_Control(pDX, IDC_MSCOMM3, m_Comm3);
	DDX_CBString(pDX, IDC_COMBO_PORT3, m_port3);
	DDX_CBString(pDX, IDC_COMBO_BAUD3, m_baud3);
	DDX_Text(pDX, IDC_EDIT_SN1, m_strSNData);

	DDX_Control(pDX, IDC_MSCOMM4, m_Comm4);
	DDX_CBString(pDX, IDC_COMBO_PORT4, m_port4);
	DDX_CBString(pDX, IDC_COMBO_BAUD4, m_baud4);
	DDX_Text(pDX, IDC_EDIT_SN2, m_strSNData2);

	DDX_Control(pDX, IDC_MSCOMM5, m_Comm5);
	DDX_CBString(pDX, IDC_COMBO_PORT5, m_port5);
	DDX_CBString(pDX, IDC_COMBO_BAUD5, m_baud5);

	DDX_Control(pDX, IDC_MSCOMM6, m_Comm6);
	DDX_CBString(pDX, IDC_COMBO_PORT6, m_port6);
	DDX_CBString(pDX, IDC_COMBO_BAUD6, m_baud6);

//	DDX_Control(pDX, IDC_CHK_USB, m_checkUsb);
	DDX_Text(pDX, IDC_EDIT_JNUMBER, m_strUser);
	DDX_Text(pDX, IDC_EDIT_DELEY, m_strDeley);

#ifdef USBSCAN
	DDX_Control(pDX, IDC_EDIT_MAC_DATA, m_Check_MAC2);
	DDX_Control(pDX, IDC_EDIT_CusSN_DATA, m_Check_CusSN);
#endif

	DDX_Control(pDX, IDC_STATIC_SHOW_MESSAGE, m_psdinfo);
	DDX_Control(pDX, IDC_STATIC_SHOW_MESSAGE_R, m_psdinfo1);

//	DDX_Text(pDX, IDC_BUTTON_EXECUTE, m_strExecute);
	//}}AFX_DATA_MAP
}
void CCOMMDlg::UpdateControls()
{

#ifdef USBSCAN
	GetDlgItem(IDC_CHECK_SN)->EnableWindow(false);
	GetDlgItem(IDC_CHECK_MAC)->EnableWindow(false);
	GetDlgItem(IDC_CHECK_CusSN)->EnableWindow(false);
	GetDlgItem(IDC_EDIT_MAC_DATA)->EnableWindow(false);
	GetDlgItem(IDC_EDIT_CusSN_DATA)->EnableWindow(false);
#endif
	GetDlgItem(IDC_EDIT_SN_LENGTH)->EnableWindow(false);
	m_IntoEdit.SetFocus();
}
//void CCOMMDlg::WriteConfigData()
//{
//	CString strConfigData;
//	GetDlgItemText(IDC_EDT_GONGDAN,strConfigData);
//	sprintf(OrderID,"%s",strConfigData);
//	GetDlgItemText(IDC_EDT_LAXIAN,strConfigData);
//	::WritePrivateProfileString(CONFIGMEG,_T("WorkcenterName"),strConfigData,m_strConfigFile);
//	sprintf(WorkcenterName,"%s",strConfigData);
//	GetDlgItemText(IDC_EDIT_JNUMBER,strConfigData);
//	::WritePrivateProfileString(CONFIGMEG,"Jnumber",strConfigData,m_strConfigFile);
//	sprintf(UserName,"%s",strConfigData);
//
//
//
//	GetDlgItemText(IDC_EDIT_SN_LENGTH,strConfigData);
//#ifdef USBSCAN
//	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN))
//#endif
//	
//		::WritePrivateProfileString(CONFIGMEG,_T("SNDataLen"),strConfigData,m_strConfigFile);
//#ifdef USBSCAN
//	GetDlgItemText(IDC_EDIT_MAC_DATA,strConfigData);
//	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC))
//		::WritePrivateProfileString(CONFIGMEG,_T("MACDataLen"),strConfigData,m_strConfigFile);
//	GetDlgItemText(IDC_EDIT_CusSN_DATA,strConfigData);
//	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_CusSN))
//		::WritePrivateProfileString(CONFIGMEG,_T("CusSNDataLen"),strConfigData,m_strConfigFile);
//#endif
//}

void CCOMMDlg::FontSetting()//初始化字体设置
{
	m_ftCtrl.CreateFont( 20,
		0,
		0,
		0,
		FW_BOLD,
		FALSE,
		FALSE,
		0,
		DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY,
		DEFAULT_PITCH | FF_SWISS,
		_T("黑体"));
	m_psdinfo.SetFont(&m_ftCtrl);
	m_psdinfo1.SetFont(&m_ftCtrl);

	m_ftCtrl1.CreateFont(100,
		0,
		0,
		0,
		FW_BOLD,
		FALSE,
		FALSE,
		0,
		DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY,
		DEFAULT_PITCH | FF_SWISS,
		_T("黑体"));
	m_edtBan1.SetFont(&m_ftCtrl);
	m_edtBan2.SetFont(&m_ftCtrl);
}
BEGIN_MESSAGE_MAP(CCOMMDlg, CDialog)
	//{{AFX_MSG_MAP(CCOMMDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON_SEND, OnButtonSend)
	ON_BN_CLICKED(IDC_BUTTON_OPEN, OnBtnOpen)
	ON_BN_CLICKED(IDC_BTN_CLEAR, OnBtnClear)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_OPENFILE, OnBtnOpenfile)
	ON_BN_CLICKED(IDC_BTN_MODIFY, OnBtnModify)
	ON_BN_CLICKED(IDC_BTN_APPLY, OnBtnApply)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_MANUAL, OnBtnManual)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_CHK_REPAIR, OnChkRepair)
	ON_BN_CLICKED(IDC_BUTTON_OPEN2, OnButtonOpen2)
	ON_BN_CLICKED(IDC_CHK_HEX, OnChkHex)
	ON_BN_CLICKED(IDC_CHK_DEBUG, OnChkDebug)
	ON_BN_CLICKED(IDC_BTN_CLEAR2, OnBtnClear2)
#ifdef USBSCAN
	ON_BN_CLICKED(IDC_BTN_MODIFY2, OnBtnModify2)
	ON_BN_CLICKED(IDC_BTN_APPLY2, OnBtnApply2)
#endif
	ON_BN_CLICKED(IDC_BTN_CONFIG, OnBtnConfig)
	ON_BN_CLICKED(IDC_BUTTON_SETTING, OnButtonSetting)
	ON_EN_SETFOCUS(IDC_EDIT_MANUL_SEND, OnSetfocusEditManulSend)
	ON_EN_KILLFOCUS(IDC_EDIT_MANUL_SEND, OnKillfocusEditManulSend)
	ON_WM_MOUSEMOVE()
	ON_EN_CHANGE(IDC_EDIT_RECEIVE2, OnChangeEditReceive2)
	ON_EN_CHANGE(IDC_EDIT_RECEIVE, OnChangeEditReceive)
	ON_BN_CLICKED(IDC_STATIC_FILE, OnStaticFile)
	ON_EN_CHANGE(IDC_EDT_BAN1, OnChangeEdtBan1)
	ON_EN_CHANGE(IDC_EDT_BAN2, OnChangeEdtBan2)
	ON_BN_CLICKED(IDC_BUTTON_POWER, OnButtonPowerSend)
	//ON_EN_CHANGE(IDC_EDIT_test, OnChangeEDITtest)
	ON_BN_CLICKED(IDC_BUTTON_POWER2, OnButtonPowerSend2)
	//}}AFX_MSG_MAP
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BUTTON_BURN, &CCOMMDlg::OnClickedButtonBurn)
	ON_BN_CLICKED(IDC_BUTTON_RESET, &CCOMMDlg::OnBnClickedButtonReset)
	ON_BN_CLICKED(IDC_BUTTON_STOP, &CCOMMDlg::OnBnClickedButtonStop)
#ifdef USBSCAN
	ON_BN_CLICKED(IDC_CHECK_SN, &CCOMMDlg::OnBnClickedCheckSn)
	ON_BN_CLICKED(IDC_CHECK_MAC, &CCOMMDlg::OnBnClickedCheckMac)
	ON_BN_CLICKED(IDC_CHECK_CusSN, &CCOMMDlg::OnBnClickedCheckCusSN)
#endif
	ON_BN_CLICKED(IDC_BUTTON_INTO, &CCOMMDlg::OnBnClickedButtonInto)

	ON_BN_CLICKED(IDC_BUTTON_OPEN3, &CCOMMDlg::OnButtonOpen3)
	ON_BN_CLICKED(IDC_BUTTON_OPEN4, &CCOMMDlg::OnButtonOpen4)
	ON_EN_CHANGE(IDC_EDIT_SN1, &CCOMMDlg::OnEnChangeEditSn1)
	ON_EN_CHANGE(IDC_EDIT_SN2, &CCOMMDlg::OnEnChangeEditSn2)
//	ON_BN_CLICKED(IDC_CHK_USB, &CCOMMDlg::OnBnClickedChkUsb)
ON_BN_CLICKED(IDC_BUTTON_CONFIRM, &CCOMMDlg::OnBnClickedButtonConfirm)
ON_BN_CLICKED(IDC_BUTTON_GETDATA, &CCOMMDlg::OnBnClickedButtonGetdata)
ON_BN_CLICKED(IDC_BUTTON_START_BURN_T, &CCOMMDlg::OnBnClickedButtonStartBurnT)
ON_BN_CLICKED(IDC_CLOSE_BURN_T, &CCOMMDlg::OnBnClickedCloseBurnT)
ON_BN_CLICKED(IDC_BUTTON_OPEN5, &CCOMMDlg::OnBnClickedButtonOpen5)
ON_BN_CLICKED(IDC_BUTTON_OPEN6, &CCOMMDlg::OnBnClickedButtonOpen6)
ON_BN_CLICKED(IDC_BUTTON_DEBUG_TEST, &CCOMMDlg::OnBnClickedButtonDebugTest)
ON_BN_CLICKED(IDC_BUTTON_EXECUTE, &CCOMMDlg::OnBnClickedButtonExecute)
ON_BN_CLICKED(IDC_BUTTON7, &CCOMMDlg::OnBnClickedButton7)
ON_BN_CLICKED(IDC_BUTTON8, &CCOMMDlg::OnBnClickedButton8)
ON_BN_CLICKED(IDC_BUTTON6, &CCOMMDlg::OnBnClickedButton6)
ON_BN_CLICKED(IDC_CHECK_BURNMAC, &CCOMMDlg::OnBnClickedCheckBurnmac)
ON_BN_CLICKED(IDC_CHECK_SINGLE_BURN, &CCOMMDlg::OnBnClickedCheckSingleBurn)
ON_BN_CLICKED(IDC_BUTTON_BURNKEY, &CCOMMDlg::OnBnClickedButtonBurnkey)
ON_BN_CLICKED(IDC_BUTTON_KEYFILE, &CCOMMDlg::OnBnClickedButtonKeyfile)
ON_BN_CLICKED(IDC_CHECK_KEYTYPE, &CCOMMDlg::OnBnClickedCheckKeytype)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCOMMDlg message handlers

BOOL CCOMMDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	// TODO: Add extra initialization here

	///改变窗口大小 hide port 2 
	CWnd *pPicCtrl = GetDlgItem(IDC_STATIC_POS);
	CRect rc;
	pPicCtrl->GetWindowRect(&rc);
	pPicCtrl->ClientToScreen(rc);
	//CRect rect;
	//GetWindowRect( rect);
	//rect.right =  rect.right;// - rc.Width( ) - 15 ;
	
	//end
	CRect rect;    
	GetClientRect(&rect);     //取客户区大小  
	Old.x=rect.right-rect.left;
	Old.y=rect.bottom-rect.top;
	MoveWindow(rect,true);
	FontSetting();
#ifdef _DEBUG
#else
//	GetDlgItem(IDC_BUTTON_SEND)->ShowWindow(SW_HIDE);
#endif 
	
#if SKIP_VISTE_DATABASE
	//initate Mysql database 192.168.1.131 -P 3306 -u root -p36925812
	mysql_init(&mysql);
    //if(!mysql_real_connect(&mysql,"192.168.1.131","root","36925812","mtcpcba",3306,NULL,0)) 
	if(!mysql_real_connect(&mysql,"172.16.11.10","root","36925812","mtcpcba",3306,NULL,0)) 
	{
		//mydb为你所创建的数据库，3306为端口号，可自行设定 
		AfxMessageBox("数据库连接失败!!!"); 
		AfxGetMainWnd()->SendMessage(WM_CLOSE);
	}
	else
	{

	}
#endif

	m_bRcvSucc = true;	
	erroCount = 5;   //容错次数
	erroCount2 = 5;
	erroFlag = 2;
	m_nErrPoint = 0; 
	m_nErrPoint2 = 0;
	m_nErrBoardNum = 0;
/*	SetDlgItemText(IDC_COMBO_PORT,"1");
	SetDlgItemText(IDC_COMBO_BAUD,"9600");
	SetDlgItemText(IDC_COMBO_STOP,"1");  */
	//SetDlgItemText(IDC_COMBO_SEND,"CMD_IR");

	GetCurrentDirectory(300,m_strConfigFile.GetBuffer(300));  //取得当前运行路径
	m_strConfigFile.ReleaseBuffer();
	m_strConfigFile += "\\config.ini";
	GetCurrentDirectory(300, m_strConfigFile14.GetBuffer(300));  //取得当前运行路径
	m_strConfigFile14.ReleaseBuffer();
	m_strConfigFile14 += "\\config14.ini";


	m_sendData = ""; //发送总数据置为空
	//m_arrStrErrCode.SetSize(4);
	InitData();
	number = 1;
	mytimer = 0;
	n_StartData = 0;//赋值全局变量为0
	n_ReTest = 0;//赋值全局变量为0
	ControlID_Flag = BLUE;
// 	IscomTest = "N";
// 	IsStopburnkey = "N";
	configFileLoadOk = FALSE;

// 	CString strConfigData("");
// 	::GetPrivateProfileString(CONFIGMEG, _T("BurnMACfilePath"), _T(""), strConfigData.GetBuffer(300), 300, m_strConfigFile);
// 	strBurnFilePath = strConfigData;
// 	TestData = ReadTestFileData(strBurnFilePath);//读取测试脚步文件数据
// 	AfxMessageBox(TestData);

	m_list.SetImageList(&m_Image, LVSIL_SMALL);
	m_list.ModifyStyle(LVS_TYPEMASK, LVS_REPORT);
	m_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_FLATSB | LVS_EX_TWOCLICKACTIVATE | LVS_EX_GRIDLINES);
	m_list.InsertColumn(0, _T("数量"), LVCFMT_LEFT, 70);
	m_list.InsertColumn(1, _T("时间"), LVCFMT_LEFT, 200);
	m_list.InsertColumn(2, _T("上传结果"), LVCFMT_LEFT, 100);
	m_list.InsertColumn(3, _T("MAC"), LVCFMT_LEFT, 300);
	m_list.InsertColumn(4, _T("流水号"), LVCFMT_LEFT, 450);
	m_list.InsertColumn(5, _T("CUSTOMER_SN"), LVCFMT_LEFT, 550);

	//	ShowMessage(BLUE,_T("请输入有效员工号！"),0);
	Order_Flag = 0;//用来判断第次输入订单号

	m_bSet = FALSE;  //参数未设置
	m_checkBoard1.SetCheck(true);
	m_checkBoard2.SetCheck(true);

//	SetTimer(TIMER_READ_ADAPTER, 1000, NULL); //add by hjy

	ReadConfig(); 
	UpdateData(FALSE);
	//if ((!(m_laxian.IsEmpty())) && (!(m_ceshigong.IsEmpty())) && (!(m_zujian.IsEmpty())) && (!(m_gongdan.IsEmpty())))

	InitEditFont();

	CFont ftBtn;
	ftBtn.CreatePointFont(1000,_T("黑体"));
	CButton *btManual;
	btManual = (CButton*)GetDlgItem(IDC_BTN_MANUAL);
	btManual->SetFont(&ftBtn);
 
	//以下两个函数获取的是显示屏幕的大小，不包括任务栏等区域
	int screenwidth=GetSystemMetrics(SM_CXFULLSCREEN);
	int screenheight=GetSystemMetrics(SM_CYFULLSCREEN)+30;
	//以下两个函数获取的是真正屏幕的大小，即实际的大小
	int screenwidth_real=GetSystemMetrics(SM_CXSCREEN);
	int screenheight_real=GetSystemMetrics(SM_CYSCREEN);
	//前两个函数获取的大小可能是1440*844 ，后两个获取的就是1440*900
	//前两个函数获取的大小可能是1024*704 ，后两个获取的就是1024*768

//	SetWindowPos(FromHandle(GetSafeHwnd()),0,0,screenwidth,screenheight,SWP_NOZORDER);//具体大小自己设置

	//初始化 板一版二为选测状态
	//m_checkBoard1.SetCheck(true);
	//m_checkBoard2.SetCheck(true);
//	GetDlgItem(IDC_CHK_DEBUG)->EnableWindow(FALSE);
	GetDlgItem(IDC_BUTTON_SEND)->EnableWindow(false);
	GetDlgItem(IDC_EDIT_MANUL_SEND)->EnableWindow(false);

	if ((m_laxian != "") && (m_ceshigong != "") && (m_zujian != "") && (m_gongdan != "") && (m_strUser != "") && (m_strSNDataLength != "") && (m_strDeley != ""))
	{
		m_bSet = TRUE;  //参数已设置
#if SKIP_VISTE_DATABASE
		createTable(m_gongdan);
		ReadVoltageSetting(m_gongdan);
#endif		
	}
	else
	{
#ifdef USBSCAN
		OnBtnModify2();
#endif
		OnBtnModify();


		DisableButton(false);
	}
	//set the locat time as database time
	setSystemTime();
	m_CurTimer = SetTimer(2,1000,0);
	///改变窗口大小 hide port 2 
/*	CWnd *pPicCtrl = GetDlgItem(IDC_STATIC_POS);
	CRect rc;
	pPicCtrl->GetWindowRect(&rc);
	pPicCtrl->ClientToScreen(rc);
	CRect rect;
	GetWindowRect( rect);
	rect.right =  rect.right - rc.Width( ) - 15 ;
	MoveWindow(rect,true);
*/	//end


////////新控件状态初始化（add by dingyi）////////////
#ifdef USBSCAN
	GetDlgItem(IDC_EDIT_MAC_DATA)->EnableWindow(false);
	GetDlgItem(IDC_EDIT_SN_DATA)->EnableWindow(false);
	GetDlgItem(IDC_EDIT_CusSN_DATA)->EnableWindow(false);
#endif
	deley = _tstoi(LPCTSTR(m_strDeley));
	return TRUE;  // return TRUE  unless you set the focus to a control

}

void CCOMMDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CCOMMDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CCOMMDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

BEGIN_EVENTSINK_MAP(CCOMMDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(CCOMMDlg)
	ON_EVENT(CCOMMDlg, IDC_MSCOMM, 1, OnComm, VTS_NONE)
	ON_EVENT(CCOMMDlg, IDC_MSCOMM2, 1, OnComm2, VTS_NONE)
	ON_EVENT(CCOMMDlg, IDC_MSCOMM3, 1, OnComm3, VTS_NONE)
	ON_EVENT(CCOMMDlg, IDC_MSCOMM4, 1, OnComm4, VTS_NONE)
	ON_EVENT(CCOMMDlg, IDC_MSCOMM5, 1, OnComm5, VTS_NONE)
	ON_EVENT(CCOMMDlg, IDC_MSCOMM6, 1, OnComm6, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP() 

void CCOMMDlg::SN_Read_Open()
{
	if (!m_Comm.GetPortOpen())MessageBox("串口1未打开，需要先打开才能读取SN条码！");
	m_Comm.SetDTREnable(TRUE);
	m_Comm.SetRTSEnable(TRUE);
}
void CCOMMDlg::SN_Read_Close()
{
	m_Comm.SetDTREnable(FALSE);
	m_Comm.SetRTSEnable(FALSE);
}
BOOL CCOMMDlg::GetSNinfo()
{
	BOOL ok_flag = false;
	CString strGetData("");
	CString strtemp = _T("扫描流水号.....");
	//for(int i=0;i<2;i++)
	{
		SN_Read_Open();
		ShowInfo(strtemp, 4);
		Sleep(1000);
		if (SnReadOkFlag)
		{
			ShowInfo(LotSN, 4);
			ok_flag = true;
			SnReadOkFlag = false;
			//break;
		}
		SN_Read_Close();
		Sleep(1000);
	}
	SN_Read_Close();
	Sleep(100);
	return ok_flag;
}

void CCOMMDlg::GetMESData(char LSH[100] , int Board_No)
{	
	CString strShowMessage("");
	ADCGetInterfaceParameter("GETDATE",LSH,"SN", Board_No);//获取当前时间
	boolCheckFail = true;
	CString strWRMAC = (_T("MAC"));
	CString strWRMACaCUSSN = (_T("MAC/CustomerSN"));
	CString strGetMeg("");     //从mes获取项的过程变量
	BOOL boolDoulData = false;
	BOOL boolRev = ADCGetInterfaceParameter("DIPWRITE", LSH, "LOTSN", Board_No);//获取对应主键的数据
	if (!boolRev)
	{
		GetDlgItem(IDC_BUTTON_INTO)->EnableWindow(true);
		return;
	}
	CString strRev = mesCheckorSubmitMap[_T("ReturnResult")];//检查返回结果--CString 值为“1”或“0”
	//AfxMessageBox(strRev);
	int intRev = _ttoi(strRev);
	//if (!intRev)
	//{
	//	if (Board_No == 1)
	//	{
	//		strShowMessage.Format(_T("从MES取数据失败"));
	//		ShowMessage(RED, strShowMessage, 0);
	//	}
	//	else
	//	{
	//		strShowMessage.Format(_T("从MES取数据失败"));
	//		ShowMessage1(RED, strShowMessage, 0);
	//	}
	//	return;
	//}
	//else
	//{
		strGetMeg.Format(_T("MAC"));
		boolDoulData = true;
	//}
	//else
	//{
	//	strGetMeg = strWriteMeg;                                   //获取数据里选择的是SN或者MAC
	//}
	CString strRevOne = mesDataMap[strGetMeg];//从MES通过流水号获取得到MAC值
	if ("" != strRevOne)
	{
		CString cstritm0;
		cstritm0.Format(_T("%d"), number);
		m_list.InsertItem(0, cstritm0, 0);
		m_list.SetItemText(0, 1, mesGetTimeMap[_T("DATE")]);
		mesGetTimeMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉,防止时间显示都一样
		if (_T("MAC") == strGetMeg)
		{
			if (Board_No==1)
			{
			m_strMACData = strRevOne;
			}
			else
			{
			m_strMACData1 = strRevOne;
			}

			m_list.SetItemText(0, 3, (CString)strRevOne);
			strShowMessage.Format(_T("%s"), strRevOne);
		}
	}
	if (boolDoulData)
	{
		strGetMeg.Format(_T("SN"));
		CString strRevTwo = mesDataMap[strGetMeg];//从MES通过流水号值获取得到SN值
		if ("" != strRevTwo)
		{
			if (strWRMAC == strWriteMeg)
			{
				m_list.SetItemText(0, 4, (CString)strRevTwo);
				if (Board_No==1)
				{
					boolScanDataOK = true;
				}
				else
				{
					boolScanDataOK1 = true;
				}
				boolCheckFail = false;
			}
			if (strWRMACaCUSSN == strWriteMeg)
			{
				strGetMeg.Format(_T("CUSTSN"));//mesinterface.xml文件中读取custmerSN的关键字为CUSTSN
	            CString strRevThree = mesDataMap[strGetMeg];//从MES通过流水号获取得到CusSN值
	            if ("" != strRevThree)
	            {
		            m_list.SetItemText(0, 5, (CString)strRevThree);
                    //strShowMessage.Format(_T("%s\r\n%s"), strShowMessage, strRevTwo);
		            if (Board_No == 1)
		            {
			            m_strSNData = strRevThree;
			            boolScanDataOK = true;
		            }
		         	else
		            {
			        	m_strSNData1 = strRevThree;
			            boolScanDataOK1 = true;
					}
		        	boolCheckFail = false;
	            }
             }
		}
		

	}
	number++;
}

void CCOMMDlg::OnComm() 
{
	// TODO: Add your control notification handler code here
	VARIANT variant_inp;
	COleSafeArray safearray_inp;
	LONG len,k;
	BYTE rxdata[1024]; //设置BYTE数组 An 8-bit integerthat is not signed.
	//const char b[6] = {0x04,0x11,0xA1,0x23,0x45,'\0'};
	CString strtemp, strHex;
	CString strErrCode;
	CString strErr;
	CString strShowMessage("");
	CString strRev("");
	int intRev = 0;
	BOOL Rev;
	QGcontrol = FALSE;
	g_bExtiThread = FALSE;
	g_bExtiThread1 = FALSE;
	getkey_bExtiThread = FALSE;
	signalgetkey_bExtiThread = FALSE;

	//m_strSNData.Empty();
	//m_strMACData.Empty();
	//m_strDEVKEYData.Empty();
	//m_strSNData1.Empty();
	//m_strMACData1.Empty();
	//m_strDEVKEYData1.Empty();
	//static int erroCount = 2;   //容错次数
	//static int erroFlag = 2;	//出错处理标志，2：首次发现错误，1：出错后已经发送提起命令，0：已经收到AA指令并发送了测试数据

	//lcx text
	char adc;
	CString stradc, strFlag;
	static int adc_flag = 0;
	//end;
	if(m_Comm.GetCommEvent()==2) //事件值为2表示接收缓冲区内有字符
	{              
		//ShowInfo(m_Comm.GetCommEvent());ly_test
		variant_inp=m_Comm.GetInput(); //读缓冲区
		safearray_inp=variant_inp; //VARIANT型变量转换为ColeSafeArray型变量
		len=safearray_inp.GetOneDimSize(); //得到有效数据长度
		for(k=0;k<len;k++)
		{
			safearray_inp.GetElement(&k,rxdata+k);//转换为BYTE型数组
			
			BYTE bt=*(char*)(rxdata+k); //字符型
			//SetDlgItemText(IDC_EDIT_RECEIVE,"123");
			strtemp += ConvertStr(bt);
			strHex.Format("%02X ",bt); //将字符送入临时变量strtemp存放
			//lcx text
			adc = bt;
			if(adc=='#' || adc =='@')
				adc_flag = 1;
			if(adc_flag ==1)
			{
				stradc += adc;
			//	m_strRXData += adc;   //no display 
			}
			else
			//end
			if(bt == 0xdd)
				m_strRXData +=strtemp;
			else
				m_strRXData += strHex; //加入接收编辑框对应字符串
		}

		UpdateData(false);
		ScrollEditText(IDC_EDIT_RECEIVE);
		ScrollEditText(IDC_EDIT_RECEIVE2);

		PrintLog("OnComm接收到:" + strtemp,FALSE);
	//	GetDlgItem(IDC_EDT_BAN1)->SetWindowText("");
	//	GetDlgItem(IDC_EDT_BAN2)->SetWindowText("");
		//ly_update_长时间的进行界面显示会不会造成时间执行久了会出现错乱的情况
		//if(strtemp.Find("START_READY") !=-1)
		if((strtemp.Find("START_READY") !=-1) && ConnectSignOne)
		{
			strtemp += "\r\n 单片机连接成功！\r\n";
			ShowInfo(strtemp);
			ConnectSignOne = false;
		}
		//ly_update
		if (strtemp.Find("STOP_EXED") != -1)
		{
			strtemp += "\r\n 测试停止状态！\r\n";
			ShowInfo(strtemp);
			m_strSend = "";
			InitData();
			m_bSend = false;
			m_strSNData = "";
			UpdateData(false);
		}

		//handle burning task  03 08 09 0a
        if(m_strSend.Find("03ab01") != -1 || m_strSend.Find("0633ab") != -1 )
		{
			//08 BURN2 OK BURN1 FAILED
			//09 BURN1 OK  BURN2 FAILED
			if(strtemp.Find("TEST_SUCCESSED") != -1)
			{
				strtemp += "\r\n 板一，板二烧录成功\r\n";
				ShowInfo(strtemp);
				//继续发送
				SendBoard();
				m_sendData2 = m_sendData;
				SendBoard2(); // burn finished do the first time
				return;
			}
			else if(strtemp.Find("TEST_FAILED") != -1)
			{
				if(m_checkBoard1.GetCheck() == 1)
				{
					strtemp += "板一 ";
					ShowInfo("烧录1",1);
				}
				if(	m_checkBoard2.GetCheck() == 1)
				{
					strtemp += " 板二";
					ShowInfo("烧录2",2);
				}
				strtemp += "烧录失败\r\n";
				//StopSend();	
				return;
			}			
			else if((strtemp.Find("BURN_1_FAILED") != -1) && (m_checkBoard1.GetCheck() == 1)) 
			{
				strtemp += "板一烧录失败\r\n";
				ShowInfo("烧录1", 1);
				//StopSend();
				return ;
			}
			else if((strtemp.Find("BURN_2_FAILED") != -1)&& (m_checkBoard2.GetCheck() == 1 ))
			{
				strtemp += "板二烧录失败\r\n";
				ShowInfo("烧录2",2);
				//StopSend();	
				return ;
			}
			else
			{
				//继续发送
				SendBoard();
				m_sendData2 = m_sendData;
				SendBoard2(); // burn finished do the first time
				return;
			}
		}

		if (strtemp.Find("STOP_EXED") != -1)
		{
			////StopSend();// 一直发送回造成死循环
			//停止发送
			//	GetDlgItem(IDC_BTN_MANUAL)->EnableWindow();
		//	m_checkBoard1.EnableWindow(TRUE);
			m_checkBoard2.EnableWindow(TRUE);
			OnStopTimer();//停了计时器
			m_bSend = false; 
			SetDlgItemText(IDC_BTN_MANUAL,"启动");
		}
	
		if(strtemp.Find("START_DOWN") != -1 )
		{
			ClearEdit();
		}

		if (strtemp.Find("GET_SN") != -1)  //检查流水号
		{
			CString st;
			if (SnClearFlag == false)
			{
				InitData();
				ClearEdit();
				SnClearFlag = true;
			}
			if (SnReadOkFlag)
			{
				Rev = ADCCheckLotSN("DIPWRITE", LotSN, "LOTSN", "SN", 1); //提交流水号1到MES
				if (Rev)   //验证是否发送和反馈成功
				{
					strRev = mesCheckorSubmitMap[_T("ReturnResult")];
					intRev = _ttoi(strRev);
#ifdef MES_CHECK
					if (0 == intRev)
#else
					if (0)//== intRev)
#endif
					{
						strShowMessage.Format(_T("NG\r\n%s"), mesCheckorSubmitMap[_T("ReturnMessage")]);
						strtemp += strShowMessage;
						ShowInfo(strtemp);
						m_ban1 = strShowMessage;
						m_strSNData = "";
						m_strSNData2 = "";
						SnReadOkFlag = false;
						SnReadOkFlag2 = false;
						UpdateData(false);
						//StopSend();
						return;
					}
					else
					{
					//	ExecuteBurnMac(1);//add by hjy
						strLotSN = LotSN;
						st = LotSN;
						st += "MES返回流水号1验证正确\r\n";
						CString strGongzhuang;
						GetDlgItemText(IDC_EDT_CESHIGONG, strGongzhuang);
						strSubResult = strGongzhuang + _T(",");
						strtemp += st;
						ShowInfo(strtemp);
						if (0 == m_checkBoard2.GetCheck()) //单拼板测试
						{
							//GetMESData(LotSN, 1);
							//Sleep(50);
							if (IsStopburnkey == "N")
							{
								boolScanDataOK = true;
								signalgetkey_bExtiThread = TRUE;
								SignalGetkeyThread = AfxBeginThread(Thread_SignalGetkey, (LPVOID*)(this));
								//Getkeysignalresult = true;
							}
							SendData("01aa"); //通知MCU启动测试
							booldanban = true;
							
											  //Sleep(10);
						}
						else // 第二块板
						{
							if (SnReadOkFlag2)
							{
								Rev = ADCCheckLotSN("DIPWRITE", LotSN2, "LOTSN", "SN", 2); //提交流水号1到MES
								if (Rev)   //验证是否发送和反馈成功
								{

									strRev = mesCheckorSubmitMap[_T("ReturnResult")];
									intRev = _ttoi(strRev);
#ifdef MES_CHECK
									if (0 == intRev)
#else
									if (0)//== intRev)
#endif
									{
										strShowMessage.Format(_T("NG\r\n%s"), mesCheckorSubmitMap[_T("ReturnMessage")]);
										strtemp += strShowMessage;
										ShowInfo(strtemp,4);
										m_ban2 = strShowMessage;
										m_strSNData = "";
										m_strSNData2 = "";
										SnReadOkFlag = false;
										SnReadOkFlag2 = false;
										UpdateData(false);
										//StopSend2();
										return;
									}
									else
									{
										strLotSN1 = LotSN2;
										st = LotSN2;
										st += "MES返回流水号2验证正确\r\n";
										CString strGongzhuang;
										GetDlgItemText(IDC_EDT_CESHIGONG, strGongzhuang);
										strSubResult1 = strGongzhuang + _T(",");
										strtemp += st;
										ShowInfo(strtemp,4);
									//	ExecuteBurnMac(2); //add by hjy
										if (IsStopburnkey == "N")
										{
											boolScanDataOK = true;
											boolScanDataOK1 = true;
											//GetMESData(LotSN, 1);
											//Sleep(50);
											//GetMESData(LotSN2, 2);
											//Sleep(50);
											getkey_bExtiThread = TRUE;
											GetkeyThread = AfxBeginThread(Thread_GetKey, (LPVOID*)(this));
											//Getkeyresult = true;
										}
										SendData("01aa"); //通知MCU启动测试
										
														  //Sleep(10);
//#ifdef GET_MESKEY
//										CString getsnmsg;//生成GetSN文件，mes从中读取SN，add by dy
//										GetCurrentDirectory(300, CurrentDirectory.GetBuffer(300));
//										CurrentDirectory.ReleaseBuffer();
//										getsnmsg = strLotSN + "\n" + strLotSN1;
//										CurrentDirectory = CurrentDirectory + "\\GetSN.txt";
//										WriteGetkey(getsnmsg, CurrentDirectory);
//#endif										
									}
								}
								else
								{
									st = LotSN2;
									st += "流水号2发送MES错误,终止测试\r\n";
									strtemp += st;
									ShowInfo(st, 2);
									//StopSend2();
									return;
								}

							}
							else
							{
								//Send_ReadSN_Command("7e000801000201abcd"); //启动扫描
								strtemp = "扫描流水号2......\r\n";
								
								ShowInfo(strtemp,4);
								SendData("01eb"); //通知MCU未获取到条码
												  //Sleep(10);
							}
						}
					}
				}
				else
				{
					st = LotSN;
					st += "流水号1发送MES错误,终止测试\r\n";
					strtemp += st;
					ShowInfo(st, 1);
					//StopSend();
					return;
				}

			}
			else
			{
				//Send_ReadSN_Command("7e000801000201abcd"); //启动扫描
				strtemp = "扫描流水号1......\r\n";
				ShowInfo(strtemp);
				SendData("01eb"); //通知MCU未获取到条码
								  //Sleep(10);
			}
		}

		if (strtemp.Find("START_READY") != -1)
		{
		//	GetDlgItem(IDC_BTN_MANUAL)->EnableWindow();
			SnClearFlag = false;
			m_bSend = true;
			if(m_sendData == "")
			{
				MessageBox("发送数据为空，请打开发送文件！");
				return;
			} 
			//收到 START_READY 开始测试
		//	m_checkBoard1.EnableWindow(FALSE);
			m_checkBoard2.EnableWindow(FALSE);
		//	SetDlgItemText(IDC_BTN_MANUAL,"启动");
			//InitData();
			//ClearEdit();
			OnStartTimer();
			SetDlgItemText(IDC_BTN_MANUAL,"停止");
			
			if (m_bDebug)  //调试 0
			{
				return;//不发送自动发送下一条
			}else
			{
				SendBoard(); //发送第一条
				if(m_strSend.Find("03ab01") != -1 || m_strSend.Find("0633ab") != -1 )
				{
					//send burning board number
					//SendData();024401,024402

					if(m_checkBoard1.GetCheck() == 1&&m_checkBoard2.GetCheck() ==0)
					{
						SendData("024401");
						Sleep(10);
					}
					else if(m_checkBoard2.GetCheck() == 1&&m_checkBoard1.GetCheck() ==0)
					{
						SendData("024402");
						Sleep(10);
					}
					else 
					{
						SendData("024400");//both select or not send 024400
						Sleep(10);
					}
				}
				else
				{
					Sleep(1000);
					m_sendData2 = m_sendData;
					SendBoard2(); // burn finished do the first time
				}
			}
		}
		
		//audio
		if(stradc.Find("@") != -1)
		{
			adc_flag = 0;
			stradc.Replace("@","");
			Audio t= strAudioAdcChangInt(stradc);
			//对音频电压进行计算判断 strAudioAdcChangInt(CString stradc)
			if(caculateAudioADC(t,1))
			{
			//	bVoltageTest_r = TRUE; //add by hjy 
			//	voltage_audio = TRUE;
				strtemp="TEST_SUCCESSED";
			}
			else
			{
			//	bVoltageTest_r = FALSE; // add by hjy
			//	voltage_audio = FALSE;
				strtemp="TEST_FAILED";
				CString str_test;//liuyang_add 2016.10.21
				str_test.Format("\r\nt.freq=%d,vmin=%d,vmax=%d",t.freq,t.min,t.max);
				m_strRXData += str_test;
				UpdateData(false); 
				ScrollEditText(IDC_EDIT_RECEIVE);

			}
		}

		//adc caculate
		if(stradc.Find("#") != -1)
		{
			adc_flag = 0;

			stradc.Replace("#","");
			//对电压进行计算判断
			if(caculateADC(stradcChangInt(stradc)))
			{
				//正确 继续测试
			//	bVoltageTest_r = TRUE; //add by hjy
			//	voltage_adc = TRUE;
				strtemp="TEST_SUCCESSED\r\n V = "+ m_7490Adc;
			}
			else
			{
				//发送测试失败命令
			//	bVoltageTest_r = FALSE; //add by hjy
			//	voltage_adc = FALSE;
				strtemp="TEST_FAILED     V = " + m_7490Adc;
			}
		}

		if (boardfailed)
		{
			return;
		}
//	//	if (m_bSend)  //发送按钮为发送状态
		
		if (strtemp.Find("TEST_SUCCESSED") != -1)   //收到成功
			{
				CString test_Name,range; 
				test_Name = idmapbuf.findName(testId);
				//	ShowInfo("", m_nBoardNum);
				range = boardItem1.findVoltageRange(test_Name);
				range += "  Cur:";
				if(m_audio != "")
				   range += m_audio + "\n";
				else if(m_7490Adc != "")
					 range += m_7490Adc + "\n";

				//保存测试结果 保存测试id及对应的结果 testId
				saveResultToBuf(m_nBoardNum,testId,true);

				erroCount = 5;
				//erroFlag = 2;
				m_bRcvSucc = TRUE;
				if (m_nStart >= m_nErrPoint)
				{
					erroFlag = 2;
				}
			//	CString test_Name; 
				test_Name = idmapbuf.findName(testId);
				CString boardnum;
				boardnum.Format("%d",m_nBoardNum);
				if(m_Log.GetCheck() == 1)
					ShowInfo(range);
				strtemp += ":["+test_Name+"] ["+boardnum+"]";
				strSubResult += test_Name + _T("=OK,");
			//	voltage_audio = TRUE;
			//	voltage_adc = TRUE;//add by hjy
				ShowInfo(strtemp,3);
				if (m_bLastDate)//&&(test_Name!=""))  //是最后一条数据
				{
					//write data to database
				/*	
					if(!WriteToDB(m_gongdan+"board",m_nBoardNum))
					{
						//ShowInfo("写入数据库失败！");
						ShowInfo("没有写入数据库-1");
					}
					else
						ShowInfo("写入数据库成功！");
				*/
					if (IscomTest == "Y")
					{
						boolIsComTest = TRUE;
					}
					else
					{
						boolIsComTest = FALSE;
					}

					if (IsStopburnkey == "N")
					{
						if (IscomTest == "N")
						{
							m_ban1 = m_ban1 + _T("测试PASS，等待烧录");
					//		strSubResult = _T("TEST=OK,");
						}
						UpdateData(FALSE);
						m_bLastDate = FALSE;

						if (boolScanDataOK)
						{
							if (Getkeyresult || Getkeysignalresult)
							{
								boolTestOK = TRUE;//获取key完成且板卡功能测试OK
								ShowMessage(BLUE, _T("开始烧录"), 0);
							}
							else
							{
								boolTestOK = FALSE;
							}
						}
						else
						{
							ShowMessage(RED, _T("SN在MES校验失败，请重新扫码或查询数据库"), 0);
							//StopSend();
							return;
						}
						//SnReadOkFlag=false;
					}
					else
					{
						if (IscomTest == "N")
						{
							m_ban1 = m_ban1 + _T("测试PASS");
							PrintLog("电压测试PASS", FALSE);
							m_ban1 = m_ban1 + "\r\n" + _T("检测软件版本:");
							PrintLog("检测软件版本:", FALSE);
						//	strSubResult = _T("TEST=OK,");
						}
						UpdateData(FALSE);
						m_bLastDate = FALSE;

						SendComData("0751001b000000", "right");//获取版本号
						Sleep(500);
						if (Version_Right != "")
						{
							GetVersionFromMes(FALSE);
							if (MesVersion_Right == Version_Right)
							{
								m_ban1 = "软件版本OK";
								PrintLog("软件版本OK", FALSE);
							}
							else
							{
								m_ban1 = "软件版本检测错误\r\nMES:" + MesVersion_Right + "\r\nUART:" + Version_Right;
								ShowResult(RED, m_ban1, 0);
								PrintLog("软件版本NG", FALSE);
							}						
						}

						StopSend();
						StopSend2();
						ShowMessage(GREEN, _T("气缸抬起"), 0);
						ShowMessage1(GREEN, _T("气缸抬起"), 0);
						PrintLog("气缸抬起", FALSE);

						UpdateData(FALSE);

						return;
					}
				}

				if (m_bDebug)  //调试
				{
					return;//不发送自动发送下一条，气缸也不抬起。
				}
				else
				{
					SendBoard();					
				}
			}
		//	else if(strtemp.Find("TEST_FAILED") != -1)   //收到失败
		//	{
			//	voltage_audio = FALSE;
			//	voltage_adc = FALSE;//add by hjy
		//	}
			
		if ((strtemp.Find("TEST_FAILED") != -1) || (strtemp.Find("UART_ERROR") != -1)) // 收到错误或失败
			{
				CString test_Name,range; 
				test_Name = idmapbuf.findName(testId);
				//	ShowInfo("", m_nBoardNum);
				range = boardItem1.findVoltageRange(test_Name);
				range += "  Cur:";
				if(m_audio != "")
				   range += m_audio + "\n";
				else if(m_7490Adc != "")
					 range += m_7490Adc + "\n";

				//保存测试结果 
				saveResultToBuf(m_nBoardNum,testId,false);
				//m_nStart = 0;
				m_bRcvSucc = false;	
//				strtemp += ":["+test_Name+"] ["+boardnum+"]";
				ShowInfo(strtemp,3);
				//每一项都多测两次
				if(!m_bDebug)//调试不用多测
				{
					if(!ProcessError()) 
					{
						return;
					}
				}
				else
				{
					return;
				}
				if(m_Log.GetCheck() == 1)
					ShowInfo(range);
				strErr.Format("%s", test_Name);				
				ShowInfo(strErr, m_nBoardNum);
				CString strsub;
				strsub.Format(_T("TEST_%s=NG,"), strErr);
				strSubResult += strsub;
				//write to database 
			/*	if(!WriteToDB(m_gongdan+"error",m_nBoardNum))
				{
					//ShowInfo("写入数据库失败！");
					ShowInfo("没有写入数据库-2");
				}
				else
					ShowInfo("写入数据库成功！");
			*/
				if (m_bDebug)  //手动调试模式 
				{
					return;//不发送自动发送下一条，气缸也不抬起。
				}
				else
				{
					boardfailed = true;
					if(boardfailed && boardfailed2)
					{
						SendBoard(m_strEndData1);//发送一个总装的无效测试码不做判断，只用于切换屏幕显示
						EndTest();  //只要有错误就结束测试
					}
					return;
				}
			}	
	}
}

bool CCOMMDlg::GetVersionFromMes(BOOL Left)
{
	/*Char* IsMove;
	sprintf(IsMove, "%s", "8");*/
	//PrintLog("MES接口监控:", "右板开始调用GetModelBySN获取版本", RIGHT);
	CString strGetVersionFeedBack;

	CString strData;
	GetDlgItemText(IDC_EDT_GONGDAN, strData);
	sprintf(OrderID, "%s", strData);

	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_BOARD1))
	{
		strGetVersionFeedBack = m_WebService.GetModelBySN(LotSN, OrderID, "8"); //eg:0,美国,0,2
		PrintLog("GetModelBySN:" + strGetVersionFeedBack, FALSE);

	}
	//else if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_BOARD2))
	//{
	//	strGetVersionFeedBack = m_WebService.GetModelBySN(LotSN_L, OrderID, IsMove); //eg:0,美国,0,2
	//}
	//AfxMessageBox(strGetVersionFeedBack);
	//PrintLog("MES接口监控:", "右板结束调用GetModelBySN获取版本", RIGHT);
	int iVersionFeedBack = _ttoi(strGetVersionFeedBack.Left(1));
	if (iVersionFeedBack == 0)
	{
		//strGetMESVersion = strGetVersionFeedBack.Mid(2);
		MesVersion_Right = strGetVersionFeedBack.Mid(2);
		PrintLog("MES返回版本:" + MesVersion_Right, FALSE);
		/*int iGetDataLength = strGetVersionFeedBack.GetLength();
		strGetVersionFeedBack.MakeLower();
		CString strTmpVersion = strGetVersionFeedBack.Mid(2, iGetDataLength);
		if (strTmpVersion.Find("build") != -1)
		{
			int index = strTmpVersion.Find("build");
			strGetMESVersion = strTmpVersion.Mid(index + 6, 4);
		}
		else if (strTmpVersion.Find("eg") != -1)
		{
			int index = strTmpVersion.Find("eg");
			strGetMESVersion = strTmpVersion.Mid(index + 11, 4);
		}
		//::WritePrivateProfileString("COMM", "getMesVersion", strGetMESVersion, m_strConfigFile);*/
	}
	else
	{
		int iTemp = strGetVersionFeedBack.GetLength();
		CString strResult = strGetVersionFeedBack.Mid(2, iTemp);
		MessageBox(strResult);
		PrintLog("MES返回:" + strResult, FALSE);
		return false;
	}
	return true;
}

BOOL CCOMMDlg::InitComm()//初始化串口设置
{  
	int port = 0;
	CString strSet = "";
	CString strBaud,strStop;
	m_Comm.SetDTREnable(FALSE);
	m_Comm.SetRTSEnable(FALSE);
	if(m_Comm.GetPortOpen())
		m_Comm.SetPortOpen(FALSE);

	SetDlgItemText(IDC_COMBO_PORT, "1");
	port = GetDlgItemInt(IDC_COMBO_PORT);
	m_Comm.SetCommPort(port);   //选择com
	if( !m_Comm.GetPortOpen())
		m_Comm.SetPortOpen(TRUE);//打开串口
	else
		AfxMessageBox("Cannot open serial port");

	GetDlgItemText(IDC_COMBO_BAUD,strBaud);
	GetDlgItemText(IDC_COMBO_STOP,strStop);
	strSet = strBaud + ",n,8," + strStop;   //波特率，无校验，8个数据位，1个停止位

	m_Comm.SetSettings(strSet); //设置软件中的波特率，无校验，8个数据位，1个停止位
	//ly_update_增大缓冲区，减少界面阻塞情况
	SetupComm(m_Comm,1024,1024);
	//ly_update
	m_Comm.SetRThreshold(1); //触发事件的选择。
	//参数1表示每当串口接收缓冲区中有多于或等于1个字符时将引发一个接收数据的OnComm事件
	m_Comm.SetInputLen(0);  //设置当前接收区数据长度为0
	m_Comm.GetInput();//先预读缓冲区以清除残留数据

	return TRUE;
}

void CCOMMDlg::OnButtonSend() 
{
// TODO: Add your control notification handler code here
//IDC_BUTTON_SEND
	CString content,strBoardNum;
	GetDlgItemText(IDC_EDIT_MANUL_SEND,content);
	//ly_update_______用于去除括号
	if(content.Left(1) == "(")//去除前括号
	{
		content = content.Mid(1, content.GetLength() - 1);
	}
	while(content.Right(1) == " "  || content.Right(1) == ")")//去除后空格和后括号
	{
		content = content.Mid(0, content.GetLength() -1);
	}
	//ly_update
	if(content == ""  || content ==  "默认发送测试脚本命令")
	{
		SendBoard();//发送给单片机切换信源？
	}
	else
	{
		if(content.GetLength() == 4 && content.Left(2) == "01")
		{
			SendData(content);//发送数据给待测试板
			return;
		}
	 	if(content.Find("33") == -1 && content.Find("55") == -1 )
		{
			MessageBox("命令格式不正确,请按标准命令格式填写!");
			return;
		}
		strBoardNum = content.Mid(8,2);
		if(strBoardNum == "01")
			SendBoard(content);
		else if(strBoardNum == "02")
			SendBoard2(content);
	}	
}


BYTE CCOMMDlg::ConvertByte(CString data)
{
	if(data.Compare("CMD_IR") == 0)
		return CMD_IR; 
	if(data.Compare("CMD_DLY") == 0)
		return CMD_DLY;
	if(data.Compare("CMD_TYPE") == 0)
		return CMD_TYPE;
	if(data.Compare("CMD_BOARD") == 0)
		return CMD_BOARD;
	if(data.Compare("CMD_CURB") == 0)
		return CMD_CURB;
	if(data.Compare("CMD_IO") == 0)
		return CMD_IO;
	if(data.Compare("CMD_END") == 0)
		return CMD_END;
	return 0;
}

CString CCOMMDlg::ConvertStr(BYTE data)
{
	if((data & 0x7f) == (STOP_EXED & 0x7f))
		return "STOP_EXED";	
	if((data & 0x7f) == (START_READY & 0x7f))
		return "START_READY";
	if((data & 0x7f) == (START_TEST & 0x7f))
		return "START_TEST";
	if((data & 0x7f) == (START_DOWN & 0x7f))
		return "START_DOWN";	
	if((data & 0x7f) == (UART_ERROR & 0x7f))
		return "UART_ERROR";
	if((data & 0x7f) == (TEST_FAILED & 0x7f))
		return "TEST_FAILED";	
	if((data & 0x7f) == (TEST_SUCCESSED & 0x7f))
		return "TEST_SUCCESSED";
	if((data & 0x7f) == (TEST_05_FAILED & 0x7f))
		return "TEST_05_FAILED";
//
	if((data & 0x7f) == (0xdd & 0x7f))
		return "等待气缸.....\r\n";
	if((data & 0x7f) == (0x0a & 0x7f))
		return "BURN_1_FAILED";
	if((data & 0x7f) == (0x09 & 0x7f))
		return "BURN_2_FAILED";
	if ((data & 0x7f) == (GET_SN & 0x7f))
		return "GET_SN";
	if ((data & 0x7f) == (ACK_SN & 0x7f))
		return "ACK_SN";
	return "";
}

void CCOMMDlg::OnBtnOpen() 
{
	// TODO: Add your control notification handler code here
	CString csCaption;
	GetDlgItemText(IDC_BUTTON_OPEN,csCaption);
	if(csCaption.Compare("打开串口") == 0)  //执行打开动作
	{
		if(InitComm())
		{
			ConnectSignOne = true;
			GetDlgItem(IDC_BUTTON_SEND)->EnableWindow();
			GetDlgItem(IDC_COMBO_PORT)->EnableWindow(FALSE);
			GetDlgItem(IDC_COMBO_BAUD)->EnableWindow(FALSE);
			GetDlgItem(IDC_COMBO_STOP)->EnableWindow(FALSE);
			SetDlgItemText(IDC_BUTTON_OPEN,"关闭串口");
			//ly_add
			GetDlgItem(IDC_EDIT_LAUDIO_TOP)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_LAUDIO_BOTTOM)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_RAUDIO_TOP)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_RAUDIO_BOTTOM)->EnableWindow(FALSE);

			GetDlgItem(IDC_EDIT_PANEL_TOP)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_PANEL_BOTTOM)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_VOLTAGE_TOP)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_VOLTAGE_BOTTOM)->EnableWindow(FALSE);

			GetDlgItemText(IDC_EDIT_PANEL_TOP,voltage_top);
			GetDlgItemText(IDC_EDIT_PANEL_BOTTOM,voltage_bottom);
			GetDlgItemText(IDC_EDIT_VOLTAGE_TOP,five_voltage_top);
			GetDlgItemText(IDC_EDIT_VOLTAGE_BOTTOM,five_voltage_bottom);

			GetDlgItemText(IDC_EDIT_LAUDIO_TOP,leftaudio_voltage_top);
			GetDlgItemText(IDC_EDIT_LAUDIO_BOTTOM,leftaudio_voltage_bottom);
			GetDlgItemText(IDC_EDIT_RAUDIO_TOP,rightaudio_voltage_top);
			GetDlgItemText(IDC_EDIT_RAUDIO_BOTTOM,rightaudio_voltage_bottom);
			//ly
			UpdateData();
			::WritePrivateProfileString("COMM","port",m_port,m_strConfigFile);
			::WritePrivateProfileString("COMM","baudRate",m_baud,m_strConfigFile);
			::WritePrivateProfileString("COMM","stopBit",m_stopBit,m_strConfigFile);
			::WritePrivateProfileString("COMM","openBtn","1",m_strConfigFile);
			//ly_add
			::WritePrivateProfileString("COMM","voltage_top",voltage_top,m_strConfigFile);
			::WritePrivateProfileString("COMM","voltage_bottom",voltage_bottom,m_strConfigFile);
			::WritePrivateProfileString("COMM","five_voltage_top",five_voltage_top,m_strConfigFile);
			::WritePrivateProfileString("COMM","five_voltage_bottom",five_voltage_bottom,m_strConfigFile);

			::WritePrivateProfileString("COMM", "leftaudio_voltage_top",leftaudio_voltage_top,m_strConfigFile);
			::WritePrivateProfileString("COMM", "leftaudio_voltage_bottom",leftaudio_voltage_bottom,m_strConfigFile);
			::WritePrivateProfileString("COMM", "rightaudio_voltage_top",rightaudio_voltage_top,m_strConfigFile);
			::WritePrivateProfileString("COMM", "rightaudio_voltage_bottom",rightaudio_voltage_bottom,m_strConfigFile);
			//ly
		}
	} else //执行关闭动作
	{
		m_Comm.SetPortOpen(FALSE);
		GetDlgItem(IDC_BUTTON_SEND)->EnableWindow(FALSE);
		GetDlgItem(IDC_COMBO_PORT)->EnableWindow();
		GetDlgItem(IDC_COMBO_BAUD)->EnableWindow();
		GetDlgItem(IDC_COMBO_STOP)->EnableWindow();
//		GetDlgItem(IDC_BTN_MANUAL)->EnableWindow(FALSE);
		//ly_add
		GetDlgItem(IDC_EDIT_PANEL_TOP)->EnableWindow();
		GetDlgItem(IDC_EDIT_PANEL_BOTTOM)->EnableWindow();
		GetDlgItem(IDC_EDIT_VOLTAGE_TOP)->EnableWindow();
		GetDlgItem(IDC_EDIT_VOLTAGE_BOTTOM)->EnableWindow();
		GetDlgItem(IDC_EDIT_LAUDIO_TOP)->EnableWindow();
		GetDlgItem(IDC_EDIT_LAUDIO_BOTTOM)->EnableWindow();
		GetDlgItem(IDC_EDIT_RAUDIO_TOP)->EnableWindow();
		GetDlgItem(IDC_EDIT_RAUDIO_BOTTOM)->EnableWindow();
		//ly
		SetDlgItemText(IDC_BUTTON_OPEN,"打开串口");
		SetDlgItemText(IDC_BUTTON_SEND,"发送");
		::WritePrivateProfileString("COMM","openBtn","0",m_strConfigFile);
		m_bRcvSucc = false;
		//KillTimer(1);
	}
}

void CCOMMDlg::OnBtnClear() 
{

	ClearEdit();
// TODO: Add your control notification handler code here
//IDC_BUTTON_SEND
#if 0
	CString sCaption;
	GetDlgItemText(IDC_BUTTON_SEND,sCaption);
	m_Comm.SetInputLen(0);



	if ( 1 ) //s Caption == "发送")		
	{
#if 1//0: 调试模式
		if (!m_bSet)  //没有进行参数设置或设置不完整
		{
			MessageBox("参数设置不完整，请按<修改>按钮进行设置！");
			return;
		}
#endif		
		if(m_sendData == "")
		{
			MessageBox("发送数据为空，请打开发送文件！");
			return;
		} 	
		InitData();
	//	m_bSend = true;
		SendBoard();

	}else
	{
		//StopSend();
	}
#endif	
	
	CFile file;
	int len;
	int burnredayback;
	unsigned short checksum;
	CString KeyAllPath;
	CString strHex;
	CString strChecksum = _T("");
	CString sDataTemp = _T("");
	CString strShowMessage = _T("");
	//KeyAllPath = KeyFilePath_Name;
	//
	//	dynamic_cast<CCOMMDlg*>(AfxGetMainWnd())->m_ban1 = sDataTemp;
	//	dynamic_cast<CCOMMDlg*>(AfxGetMainWnd())->ShowResult(GREEN, dynamic_cast<CCOMMDlg*>(AfxGetMainWnd())->m_ban1, 0);

	//	//		AfxMessageBox(sDataTemp);
	//	int icount = sDataTemp.GetLength();
	//	checksum = GetCrc16(sDataTemp, icount);
	//	strChecksum.Format("%02X", checksum);
	//	int cslen = strChecksum.GetLength();
	//	if (cslen != 4)
	//	{
	//		if (cslen == 1)
	//		{
	//			strChecksum = _T("000") + strChecksum;
	//		}
	//		else if (cslen == 2)
	//		{
	//			strChecksum = _T("00") + strChecksum;
	//		}
	//		else if (cslen == 3)
	//		{
	//			strChecksum = _T("0") + strChecksum;
	//		}
	//	}

		CString strSendKeyCommand;
		//strSendKeyCommand = _T("09510046") + strChecksum + _T("041400");
		//strSendKeyCommand = _T("09510046") + strChecksum + _T("00");
		//SendComData(strSendKeyCommand, board);

		//sDataTemp = _T("09510047") + sDataTemp + _T("00");
		//m_strKeyCommand = sDataTemp;
		//		AfxMessageBox(strSendKeyCommand + _T("\r\n") + sDataTemp);
		//		SetDlgItemText(IDC_EDIT_KEY, strSendKeyCommand + _T("\r\n") + sDataTemp);
		//以下串口

		//m_strKeyCommand = _T("0751001b000000");//菜单
		//m_strKeyCommand = _T("0751000a000000");//工厂模式
		//m_strKeyCommand = _T("09510044D48F013000");//烧录hdcp14
		m_strKeyCommand = _T("095100467724041400");//烧录hdcp22
		SendComData(m_strKeyCommand, "right");
		UpdateData(false);
		//m_ban1 = m_strCom5Data;
		AfxMessageBox(m_strCom5Data);
		ShowResult(GREEN, m_strCom5Data, 0);
		dynamic_cast<CCOMMDlg*>(AfxGetMainWnd())->m_ban1 = "test";
		AfxMessageBox(m_strCom5Data);
		dynamic_cast<CCOMMDlg*>(AfxGetMainWnd())->ShowResult(GREEN, dynamic_cast<CCOMMDlg*>(AfxGetMainWnd())->m_ban1, 0);
 
}

//把一个字符数组转换成十六进制值数组
BYTE* CCOMMDlg::CharToByte(BYTE *data, UINT len)
{
#if 0
	BYTE count = 1;
	UINT i;
	BYTE ch;
	
	for(i=0; i<len; i++)
	{	
		ch = data[i];

		if(ch == 10 || ch == 13 || ch == 32)//忽略换行回车空格
			continue;
		if(ch != '(')

		else if((ch >= '0')&&(ch <= '9'))
			data[i] = ch-0x30;
        else if((ch>='A')&&(ch<='F'))
			data[i] = ch-'A'+10;
        else if((ch>='a')&&(ch<='f'))
			data[i] = ch-'a'+10;
	}	


#else 
	UINT i;
	BYTE ch;

	for(i=0; i<len; i++)
	{	
		ch = data[i];
		//if(ch == 10 || ch == 13 || ch == 32)//忽略换行回车空格
		//	continue;
		//else 
		if((ch >= '0')&&(ch <= '9'))
			data[i] = ch-0x30;
        else if((ch>='A')&&(ch<='F'))
			data[i] = ch-'A'+10;
        else if((ch>='a')&&(ch<='f'))
			data[i] = ch-'a'+10;
	}
	return data;
#endif
}

//这是一个将字符转换为相应的十六进制值的函数
//功能：若是在0-F之间的字符，则转换为相应的十六进制字符，否则返回-1
char CCOMMDlg::ConvertHexChar(char ch)
{
	if((ch>='0')&&(ch<='9'))
        return ch-0x30;
     else if((ch>='A')&&(ch<='F'))
        return ch-'A'+10;
     else if((ch>='a')&&(ch<='f'))
        return ch-'a'+10;
     else return (-1);
}

//由于这个转换函数的格式限制，在发送框中的十六制字符应该每两个字符之间插入一个空隔
//如：A1 23 45 0B 00 29
//CByteArray是一个动态字节数组
int CCOMMDlg::String2Hex(CString str, CByteArray &senddata)
{
	int hexdata,lowhexdata;
	int hexdatalen=0;
	int len=str.GetLength();
	senddata.SetSize(len / 2);
	for(int i=0;i<len;)
	{
        char lstr,hstr=str[i];
        if(hstr==' ')
        {
			i++;
			continue;
        }
        i++;
        if(i>=len)
			break;
        lstr=str[i];
        hexdata=ConvertHexChar(hstr);
        lowhexdata=ConvertHexChar(lstr);
        if((hexdata==16)||(lowhexdata==16))
			break;
        else
			hexdata=hexdata*16+lowhexdata;
        i++;
        senddata[hexdatalen]=(char)hexdata;
        hexdatalen++;
	}
	senddata.SetSize(hexdatalen);
	return hexdatalen;
}

//发送数据到串口
//sData:待发送的数据
void CCOMMDlg::SendData(CString sData)
{
	PrintLog("SendData1 发送给MCU:" + sData,FALSE );
	m_strRXData=m_strRXData + sData + "\r\n"; //显示到信息框
	UpdateData(false);
	ScrollEditText(IDC_EDIT_RECEIVE);
	ScrollEditText(IDC_EDIT_RECEIVE2);
	
#if 1
    CByteArray hexdata;
    int len=String2Hex(sData,hexdata); //此处返回的len可以用于计算发送了多少个十六进制数
	//String2Hex("A1 52",hexdata);

	//ly_?这里有可能出现丢包情况吗？以至于单片机未收到数据，可以进行多次发送吗？
    m_Comm.SetOutput(COleVariant(hexdata)); //发送十六进制数据
#else
    CByteArray hexdata;
	CByteArray tmp;
	UINT ch;

	//VARIANT   va;   
	//va.vt=VT_I4;//指明整型数据  
	
	tmp.SetSize(1);

    int len=String2Hex(sData,hexdata); //此处返回的len可以用于计算发送了多少个十六进制数
	//String2Hex("A1 52",hexdata);
	unsigned char *a = hexdata.GetData();
	for(int i = 0; i < hexdata.GetSize(); i++)
	{
		ch = *(a+i);
		tmp[0] = ch;
		//va.lVal=ch;
		//ly_?这里有可能出现长时间占用cpu的情况吗？
		m_Comm.SetOutput(COleVariant(tmp)); //发送十六进制数据
		//m_Comm.SetOutput(va); //发送十六进制数据
		Sleep(5);
	}
	//return TRUE;
#endif
}
void CCOMMDlg::SendRightTestData(CString sData)
{

	m_strRXData = m_strRXData + sData + "\r\n"; //显示到信息框
	UpdateData(false);
	ScrollEditText(IDC_EDIT_RECEIVE);
	ScrollEditText(IDC_EDIT_RECEIVE2);


	CByteArray hexdata;
	int len = String2Hex(sData, hexdata); //此处返回的len可以用于计算发送了多少个十六进制数
										  //String2Hex("A1 52",hexdata);

										  //ly_?这里有可能出现丢包情况吗？以至于单片机未收到数据，可以进行多次发送吗？
	m_Comm5.SetOutput(COleVariant(hexdata)); //发送十六进制数据
}

void CCOMMDlg::SendLeftTestData(CString sData)
{

	m_strRXData = m_strRXData + sData + "\r\n"; //显示到信息框
	UpdateData(false);
	ScrollEditText(IDC_EDIT_RECEIVE);
	ScrollEditText(IDC_EDIT_RECEIVE2);


	CByteArray hexdata;
	int len = String2Hex(sData, hexdata); //此处返回的len可以用于计算发送了多少个十六进制数
										  //String2Hex("A1 52",hexdata);

										  //ly_?这里有可能出现丢包情况吗？以至于单片机未收到数据，可以进行多次发送吗？
	m_Comm6.SetOutput(COleVariant(hexdata)); //发送十六进制数据
}
void CCOMMDlg::SendData2(CString sData)
{
	PrintLog("SendData2发送给MCU:" + sData, true);
	m_strRXData2=m_strRXData2 + sData + "\r\n"; //显示到信息框
	UpdateData(false);
	ScrollEditText(IDC_EDIT_RECEIVE);
	ScrollEditText(IDC_EDIT_RECEIVE2);
	
#if 1
    CByteArray hexdata;
    int len=String2Hex(sData,hexdata); //此处返回的len可以用于计算发送了多少个十六进制数
	//String2Hex("A1 52",hexdata);
    m_Comm2.SetOutput(COleVariant(hexdata)); //发送十六进制数据
#else
    CByteArray hexdata;
	CByteArray tmp;
	UINT ch;

	//VARIANT   va;   
	//va.vt=VT_I4;//指明整型数据  
	
	tmp.SetSize(1);

    int len=String2Hex(sData,hexdata); //此处返回的len可以用于计算发送了多少个十六进制数
	//String2Hex("A1 52",hexdata);
	unsigned char *a = hexdata.GetData();
	for(int i = 0; i < hexdata.GetSize(); i++)
	{
		ch = *(a+i);
		tmp[0] = ch;
		//va.lVal=ch;
		m_Comm2.SetOutput(COleVariant(tmp)); //发送十六进制数据
		//m_Comm.SetOutput(va); //发送十六进制数据
		Sleep(5);
	}
	//return TRUE;
#endif
}

void CCOMMDlg::SendStopData(CString sData)
{
	//m_strRXData = m_strRXData + sData + "\r\n"; //显示到信息框
	//UpdateData(false);
	//ScrollEditText(IDC_EDIT_RECEIVE);
	//ScrollEditText(IDC_EDIT_RECEIVE2);

	m_psdinfo1.SetWindowText(sData);
	CByteArray hexdata;
	int len = String2Hex(sData, hexdata); //此处返回的len可以用于计算发送了多少个十六进制数
										  //String2Hex("A1 52",hexdata);

										  //ly_?这里有可能出现丢包情况吗？以至于单片机未收到数据，可以进行多次发送吗？
	m_Comm.SetOutput(COleVariant(hexdata)); //发送十六进制数据
}
void CCOMMDlg::SendStopData2(CString sData)
{
	//m_strRXData2 = m_strRXData2 + sData + "\r\n"; //显示到信息框
	//UpdateData(false);
	//ScrollEditText(IDC_EDIT_RECEIVE);
	//ScrollEditText(IDC_EDIT_RECEIVE2);

	m_psdinfo.SetWindowText(sData);
	CByteArray hexdata;
	int len = String2Hex(sData, hexdata); //此处返回的len可以用于计算发送了多少个十六进制数
										  //String2Hex("A1 52",hexdata);
	m_Comm2.SetOutput(COleVariant(hexdata)); //发送十六进制数据
}

void CCOMMDlg::Send_ReadSN_Command(CString sData)
{

	m_strRXData = m_strRXData + sData + "\r\n"; //显示到信息框
	UpdateData(false);
	ScrollEditText(IDC_EDIT_RECEIVE);
	ScrollEditText(IDC_EDIT_RECEIVE2);

#if 1
	CByteArray hexdata;
	int len = String2Hex(sData, hexdata); //此处返回的len可以用于计算发送了多少个十六进制数
										  //String2Hex("A1 52",hexdata);

										  //ly_?这里有可能出现丢包情况吗？以至于单片机未收到数据，可以进行多次发送吗？
	m_Comm3.SetOutput(COleVariant(hexdata)); //发送十六进制数据
#else
	CByteArray hexdata;
	CByteArray tmp;
	UINT ch;

	//VARIANT   va;   
	//va.vt=VT_I4;//指明整型数据  

	tmp.SetSize(1);

	int len = String2Hex(sData, hexdata); //此处返回的len可以用于计算发送了多少个十六进制数
										  //String2Hex("A1 52",hexdata);
	unsigned char *a = hexdata.GetData();
	for (int i = 0; i < hexdata.GetSize(); i++)
	{
		ch = *(a + i);
		tmp[0] = ch;
		//va.lVal=ch;
		//ly_?这里有可能出现长时间占用cpu的情况吗？
		m_Comm.SetOutput(COleVariant(tmp)); //发送十六进制数据
											//m_Comm.SetOutput(va); //发送十六进制数据
		Sleep(5);
	}
	//return TRUE;
#endif
}
//hjy add
/*
void CCOMMDlg::TestResult()
{
	GetDlgItem(IDC_EDT_BAN1)->SetWindowText("");
	GetDlgItem(IDC_EDT_BAN2)->SetWindowText("");
	m_edtBan1.SetFont(&m_ftCtrl1);
	m_edtBan2.SetFont(&m_ftCtrl1);
//	ShowResult(GREEN, _T("PASS"), 0);
	//	ShowMessage(BLACK, "", 0);
	//	ShowMessage1(BLACK, "", 0);
	//	GetDlgItem(IDC_EDT_BAN1)->SetWindowText("");
	CString strlotSN("");
	strlotSN.Format("%s", LotSN);
	CString strlotSN2("");
	strlotSN2.Format("%s", LotSN2);

	if (R_HDMIVGA_TEST)
	{
	//	if (voltage_adc&&voltage_audio)
		if(bVoltageTest_r)
		{
			//	ShowMessage(GREEN, _T("PASS"), 0);

			bool bresult = WriteResultMES(LotSN, "PASS", "PASS", 1);
			if (bresult)
			{
				//	m_picture1.SetBitmap(bitmap_pass);
				ShowResult(GREEN, _T("PASS"), 0);
				m_strRXData += m_strRXData + _T("\r\n")+_T(" 右板测试PASS，上传MES成功\r\n");
			}
			else
			{
				//	m_picture1.SetBitmap(bitmap_ng);
				ShowResult(RED, _T("NG"), 0);
				m_strRXData += m_strRXData + _T("\r\n")  + _T(" 右板测试PASS，上传MES失败！\r\n");
			}
		}
		else
		{
			ShowResult(RED, _T("NG"), 0);
			//	m_picture1.SetBitmap(bitmap_ng);
		//	bool bresult = WriteResultMES(LotSN, "FAIL", "Voltage test:NG", 1);
			m_strRXData += m_strRXData + _T("\r\n")  + _T(" 右板电压测试NG\r\n");
		}
	}
	else
	{
		ShowResult(RED, _T("NG"), 0);
	//	m_picture1.SetBitmap(bitmap_ng);
	//	bool bresult = WriteResultMES(LotSN, "FAIL", "HDMI VGA test:NG", 1);
		m_strRXData += m_strRXData + _T("\r\n") + _T(" 右板通道测试NG\r\n");
	}

	if (L_HDMIVGA_TEST)
	{
	//	if (voltage_adc_l&&voltage_audio_l)
		if(bVoltageTest_l)
		{
			//	ShowMessage1(GREEN, _T("PASS"), 0);

			bool bresult = WriteResultMES(LotSN2, "PASS", "PASS", 2);
			if (bresult)
			{
				//	m_picture2.SetBitmap(bitmap_pass);
				ShowResult1(GREEN, _T("PASS"), 0);
				m_strRXData2 += m_strRXData2 + _T("\r\n")  + _T(" 左板测试PASS，上传MES成功\r\n");
			}
			else
			{
				//	m_picture2.SetBitmap(bitmap_ng);
				ShowResult1(RED, _T("NG"), 0);
				m_strRXData2 += m_strRXData2 + _T("\r\n") + _T(" 左板测试PASS，上传MES失败！\r\n");
			}
		}
		else
		{
			//	m_picture2.SetBitmap(bitmap_ng);
			ShowResult1(RED, _T("NG"), 0);
		//	bool bresult = WriteResultMES(LotSN2, "FAIL", "Voltage test:NG", 2);
			m_strRXData2 += m_strRXData2 + _T("\r\n")  + _T(" 左板电压测试NG\r\n");
		}
	}
	else
	{
	//	m_picture2.SetBitmap(bitmap_ng);
		ShowResult1(RED, _T("NG"), 0);
	//	bool bresult = WriteResultMES(LotSN2, "FAIL", "HDMI VGA test:NG", 2);
		m_strRXData2 += m_strRXData2 +  _T("\r\n") + _T(" 左板通道测试NG\r\n");
	}
	UpdateData(false);
}
*/
void CCOMMDlg::OnTimer(UINT nIDEvent) 
{

	CString time;	
	CString Curtime;
	CTime tm;
	//刷新单机测试时间
	switch(nIDEvent)
	{
#ifdef USBSCAN
	case TIMER_GET_DATA: 
		{
			//if(boolCheckRev)
		if (1)
		{

			ScanData();
			ScanData1();
		}
			else
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE,_T(""));
		}

		break;
#endif
	case 1:
		TotalTime++;
		time.Format("%d 秒", TotalTime);
		SetDlgItemText(IDC_STATIC_time, time);
		if (TotalTime>deley)
		{
			OnStopTimer();
			StopSend();
			StopSend2();
	//		TestResult();
		}
		break;
	case 2:
		tm=CTime::GetCurrentTime();
		Curtime =tm.Format("现在时间 %Y年%m月%d日 %X ");
		SetDlgItemText(IDC_STATIC_SYSTEM_TIME,Curtime);
		break;
	case TIMER_READ_ADAPTER:		//add by hjy
		IsRightFirstConnect = CheckMonitorAdapter();
		break;
	case TIMER_READ_ADAPTER1:
		if (boolIsSingleBurn)
		{
			if(CheckMonitorAdapterSingle())
				KillTimer(TIMER_READ_ADAPTER1);
		}
		break;
	default :
		break;
	}
	CDialog::OnTimer(nIDEvent);
}

//DEL CString CCOMMDlg::GetSendData()
//DEL {
//DEL }

//提取待发送数据，调用SendData发送
void CCOMMDlg::AutoSend()
{
	if(m_bRcvSucc)  //下位机返回成功
	{
	}
}

void CCOMMDlg::OnBtnOpenfile() 
{
	// TODO: Add your control notification handler code here
	//LPCSTR	lpszPath = "c:\\comdata";
	//SetCurrentDirectory( lpszPath );
	static char BASED_CODE szFilter[] = "文本文件(*.txt)|*.txt|所有文件(*.*)|*.*||";

	CFileDialog FileDlg( TRUE,  NULL,  NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		 szFilter );
	//FileDlg.m_ofn.lpstrInitialDir = lpszPath ;

	if( FileDlg.DoModal() ==IDOK )
	{
		OnBtnClear();
		CString strFileName = FileDlg.GetFileName( );
		//CString strFileExt = FileDlg.GetFileExt( );
		CString lpstrName =  FileDlg.GetPathName( );
		//MessageBox(lpstrName);
		SetDlgItemText(IDC_STATIC_FILE,lpstrName);
		ReadFile1(lpstrName);

		::WritePrivateProfileString("COMM","filePath",lpstrName,m_strConfigFile);
//////////////////
	/*	CString sBoardNum = FetchData('<','>'); 
		if (sBoardNum != "")
		{
			sBoardNum = sBoardNum.Mid(1,sBoardNum.GetLength()-2);
			m_sCurrData = GetBoardData(sBoardNum);
		} */
	}  
}

//从文件中读取总数据
BOOL CCOMMDlg::ReadFile1(CString sFileName)
{
	CFile myFile;
	CFileException fileException;
    BYTE *szInBuff;
	int  nStart,nEnd, nComment, nRN, startNum, endNum; 
	CString strFileDate, strEndData1, strEndData2,strBoardNum;
	

	if ( !myFile.Open( sFileName,  CFile::modeReadWrite , &fileException ))
	{
		MessageBox("文件打开失败！");
		return false;
	}
	//myFile.Write( szBuffer, sizeof( szBuffer ) ); 
	myFile.Seek( 0, CFile::begin );
    int nLen = myFile.GetLength();
    szInBuff = new BYTE[nLen];

	myFile.Read(szInBuff, nLen); 
	  
	m_sendData = (const char*)szInBuff;	
    delete []szInBuff;
	//m_sendData.SetAt(n,'\0');
	//m_strRXData = m_s endData;  //显示到信息框
	//UpdateData(false);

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
	m_nBoardCount = atoi(strBoardCount); 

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
	
	m_sendData = m_sendData.Mid(nStart); //从‘(’开始,到')'结束
	m_strRXData = m_sendData;
	//ly_add 存取最后一串数据 //2016.10.21 del
	/*startNum = m_sendData.Find("+"); 
	if(startNum != -1)
	{
		strEndData1 = m_sendData.Mid(startNum+1,nLen);
		startNum = strEndData1.Find(")"); 
		if((startNum != -1))
		{
			if("01" == strEndData1.Mid(8,2))
				m_strEndData1 = strEndData1.Mid(0,startNum);
			else if("02" == strEndData1.Mid(8,2))
				m_strEndData2 = strEndData1.Mid(0,startNum);
		}
		endNum = strEndData1.Find("+"); 
		if(endNum != -1)
		{
			strEndData2 = strEndData1.Mid(endNum+1,(int)strlen(strEndData1));
			endNum = strEndData2.Find(")"); 
			if(endNum != -1)
			{
				if("01" == strEndData2.Mid(8,2))
					m_strEndData1 = strEndData2.Mid(0,endNum);
				else if("02" == strEndData2.Mid(8,2))
					m_strEndData2 = strEndData2.Mid(0,endNum);
			}
		}
	}*/
	//ly_add 存取最后一串数据
	UpdateData(false);
	myFile.Close(); 
	return true;
}


void CCOMMDlg::SendBoard(CString content)
{

	if(m_checkBoard1.GetCheck() == 0 && m_checkBoard2.GetCheck() ==0)
	{
		MessageBox("未选测待测板,请选测!!");
		boardfailed = true;
		if(boardfailed && boardfailed2)
		{
			EndTest();  //正常结束
		}
		
		return;
	}
	CString strBoardNum;
	int nLeft, nRight;
	char cLastDate; //板的最后一条数据

	m_bRcvSucc = false;
	
	if( m_sendData != "" )
    {
		nLeft = m_sendData.Find('(', m_nStart);  
		nRight = m_sendData.Find(')', nLeft);
		if(content == "")
			if(nLeft == -1 || nRight == -1 )				//所有数据发送完
			{	
				if(m_bDebug)
				{
					m_nStart = 0;
					return;
				}
				else
				{
					boardfailed = true;
					if(boardfailed && boardfailed2)
					{
						//EndTest();  //正常结束//屏蔽：确认烧录有结果才抬起气缸
					}
					return;
				}
			}
		cLastDate = m_sendData.GetAt(nLeft+1);
		if (cLastDate == '+')   //是否有板最后一条数据标志
		{
			nLeft++;
			m_bLastDate = TRUE;
		}
		m_strSend = m_sendData.Mid(nLeft+1, nRight-nLeft-1);

    }

	if(m_bDebug)
	{
		if(content != "")
			m_strSend  = content;
	}

	if (m_strSend.IsEmpty())
	{
		MessageBox("无效数据！");
		//OnButtonSend();ly_update_用于解除阻塞界面
		return;
	}
	//取出测试id
	CString strtestID;
	CByteArray temid ;
	strtestID = m_strSend.Mid(4,2);//第三个字节
	String2Hex(strtestID,temid);//ly_将字符串变为二进制值存入temid数组中
	testId = temid[0];

	if((testId == 0x4B) ||(testId == 0x59) ||
		(testId == 0x56) ||(testId == 0x57) ||
		(testId == 0x4e) ||(testId == 0x4f) ||
		(testId == 0x52) ||(testId == 0x53) ||
		(testId == 0x5A) ||(testId == 0x5B) ||(testId == 0x5C))
	{
		m_currentport1 = idmapbuf.findName(testId);
	}
	else if(testId == 0x01)
	{
		m_currentport1 = " ";
	}

	strBoardNum = m_strSend.Mid(8,2);  //第五个字节为板号
//	strBoardNum = m_strSend.Mid(4,2);  //第3个字节为板号
	m_nStart = nRight + 1; 

	m_nBoardNum = atoi(strBoardNum);
	//arrBoard[m_nBoardNum-1] = true; 
	Sleep(10);
	if(strtestID == "ab" || strtestID == "AB")
	{
		SendData(m_strSend);
	}
	else if(m_checkBoard1.GetCheck() && strBoardNum == "01")//send board 1 only
	{
		SendData(m_strSend);
	}
	else
	{
	/*	if (m_bDebug)  //调试 
		{
			return;//不发送自动发送下一条
		}else
		*/	
		if( m_sendData != "" )
		{
			SendBoard();//skip to next order,do not send current order(it's not checked)
			return;
		}
	}
	CByteArray temid1 ;
	strtestID = m_strSend.Mid(10,2);//第三个字节
	String2Hex(strtestID,temid1);
    testId1 = temid1[0];
	if(testId1 == 0x62)//add by cy
	{
		ShowInfo("等待按键继续");
		ShowInfo("等待按键继续", m_nBoardNum);
		testId1 = 0;
	}
}

void CCOMMDlg::SendBoard2(CString content)
{

	if(m_checkBoard1.GetCheck() == 0 && m_checkBoard2.GetCheck() ==0)
	{
		MessageBox("未选测待测板,请选测!!");
		boardfailed2 = true;
		if(boardfailed && boardfailed2)
		{
			EndTest();  //正常结束
		}
		return;
	}
	CString strBoardNum;
	int nLeft, nRight;
	char cLastDate; //板的最后一条数据

	m_bRcvSucc = false;
	
	if( m_sendData2 != "" )
    {
		nLeft = m_sendData2.Find('(', m_nStart2);  
		nRight = m_sendData2.Find(')', nLeft);
		if(content == "")
			if(nLeft == -1 || nRight == -1 )				//所有数据发送完
			{	
				if(m_bDebug)
				{
					m_nStart2 = 0;
					return;
				}
				else
				{
					boardfailed2 = true;
					if(boardfailed && boardfailed2)
					{
						//EndTest();  //正常结束//屏蔽：确认烧录有结果才抬起气缸
					}
					return;
				}
			}
		cLastDate = m_sendData2.GetAt(nLeft+1);
		if (cLastDate == '+')   //是否有板最后一条数据标志
		{
			nLeft++;
			m_bLastDate2 = TRUE;
		}
		m_strSend2 = m_sendData2.Mid(nLeft+1, nRight-nLeft-1);

    }
	if(m_bDebug)
	{
		if(content != "")
			m_strSend2  = content;
	}

	if (m_strSend2.IsEmpty())
	{
		MessageBox("无效数据！");
		//OnButtonSend();ly_update_用于解除阻塞界面
		return;
	}
	//取出测试id
	CString strtestID;
	CByteArray temid ;
	strtestID = m_strSend2.Mid(4,2);//第三个字节
	String2Hex(strtestID,temid);
	testId2 = temid[0];

	if((testId2 == 0x4B) ||(testId2 == 0x59) ||
		(testId2 == 0x56) ||(testId2 == 0x57) ||
		(testId2 == 0x4e) ||(testId2 == 0x4f) ||
		(testId2 == 0x52) ||(testId2 == 0x53) ||
		(testId2 == 0x5A) ||(testId2 == 0x5B) ||(testId2 == 0x5C))
	{
		m_currentport2 = idmapbuf.findName(testId2);
	}	
	else if(testId2 == 0x01)
	{
		m_currentport2 = " ";
	}

	strBoardNum = m_strSend2.Mid(8,2);  //第五个字节为板号
//	strBoardNum = m_strSend.Mid(4,2);  //第3个字节为板号
	m_nStart2 = nRight + 1; 

	m_nBoardNum2 = atoi(strBoardNum);
	//arrBoard[m_nBoardNum-1] = true; 

	Sleep(10);

	if(m_checkBoard2.GetCheck() && strBoardNum == "02")//send board 1 only
	{
		SendData2(m_strSend2);
	}
	else
	{
	/*	if (m_bDebug)  //调试 
		{
			return;//不发送自动发送下一条
		}else
		*/
		
		if( m_sendData2 != "" )
		{
			SendBoard2();//skip to next order,do not send current order(it's not checked)
			return;
		}

		
	}
	CByteArray temid1 ;
	strtestID = m_strSend2.Mid(10,2);//第三个字节
	String2Hex(strtestID,temid1);
    testId1 = temid1[0];
	if(testId1 == 0x62)//add by cy
	{
		ShowInfo("等待按键继续");
		ShowInfo("等待按键继续", m_nBoardNum2);
		testId1 = 0;
	}
}

//取得指定标识间的数据
CString CCOMMDlg::FetchData(char cStartMark, char cEndMark)
{
	CString sRet = "";

	int nLeft = m_sendData.Find(cStartMark);
	int nRight = m_sendData.Find(cEndMark);
	if (nLeft == -1 || nRight == -1)  //数据中没有此标识的数据
		return sRet;
	
    sRet = m_sendData.Mid(nLeft+1, nRight - nLeft - 1);
	return sRet;
}

void CCOMMDlg::OnBtnModify() 
{
	// TODO: Add your control notification handler code here
	EnableEdit(true);
	GetDlgItem(IDC_BTN_APPLY)->EnableWindow(true);
	GetDlgItem(IDC_EDT_LAXIAN)->EnableWindow(true);
	GetDlgItem(IDC_EDT_CESHIGONG)->EnableWindow(true); 
    GetDlgItem(IDC_EDIT_JNUMBER)->EnableWindow(true);
	GetDlgItem(IDC_EDIT_SN_LENGTH)->EnableWindow(true);
	GetDlgItem(IDC_EDT_ZUJIAN)->EnableWindow(true);
	GetDlgItem(IDC_EDT_GONGDAN)->EnableWindow(true);
	GetDlgItem(IDC_BUTTON_CONFIRM)->EnableWindow(true);	
	//GetDlgItem(IDC_BTN_APPLY2)->EnableWindow(true);
}

void CCOMMDlg::OnBtnApply() 
{
	// TODO: Add your control notification handler code here
		UpdateData();
		if ((m_laxian != "") && (m_ceshigong != "") && (m_strUser != "") && (m_strSNDataLength != "") && (m_zujian != "") && (m_gongdan != "") && (m_strDeley != ""))
		{
			GetDlgItem(IDC_EDT_LAXIAN)->EnableWindow(false);
			GetDlgItem(IDC_EDT_CESHIGONG)->EnableWindow(false);
			GetDlgItem(IDC_EDIT_JNUMBER)->EnableWindow(false);
			GetDlgItem(IDC_EDIT_SN_LENGTH)->EnableWindow(false);
			GetDlgItem(IDC_EDT_ZUJIAN)->EnableWindow(false);
			GetDlgItem(IDC_EDT_GONGDAN)->EnableWindow(false);
			GetDlgItem(IDC_BTN_APPLY)->EnableWindow(false);
			m_bSet = true;
			//WriteDB("0");
			WriteConfig();
			DisableButton(true);
			CString strSnLength;
			GetDlgItemText(IDC_EDIT_SN_LENGTH, strSnLength);//获取流水号长度
			if (strSnLength != "")
			{
				intSnLength = _ttoi(strSnLength);
				m_Comm3.SetRThreshold(intSnLength);//参数1表示每当串口接收缓冲区中有多于或等于1个字符时将引发一个接收数据的OnComm事件
				m_Comm4.SetRThreshold(intSnLength);//参数1表示每当串口接收缓冲区中有多于或等于1个字符时将引发一个接收数据的OnComm事件
			}
			else
			{
				MessageBox("未设置总数据长度,请填写对应的总数据长度!");
			}
			deley = _tstoi(LPCTSTR(m_strDeley));
		}
		else
		{
			if (m_strDeley = "")
			{
				MessageBox("请填写抬板时间！");
			}
			m_bSet = false;
			MessageBox("参数设置不完整，将不能进行测试！");
			DisableButton(false);
		}
		//if(m_gongdan.GetLength() != 12)
		//{
		//	m_bSet = false;
		//	MessageBox("工单号必须是12位");
		//	return ;
		//}
		//create database tables;
#if SKIP_VISTE_DATABASE
		createTable(m_gongdan);
		ReadVoltageSetting(m_gongdan);
#endif
		EnableEdit(false);
		GetDlgItem(IDC_BTN_APPLY)->EnableWindow(false);
		m_bSet = true;
		//WriteDB("0");
//		WriteConfig();
		DisableButton(true);
}


bool CCOMMDlg::WriteToDB(CString tableName,int boardNum)
{
	CTime tm;
	tm=CTime::GetCurrentTime();
	CString Curtime =tm.Format("%Y/%m/%d/%X");
		
	boardItem1.AddItem("datetime",Curtime);
	boardItem2.AddItem("datetime",Curtime);	

	//Item item = boardItem1.findItem("power_5v");
	BasicItemInfor();

	if (m_bRepair) //如果是维修板测试，不写入数据库
	{
		m_7490Adc = "";
		m_7490Adc2 = "";
		m_audio = "";
		return TRUE;
	}
	CString sql;
	if(boardNum ==1)
		sql = boardItem1.insertString(tableName);
	else if(boardNum == 2)
		sql = boardItem2.insertString(tableName);
#if SKIP_VISTE_DATABASE
	if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
	{ 
	  return false;
	}
#endif

	//clear 
	m_7490Adc = "";
	m_7490Adc2 = "";
	m_audio = "";
	return true;
}

void CCOMMDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
//	CloseDataBase();
#if SKIP_VISTE_DATABASE
    mysql_close(&mysql);
#endif
	//m_config.Close();  //关闭配置文件
   KillTimer(m_CurTimer);
}

//DEL void CCOMMDlg::OnCancelMode() 
//DEL {
//DEL 	CDialog::OnCancelMode();
//DEL 	
//DEL 	// TODO: Add your message handler code here
//DEL 	
//DEL }

void CCOMMDlg::CloseDataBase()
{
}

void CCOMMDlg::EnableEdit(BOOL bFlag)
{
	GetDlgItem(IDC_EDT_ZUJIAN)->EnableWindow(bFlag);
	GetDlgItem(IDC_EDT_GONGDAN)->EnableWindow(bFlag);
	//GetDlgItem(IDC_EDT_LAXIAN)->EnableWindow(bFlag);
	//GetDlgItem(IDC_EDT_CESHIGONG)->EnableWindow(bFlag);
}

void CCOMMDlg::ScrollEditText(int nID)
{
	int nLine = ((CEdit*)GetDlgItem(nID))->GetLineCount();
	((CEdit*)GetDlgItem(nID))->LineScroll(nLine);
}

//nNum:板号
void CCOMMDlg::ShowInfo(CString strInfo, int nNum)
{
//m_strRXData = m_strRXData + strInfo +  "\r\n"; //显示到信息框
//	CString Cstestid;
//	Cstestid.Format("%x",testId);
//	strInfo = "testId:" + Cstestid + "  " + strInfo; 
	switch (nNum)
	{
	case 1:
		//m_ban1 = m_ban1 + strInfo + "\r\n";
		if(testId1 != 0x62)
		{
			if((testId == 0x78)||(testId == 0x19)||(testId == 0x20) ||(testId == 0x21)||(testId == 0x22))
			{
				m_ban1 ="ERROR:\r\n" + m_currentport1 + "\r\n" +strInfo + "\r\n";
			}
			else
			{
				m_ban1 = "\r\nERROR:\r\n" + strInfo + "\r\n";
			}
			strInfo = "板1测试出错，错误项:" +strInfo; 
		}
		else
		{	
			m_ban1 =strInfo + "\r\n";
		}
		PrintLog("m_ban1:" + m_ban1, FALSE);
		//UpdateData(FALSE); 
		//ScrollEditText(IDC_EDT_BAN1);
		GetDlgItem(IDC_STATIC_1)->ShowWindow(SW_HIDE);
		break;
	case 2:
		if(testId1 != 0x62)
		{
			if((testId == 0x78)||(testId2 == 0x21)||(testId2 == 0x22)||(testId2 == 0x19)||(testId2 == 0x20))
			{
				m_ban2 ="ERROR:\r\n"  + m_currentport2 + "\r\n" + strInfo + "\r\n";
			}
			else
			{
				m_ban2 ="\r\nERROR:\r\n" + strInfo + "\r\n";
			}
			strInfo =  "板2测试出错，错误项:" +strInfo;
		}
		else
		{	
			m_ban2 =strInfo + "\r\n";
		}
		//UpdateData(FALSE); 
		//ScrollEditText(IDC_EDT_BAN2);
		PrintLog("m_ban2:" + m_ban2, true);
		GetDlgItem(IDC_STATIC_2)->ShowWindow(SW_HIDE);
		break;
	//default:
		//m_strRXData = m_strRXData + '(' + strInfo + ')' + "\r\n"; //显示到信息框	
	}
	if(nNum == 3)
		m_strRXData = m_strRXData + '(' + strInfo + ')' + "\r\n"; //显示到信息框
	else if(nNum == 4)
		m_strRXData2 = m_strRXData2 + '(' + strInfo + ')' + "\r\n";
	else
		m_strRXData = m_strRXData + '(' + strInfo + ')' + "\r\n"; 
	UpdateData(false); 
	ScrollEditText(IDC_EDIT_RECEIVE);
	ScrollEditText(IDC_EDIT_RECEIVE2);

	if (nNum == 2 || nNum == 4)
		PrintLog(strInfo, TRUE);   // Left.txt
	else
		PrintLog(strInfo, FALSE);  // Right.txt

	////新增日志打印
	//// 获取当前系统时间（本地时间）
	//CTime now = CTime::GetCurrentTime();
	//CString strTimestamp = now.Format("%H:%M:%S");
	//// 构造文件名：年月日 + Left/Right.txt
	//CString strDate = now.Format("%Y%m%d");   // 例如 20260428
	//CString strFileNameLeft, strFileNameRight;
	//strFileNameLeft.Format(_T("%sLeft.txt"), strDate);
	//strFileNameRight.Format(_T("%sRight.txt"), strDate);
	//// 根据 nNum 决定写入哪个文件
	//CString strTargetFile;
	//if (nNum == 2 || nNum == 4)
	//	strTargetFile = strFileNameLeft;   // Left.txt
	//else
	//	strTargetFile = strFileNameRight;  // Right.txt
	//// 以追加模式打开文件（不存在则创建）
	//CStdioFile file;
	//if (file.Open(strTargetFile, CFile::modeCreate | CFile::modeNoTruncate | CFile::modeWrite))
	//{
	//	file.SeekToEnd();  // 移到文件末尾
	//	// 写入格式：[时间戳:strInfo]
	//	CString strLine;
	//	strLine.Format(_T("[%s:%s]\n"), strTimestamp, strInfo);
	//	file.WriteString(strLine);
	//	file.Close();
	//}
}

void CCOMMDlg::EndTest()
{	
	m_nErrPoint = 0;
	m_nErrPoint2 = 0;
	m_nErrBoardNum = 0;
	ShowInfo("测试完成！");	
	//StopSend();
}


HBRUSH CCOMMDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	
	// TODO: Return a different brush if the default is not desired
	//int CtrlID = pWnd->GetDlgCtrlID();

	
	int CtrlID = pWnd->GetDlgCtrlID();
	if(CtrlID == IDC_STATIC_1 || CtrlID == IDC_STATIC_2
		|| CtrlID == IDC_STATIC_3 || CtrlID == IDC_STATIC_4)
	{
		pDC->SetTextColor(RGB(0,255,0));
		pDC->SetBkMode(TRANSPARENT);
		pDC->SelectObject(&m_SuccFont);
		return m_brush;
	}

	if(CtrlID == IDC_STATIC_FAILD2 || CtrlID == IDC_STATIC_FAILD1)
	{
		pDC->SetTextColor(RGB(255,0,0));
		pDC->SetBkMode(TRANSPARENT);
		pDC->SelectObject(&m_font);
		return m_brush;
	}
	if(CtrlID == IDC_STATIC_time )
	{
		pDC->SetTextColor(RGB(0,255,0));
		pDC->SetBkMode(TRANSPARENT);
	//	pDC->SetBkColor(RGB(255,255,0));
		pDC->SelectObject(&m_fontTime);
		return m_brush;
	}
     if(CtrlID == IDC_BTN_MANUAL )
	{
		pDC->SetTextColor(RGB(255,255,255));
		pDC->SetBkMode(TRANSPARENT);
		pDC->SelectObject(&m_font);
		return m_brush;
	}
	 //dy_add
	 if (pWnd->GetDlgCtrlID() == IDC_STATIC_SHOW_MESSAGE|| pWnd->GetDlgCtrlID() == IDC_STATIC_SHOW_MESSAGE_R)
	 {
		 if (BLACK == ControlID_Flag)
			 pDC->SetTextColor(RGB(0, 0, 0));
		 else if (RED == ControlID_Flag)
			 pDC->SetTextColor(RGB(255, 0, 0));
		 else if (BLUE == ControlID_Flag)
			 pDC->SetTextColor(RGB(0, 0, 255));
		 else if (GREEN == ControlID_Flag)
			 pDC->SetTextColor(RGB(0, 255, 0));
	 }
	 if (pWnd->GetDlgCtrlID() == IDC_EDT_BAN2 || pWnd->GetDlgCtrlID() == IDC_EDT_BAN1)
	 {
		 // add by hjy(change)
		 if (BLACK == ControlID_Flag)
			 pDC->SetTextColor(RGB(0, 0, 0));
		 else if (RED == ControlID_Flag)
			 pDC->SetTextColor(RGB(255, 0, 0));
		 else if (BLUE == ControlID_Flag)
			 pDC->SetTextColor(RGB(0, 0, 255));
		 else if (GREEN == ControlID_Flag)
			 pDC->SetTextColor(RGB(0, 255, 0));
	 }
	//ly_update
	 /*if(CtrlID == IDC_EDIT_RECEIVE)//将串口信息显示框1设置固定颜色为透明
	{
		pDC->SetTextColor(RGB(0,0,0));
		pDC->SetBkColor(RGB(255,255,255));//设置文本的背景颜色
		return m_brush;
	}
	 if(CtrlID == IDC_EDIT_RECEIVE2)//将串口信息显示框2设置固定颜色为透明
	{
		pDC->SetTextColor(RGB(0,0,0));
		pDC->SetBkColor(RGB(255,255,255));//设置文本的背景颜色
		return m_brush;
	}*/
	 //ly_update
	return hbr;
}

void CCOMMDlg::InitData()
{

//	m_bSend = FALSE;  //不发送状态
	m_bRcvSucc = FALSE;  //初始化标志为失败
	m_nStart = 0;
	m_nStart2 = 0;
	boardfailed = false;
	boardfailed2 = false;
	m_bLastDate = FALSE;
	m_bLastDate2 = FALSE;
	SnReadOkFlag = false;
	SnReadOkFlag2 = false;
	boardItem1.clearData();
	boardItem2.clearData();
	boardItem1.AddItem("zhubanhao",m_zhubanhao1);
	boardItem1.AddItem("zujianhao",m_zujian);
	boardItem1.AddItem("xianbie",m_laxian);
	boardItem1.AddItem("ceshiwei",m_ceshigong);
	boardItem1.AddItem("gongdanhao",m_gongdan);

	boardItem2.AddItem("zhubanhao",m_zhubanhao2);
	boardItem2.AddItem("zujianhao",m_zujian);
	boardItem2.AddItem("xianbie",m_laxian);
	boardItem2.AddItem("ceshiwei",m_ceshigong);
	boardItem2.AddItem("gongdanhao",m_gongdan);

	strSubResult = "";
	strSubResult1 = "";

}

void CCOMMDlg::ReadConfig1()
{
 	char szFileName[100];
 	CString strData;
 	CFileException fileException;
 	BYTE szInBuff[2048];
 	int nStart, nEnd; 
	CFile m_config;
 	
 	GetCurrentDirectory(300,szFileName);
 	strcat(szFileName,"\\config.txt");

	if ( !m_config.Open( szFileName, CFile::modeReadWrite, &fileException ))
 	{
 		MessageBox("配置文件打开失败！");
 		return;
 	}
 
 	//m_config.Write( szBuffer, sizeof( szBuffer ) ); 
 	m_config.Seek( 0, CFile::begin );
 	UINT i = m_config.Read(szInBuff, sizeof(szInBuff)); 
 
	if (i != 0)
	{
		strData = (const char*)szInBuff;	
		
		strData = strData.Mid(0,i);
		//csData.Remove(' ');
		//nStart = csData.Find('(');
		//nEnd = csData.ReverseFind(')');
		//csData = csData.Left(nEnd + 1);
		//csData = csData.Mid(nStart); //从‘(’开始

		nStart = 0;
		nEnd = strData.Find(',', nStart);
		m_laxian = strData.Mid(nStart, nEnd-nStart);
		nStart = nEnd + 1;

		nEnd = strData.Find(',', nStart);
		m_ceshigong = strData.Mid(nStart, nEnd-nStart);
		nStart = nEnd + 1;

		nEnd = strData.Find(',', nStart);
		m_zujian = strData.Mid(nStart, nEnd-nStart);
		nStart = nEnd + 1;
		
		m_gongdan = strData.Mid(nStart);
	
		UpdateData(false);
	}

 	
 	//m_strRXData = m_sendData;
 	//UpdateData(false);
 	//myFile.Close();
}

void CCOMMDlg::ReadConfig()
{
/*	CFileFind f;  
	BOOL bFind = f.FindFile(".\\config.txt");
	if (bFind)
	{
		ReadConfig1();
		::WritePrivateProfileString("COMM","labie",m_laxian,m_strConfigFile);
		::WritePrivateProfileString("COMM","gongzhuang",m_ceshigong,m_strConfigFile);
		::WritePrivateProfileString("COMM","zujian",m_zujian,m_strConfigFile);
		::WritePrivateProfileString("COMM","gongdan",m_gongdan,m_strConfigFile);
		
		DeleteFile(".\\config.txt");
	} else */
	{
		::GetPrivateProfileString("COMM", "labie", "", m_laxian.GetBuffer(20), 20, m_strConfigFile);
		::GetPrivateProfileString("COMM", "gongzhuang", "", m_ceshigong.GetBuffer(20), 20, m_strConfigFile);
		::GetPrivateProfileString("COMM", "zujian", "", m_zujian.GetBuffer(20), 20, m_strConfigFile);
		::GetPrivateProfileString("COMM", "gongdan", "", m_gongdan.GetBuffer(20), 20, m_strConfigFile);
		::GetPrivateProfileString("COMM", "port", "", m_port.GetBuffer(20), 20, m_strConfigFile);			//串口号
		::GetPrivateProfileString("COMM", "baudRate", "", m_baud.GetBuffer(20), 20, m_strConfigFile);    //波特率
		::GetPrivateProfileString("COMM", "stopBit", "", m_stopBit.GetBuffer(20), 20, m_strConfigFile);  //停止位

		::GetPrivateProfileString("COMM2", "port", "", m_port2.GetBuffer(20), 20, m_strConfigFile);			//串口号2
		::GetPrivateProfileString("COMM2", "baudRate", "", m_baud2.GetBuffer(20), 20, m_strConfigFile);    //波特率2

		::GetPrivateProfileString("COMM3", "port", "", m_port3.GetBuffer(20), 20, m_strConfigFile);			//串口号3
		::GetPrivateProfileString("COMM3", "baudRate", "", m_baud3.GetBuffer(20), 20, m_strConfigFile);    //波特率4

		::GetPrivateProfileString("COMM5", "port", "", m_port5.GetBuffer(20), 20, m_strConfigFile);			//串口号5
		::GetPrivateProfileString("COMM5", "baudRate", "", m_baud5.GetBuffer(20), 20, m_strConfigFile);    //波特率5

		::GetPrivateProfileString("COMM6", "port", "", m_port6.GetBuffer(20), 20, m_strConfigFile);			//串口号6
		::GetPrivateProfileString("COMM6", "baudRate", "", m_baud6.GetBuffer(20), 20, m_strConfigFile);    //波特率6

		::GetPrivateProfileString("COMM", "snlength", "", m_strSNDataLength.GetBuffer(20), 20, m_strConfigFile);    //SN length
		::GetPrivateProfileString("COMM", "user", "", m_strUser.GetBuffer(20), 20, m_strConfigFile);    //员工号
		::GetPrivateProfileString("COMM4", "port", "", m_port4.GetBuffer(20), 20, m_strConfigFile);			//串口号3
		::GetPrivateProfileString("COMM4", "baudRate", "", m_baud4.GetBuffer(20), 20, m_strConfigFile);    //波特率4 
		::GetPrivateProfileString("COMM", "deley", "", m_strDeley.GetBuffer(20), 20, m_strConfigFile); 

		m_laxian.ReleaseBuffer();
		m_ceshigong.ReleaseBuffer();
		m_zujian.ReleaseBuffer();
		m_port.ReleaseBuffer();
		m_baud.ReleaseBuffer();
		m_stopBit.ReleaseBuffer();
		UpdateData(false);

		//ly_add
		CString str_voltage_top,str_voltage_bottom,str_five_voltage_top,str_five_voltage_bottom;
		::GetPrivateProfileString("COMM", "voltage_top", "", str_voltage_top.GetBuffer(8), 8, m_strConfigFile);
		::GetPrivateProfileString("COMM", "voltage_bottom", "", str_voltage_bottom.GetBuffer(8), 8, m_strConfigFile);
		::GetPrivateProfileString("COMM", "five_voltage_top", "", str_five_voltage_top.GetBuffer(8), 8, m_strConfigFile);
		::GetPrivateProfileString("COMM", "five_voltage_bottom", "", str_five_voltage_bottom.GetBuffer(8), 8, m_strConfigFile);
	
		CString str_leftaudio_voltage_top,str_leftaudio_voltage_bottom,str_rightaudio_voltage_top,str_rightaudio_voltage_bottom;
		::GetPrivateProfileString("COMM", "leftaudio_voltage_top", "", str_leftaudio_voltage_top.GetBuffer(8), 8, m_strConfigFile);
		::GetPrivateProfileString("COMM", "leftaudio_voltage_bottom", "", str_leftaudio_voltage_bottom.GetBuffer(8), 8, m_strConfigFile);
		::GetPrivateProfileString("COMM", "rightaudio_voltage_top", "", str_rightaudio_voltage_top.GetBuffer(8), 8, m_strConfigFile);
		::GetPrivateProfileString("COMM", "rightaudio_voltage_bottom", "", str_rightaudio_voltage_bottom.GetBuffer(8), 8, m_strConfigFile);

		SetDlgItemText(IDC_EDIT_PANEL_TOP,str_voltage_top);
		SetDlgItemText(IDC_EDIT_PANEL_BOTTOM,str_voltage_bottom);
		SetDlgItemText(IDC_EDIT_VOLTAGE_TOP,str_five_voltage_top);
		SetDlgItemText(IDC_EDIT_VOLTAGE_BOTTOM,str_five_voltage_bottom);

		SetDlgItemText(IDC_EDIT_LAUDIO_TOP,str_leftaudio_voltage_top);
		SetDlgItemText(IDC_EDIT_LAUDIO_BOTTOM,str_leftaudio_voltage_bottom);
		SetDlgItemText(IDC_EDIT_RAUDIO_TOP,str_rightaudio_voltage_top);
		SetDlgItemText(IDC_EDIT_RAUDIO_BOTTOM,str_rightaudio_voltage_bottom);

		str_voltage_top.ReleaseBuffer();
		str_voltage_bottom.ReleaseBuffer();
		str_five_voltage_top.ReleaseBuffer();
		str_five_voltage_bottom.ReleaseBuffer();

		str_leftaudio_voltage_top.ReleaseBuffer();
		str_leftaudio_voltage_bottom.ReleaseBuffer();
		str_rightaudio_voltage_top.ReleaseBuffer();
		str_rightaudio_voltage_bottom.ReleaseBuffer();
		//ly
		//add by dy
		CString strPath;  
		::GetPrivateProfileString("COMM", "filePath", "", strPath.GetBuffer(200), 200, m_strConfigFile); //待发送参数文件
		strPath.ReleaseBuffer();
		if (strPath != "")
		{
			ReadFile1(strPath);
			SetDlgItemText(IDC_STATIC_FILE,strPath);
		}
		CString strBurnfilePath;
		::GetPrivateProfileString(CONFIGMEG, _T("BurnMACfilePath"), _T(""), strBurnfilePath.GetBuffer(200), 200, m_strConfigFile);
		ReadFileData(strBurnfilePath);//读取脚步文件数据
		
		CString strOpenBtn;
		::GetPrivateProfileString("COMM", "openBtn", "0", strOpenBtn.GetBuffer(2), 2, m_strConfigFile);	//串口打开按钮状态，1开，0 关
		if (strOpenBtn == "1")
		{
			OnBtnOpen();
			OnButtonOpen2();
			OnButtonOpen3();
			OnButtonOpen4();
			OnBnClickedButtonOpen5();
			OnBnClickedButtonOpen6();
		}
		//hjy add
		::GetPrivateProfileString(CONFIGMEG, "KeyType", _T(""), KEYOrder.GetBuffer(20), 20, m_strConfigFile);
		KEYOrder.ReleaseBuffer();
	}
}

void CCOMMDlg::WriteConfig()
{
	CString strConfigData("");
	::WritePrivateProfileString("COMM","labie",m_laxian,m_strConfigFile);
	::WritePrivateProfileString("COMM","gongzhuang",m_ceshigong,m_strConfigFile);
	::WritePrivateProfileString("COMM","zujian",m_zujian,m_strConfigFile);
	::WritePrivateProfileString("COMM","gongdan",m_gongdan,m_strConfigFile);
	::WritePrivateProfileString("COMM","user",strConfigData,m_strConfigFile);	
	::WritePrivateProfileString("COMM","snlength", m_strSNDataLength, m_strConfigFile); 
	::WritePrivateProfileString("COMM", "deley", m_strDeley, m_strConfigFile);
	::WritePrivateProfileString("COMM", "user", m_strUser, m_strConfigFile);
//	m_config.Close();
}

void CCOMMDlg::InitEditFont()
{		
	COLORREF clrText = RGB(255,0,0);
	m_edtBan1.SetTextColor(clrText);
	m_edtBan2.SetTextColor(clrText);

	m_edtBan1.SetFont(&m_font);
	m_edtBan2.SetFont(&m_font);

}

void CCOMMDlg::OnBtnManual() 
{
	// TODO: Add your control notification handler code here
	char str[25];
	double audio_v;
	audio_v = (double)186*5/256;
	gcvt(audio_v,5,str);
	m_strRXData2 += "\r\n";
	m_strRXData2 += "right_v_2 = ";
	m_strRXData2 += str;
	m_strRXData2 += "\r\n";
	UpdateData(FALSE);
}

void CCOMMDlg::StopSend()
{
	SendStopData(CMD_END_HEAD);
	//SendData2(CMD_END_HEAD);
	
	//m_strSend2 = "";
//	m_checkBoard1.EnableWindow(TRUE);
	m_checkBoard2.EnableWindow(TRUE);
	SetDlgItemText(IDC_BTN_MANUAL,"启动");
	OnStopTimer();
//	InitData();
	m_bSend = false;
}

void CCOMMDlg::StopSend2()
{
	SendStopData2(CMD_END_HEAD);
	//SendData(CMD_END_HEAD);
//	m_checkBoard1.EnableWindow(TRUE);
	m_checkBoard2.EnableWindow(TRUE);
	//SetDlgItemText(IDC_BTN_MANUAL,"停止");
	OnStopTimer();
//	InitData();
	m_bSend = false;
}

void CCOMMDlg::ClearEdit()
{
	m_strRXData = "";
	m_strRXData2 = "";
	m_ban1 = "";
	m_ban2 = "";
	m_strSNData = "";
	m_strSNData2 = "";
	mstr_showmsg = "";
	mstr_showmsg1 = "";
	m_strCom5Data = "";
	m_strCom6Data = "";
	strSubResult = "";
	strSubResult1 = "";

	SetDlgItemText(IDC_STATIC_SHOW_MESSAGE, "");
	SetDlgItemText(IDC_STATIC_SHOW_MESSAGE_R,"");
	GetDlgItem(IDC_STATIC_1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_FAILD2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_FAILD1)->ShowWindow(SW_HIDE);
	
//	GetDlgItem(IDC_STATIC_4)->ShowWindow(SW_HIDE);
	UpdateData(FALSE);
}

void CCOMMDlg::ShowPass(int nNum)
{
	switch (nNum)
	{
	case 1:
		GetDlgItem(IDC_STATIC_1)->ShowWindow(SW_SHOW);
		//GetDlgItem(IDC_EDT_BAN1)->ShowWindow(SW_HIDE);
		break;
	case 2:
		GetDlgItem(IDC_STATIC_2)->ShowWindow(SW_SHOW);
		//GetDlgItem(IDC_EDT_BAN2)->ShowWindow(SW_HIDE);
		break;
	case 3:
		GetDlgItem(IDC_STATIC_3)->ShowWindow(SW_SHOW);
		//GetDlgItem(IDC_EDT_BAN3)->ShowWindow(SW_HIDE);
		break;
	case 4:
		GetDlgItem(IDC_STATIC_4)->ShowWindow(SW_SHOW);
		//GetDlgItem(IDC_EDT_BAN4)->ShowWindow(SW_HIDE);
		break;	
	}	
}

void CCOMMDlg::OnChkRepair() 
{
	// TODO: Add your control notification handler code here
	UpdateData();
}

void CCOMMDlg::OnComm2() 
{
	// TODO: Add your control notification handler code here
	VARIANT variant_inp;
	COleSafeArray safearray_inp;
	LONG len,k;
	BYTE rxdata[1024]; //设置BYTE数组 An 8-bit integerthat is not signed.
	//const char b[6] = {0x04,0x11,0xA1,0x23,0x45,'\0'};
	CString strtemp, strHex;
	CString strErrCode;
	CString strErr;
	CString strShowMessage("");
	CString strRev("");
	int intRev = 0;
	BOOL Rev;
	//static int erroCount = 2;   //容错次数
	//static int erroFlag = 2;	//出错处理标志，2：首次发现错误，1：出错后已经发送提起命令，0：已经收到AA指令并发送了测试数据

	//lcx text
	char adc;
	CString stradc, strFlag;
	static int adc_flag = 0;
	//end;
	if(m_Comm2.GetCommEvent()==2) //事件值为2表示接收缓冲区内有字符
	{              
		variant_inp=m_Comm2.GetInput(); //读缓冲区
		safearray_inp=variant_inp; //VARIANT型变量转换为ColeSafeArray型变量
		len=safearray_inp.GetOneDimSize(); //得到有效数据长度
		for(k=0;k<len;k++)
		{
			safearray_inp.GetElement(&k,rxdata+k);//转换为BYTE型数组
			
			BYTE bt=*(char*)(rxdata+k); //字符型
			strtemp += ConvertStr(bt);
			strHex.Format("%02X ",bt); //将字符送入临时变量strtemp存放
			//lcx text
			adc = bt;
			if(adc=='#' || adc =='@')
				adc_flag = 1;
			if(adc_flag ==1)
			{	
				stradc += adc;
			//	m_strRXData2 += adc;   //no display 
			}
			else
			//end
			if(bt == 0xdd)
				m_strRXData2 +=strtemp;
			else
				m_strRXData2 += strHex; //加入接收编辑框对应字符串
		}

		UpdateData(false);

		ScrollEditText(IDC_EDIT_RECEIVE);
		ScrollEditText(IDC_EDIT_RECEIVE2);
		PrintLog("OnComm2接收到:" + strtemp, true);

		//ly_update_长时间的进行界面显示会不会造成时间执行久了会出现错乱的情况
		if(strtemp.Find("START_READY") !=-1)
		//if(strtemp.Find("START_READY") !=-1 && ConnectSignTwo)
		{
			strtemp += "\r\n 单片机连接成功！\r\n";
			//ShowInfo(strtemp);
			ShowInfo(strtemp,4);
			ConnectSignTwo = false;
		}
		//ly_update
		if(!m_bSend)
		{
			strtemp = "STOP_EXED";
		}

		if (strtemp.Find("STOP_EXED") != -1)
		{
			strtemp += "\r\n 测试停止状态！\r\n";
			//ShowInfo(strtemp);
			ShowInfo(strtemp, 4);
			m_strSend2 = "";
			InitData();
			m_strSNData2 = "";
			UpdateData(false);
			return;
		}

		//handle burning task  03 08 09 0a
        if(m_strSend2.Find("03ab01") != -1 || m_strSend2.Find("0633ab") != -1 )
		{
			//继续发送
			//SendBoard2();
			return;
		}

		//audio
		if(stradc.Find("@") != -1)
		{
			adc_flag = 0;
			stradc.Replace("@","");
			Audio t= strAudioAdcChangInt(stradc);
			//对音频电压进行计算判断 strAudioAdcChangInt(CString stradc)
			if(caculateAudioADC(t,2))
			{
			//	bVoltageTest_l = TRUE;
			//	voltage_audio_l = TRUE;
				strtemp="TEST_SUCCESSED";
			}
			else
			{
			//	bVoltageTest_l = FALSE;
			//	voltage_audio_l = FALSE;
				strtemp="TEST_FAILED";
				CString str_test;//liuyang_add 2016.10.21
				str_test.Format("\r\nt.freq=%d,vmin=%d,vmax=%d",t.freq,t.min,t.max);
				m_strRXData2 += str_test;
				UpdateData(false); 
				ScrollEditText(IDC_EDIT_RECEIVE2);

			}
		}

		//adc caculate
		if(stradc.Find("#") != -1)
		{
			adc_flag = 0;

			stradc.Replace("#","");
			//对电压进行计算判断
			if(caculateADC2(stradcChangInt(stradc)))//
			{
				//正确 继续测试
			//	bVoltageTest_l = TRUE;
			//	voltage_adc_l = TRUE;
				strtemp="TEST_SUCCESSED\r\n V = "+ m_7490Adc2;
			}
			else
			{
				//bVoltageTest_l = FALSE;
				//发送测试失败命令
			//	voltage_adc_l = FALSE;
				strtemp="TEST_FAILED    V = " + m_7490Adc2;
			}
		}

		if (strtemp.Find("STOP_EXED") != -1)
		{
			//////StopSend2();// 一直发送回造成死循环
			//停止发送
			//	GetDlgItem(IDC_BTN_MANUAL)->EnableWindow();
		//	m_checkBoard1.EnableWindow(TRUE);
			m_checkBoard2.EnableWindow(TRUE);
			OnStopTimer();
			SetDlgItemText(IDC_BTN_MANUAL,"启动");
		}
		
		if (strtemp.Find("START_READY") != -1)
		{
			m_bSend = true;
			if (m_bDebug)  //调试 0
			{
				return;//不发送自动发送下一条
			}else
			{
			//	SendBoard2(); //发送第一条
			}
		}
		
		/*if (boardfailed2)
		{
			return;
		}*/
		
		if (strtemp.Find("TEST_SUCCESSED") != -1)   //收到成功
			{
				CString test_Name,range; 
				test_Name = idmapbuf.findName(testId2);
				//	ShowInfo("", m_nBoardNum);
				range = boardItem1.findVoltageRange(test_Name);
				range += "  Cur:";
				if(m_audio != "")
				   range += m_audio + "\n";
				else if(m_7490Adc != "")
					 range += m_7490Adc + "\n";


				//保存测试结果 保存测试id及对应的结果 testId
				saveResultToBuf(m_nBoardNum2,testId2,true);

				erroCount2 = 5;
				//erroFlag = 2;
				m_bRcvSucc = TRUE;
				if (m_nStart2 >= m_nErrPoint2)
				{
					erroFlag = 2;
				}
			//	CString test_Name; 
				test_Name = idmapbuf.findName(testId2);
				CString boardnum;
				boardnum.Format("%d",m_nBoardNum2);
				if(m_Log.GetCheck() == 1)
					ShowInfo(range,4);
					//ShowInfo(range);
				strtemp += ":["+test_Name+"] ["+boardnum+"]";
				strSubResult1 += test_Name + _T("=OK,");
				ShowInfo(strtemp,4);
				if (m_bLastDate2)//&&(test_Name != ""))  //是最后一条数据
				{
					//write data to database
			/*		if(!WriteToDB(m_gongdan+"board",m_nBoardNum))
					{
						//ShowInfo("写入数据库失败！");
						ShowInfo("没有写入数据库-1");
					}
					else
						ShowInfo("写入数据库成功！");
						*/

					if (IscomTest == "Y")
					{
						boolIsComTest1 = TRUE;
					}
					else
					{
						boolIsComTest1 = FALSE;
					}

					if (IsStopburnkey == "N")
					{
						if (IscomTest == "N")
						{
							m_ban2 = m_ban2 + _T("测试PASS，等待烧录");							
					//		strSubResult1 = _T("TEST=OK,");
						}
						UpdateData(FALSE);
						m_bLastDate2 = FALSE;

						if (boolScanDataOK1)
						{
							if (Getkeyresult)
							{
								boolTestOK1 = TRUE;//获取key完成且板卡功能测试OK
								ShowMessage1(BLUE, _T("开始烧录"), 0);
							}
							else
							{
								boolTestOK1 = FALSE;
							}
						}
						else
						{
							ShowMessage1(RED, _T("SN在MES校验失败，请重新扫码或查询数据库"), 0);
							//StopSend2();
							return;
						}
						//SnReadOkFlag=false;
					}
					else
					{
						if (IscomTest == "N")
						{
							m_ban2 = m_ban2 + _T("测试PASS");
					//		strSubResult1 = _T("TEST=OK,");
						}
						UpdateData(FALSE);
						m_bLastDate2 = FALSE;
						return;
					}

				}
				if (m_bDebug)  //调试
				{
					return;//不发送自动发送下一条，气缸也不抬起。
				}
				else
				{
					SendBoard2();
				}
			}
			
		if ((strtemp.Find("TEST_FAILED") != -1) || (strtemp.Find("UART_ERROR") != -1)) // 收到错误或失败
			{
				CString test_Name,range; 
				test_Name = idmapbuf.findName(testId2);
				//	ShowInfo("", m_nBoardNum);
				range = boardItem1.findVoltageRange(test_Name);
				range += "  Cur:";
				if(m_audio != "")
				   range += m_audio + "\n";
				else if(m_7490Adc != "")
					 range += m_7490Adc + "\n";


				//保存测试结果 
			//	saveResultToBuf(m_nBoardNum2,testId2,false);
				//m_nStart = 0;
				m_bRcvSucc = false;	
			//	strtemp += ":["+test_Name+"] ["+boardnum+"]";
				ShowInfo(strtemp,4);
				//每一项都多测两次
				if(!m_bDebug)//调试不用多测
				{
					if(!ProcessError2()) 
					{
						return;
					}
				}
				else
				{
					return;
				}
				if(m_Log.GetCheck() == 1)
					ShowInfo(range,4);
				//ShowInfo(range);
				strErr.Format("%s", test_Name);				
				ShowInfo(strErr, m_nBoardNum2);
				CString strsub;
				strsub.Format(_T("TEST_%s=NG,"), strErr);
				strSubResult1 += strsub;

				//write to database 
			/*	if(!WriteToDB(m_gongdan+"error",m_nBoardNum))
				{
					//ShowInfo("写入数据库失败！");
					ShowInfo("没有写入数据库-2");
				}
				else
					ShowInfo("写入数据库成功！");
			*/
				if (m_bDebug)  //手动调试模式 
				{
					return;//不发送自动发送下一条，气缸也不抬起。
				}else
				{
					boardfailed2 = true;
					if(boardfailed && boardfailed2)
					{
						SendBoard2(m_strEndData2);//发送一个总装的无效测试码不做判断，只用于切换屏幕显示
						EndTest();  //只要有错误就结束测试
					}				
					return;
				}
			}
	}
}

void CCOMMDlg::OnComm3()
{
	// TODO: Add your control notification handler code here
	VARIANT variant_inp;
	COleSafeArray safearray_inp;
	LONG len = 0, k;  
	int Len;
	BYTE rxdata[1024]; //设置BYTE数组 An 8-bit integerthat is not signed.
					   //const char b[6] = {0x04,0x11,0xA1,0x23,0x45,'\0'};
	CString strtemp, strHex;
	strtemp = "";

	if (m_Comm3.GetCommEvent() == 2) //事件值为2表示接收缓冲区内有字符
	{
		variant_inp = m_Comm3.GetInput(); //读缓冲区
		safearray_inp = variant_inp; //VARIANT型变量转换为ColeSafeArray型变量
		len = safearray_inp.GetOneDimSize(); //得到有效数据长度                             //要从二维码中先截取流水号，数据长度改为截取后长度
											 //strtemp.Format("%d",len);
											 //SetDlgItemText(IDC_EDIT_SN1,strtemp);
											 //if(len>7)
											 //strtemp.Format("SN位数:%d--%d",len,intSnLength);
											 //ShowInfo(strtemp);
											 //strtemp="";
		//CString slen;//测试使用
		//slen.Format("%d",len);
		//slen+=_T("扫描总长度");
		//AfxMessageBox(slen);

		if (1)
		{
			for (k = 0; k < len; k++)
			{
				safearray_inp.GetElement(&k, rxdata + k);//转换为BYTE型数组			
				BYTE bt = *(char*)(rxdata + k); //字符型
												//strtemp += ConvertStr(bt);
												//if(k>6) //扫描枪设置成命令触发模式，触发扫描：7e000801000201abcd 回应内容：02000001003331 这里过滤掉7byte回应内容
				{
					strHex.Format("%C", bt); //将字符送入临时变量strtemp存放
					strtemp += strHex; //加入接收编辑框对应字符串
				}
			}
			if (SnReadOkFlag == false)
			{
				if (intSnLength == len)
				{
					CString cutstrtemp;
					cutstrtemp = strtemp.Left(29);               //二维码中截取前29位位流水号
					//Len = cutstrtemp.GetLength();//测试使用
					//CString strlen;
					//strlen.Format("%d",Len);
					//strlen+=_T("截取长度");
					//AfxMessageBox(strlen);
					//AfxMessageBox(cutstrtemp);
					ShowInfo(cutstrtemp,3);
					SetDlgItemText(IDC_EDIT_SN1,cutstrtemp);				
					m_strSNData = cutstrtemp;
					sprintf(LotSN, "%s", cutstrtemp);
					UpdateData(false);
					SnReadOkFlag = true;
					//OnButtonOpen3();
				}
				else
				{
					strtemp = _T("");
					ShowInfo("扫描总位数与设置位数不符!",3);
				}
			}
		}
	}
}

void CCOMMDlg::OnComm4()
{
	// TODO: Add your control notification handler code here
	VARIANT variant_inp;
	COleSafeArray safearray_inp;
	LONG len = 0, k;
	int Len;
	BYTE rxdata[1024]; //设置BYTE数组 An 8-bit integerthat is not signed.
					   //const char b[6] = {0x04,0x11,0xA1,0x23,0x45,'\0'};
	CString strtemp, strHex;
	strtemp = "";

	if (m_Comm4.GetCommEvent() == 2) //事件值为2表示接收缓冲区内有字符
	{
		variant_inp = m_Comm4.GetInput(); //读缓冲区
		safearray_inp = variant_inp; //VARIANT型变量转换为ColeSafeArray型变量
		len = safearray_inp.GetOneDimSize(); //得到有效数据长度  //要从二维码中先截取流水号，数据长度改为截取后长度
											 //strtemp.Format("%d",len);
											 //SetDlgItemText(IDC_EDIT_SN1,strtemp);
											 //if(len>7)
											 //strtemp.Format("SN位数:%d--%d",len,intSnLength);
											 //ShowInfo(strtemp);
											 //strtemp="";
		//CString slen;//测试使用
		//slen.Format("%d",len);
		//slen+=_T("扫描总长度");
		//AfxMessageBox(slen);
		if (1)
		{
			for (k = 0; k < len; k++)
			{
				safearray_inp.GetElement(&k, rxdata + k);//转换为BYTE型数组			
				BYTE bt = *(char*)(rxdata + k); //字符型
												//strtemp += ConvertStr(bt);
												//if(k>6) //扫描枪设置成命令触发模式，触发扫描：7e000801000201abcd 回应内容：02000001003331 这里过滤掉7byte回应内容
				{
					strHex.Format("%C", bt); //将字符送入临时变量strtemp存放
					strtemp += strHex; //加入接收编辑框对应字符串
				}
			}
			if (SnReadOkFlag2 == false)
			{
				if (intSnLength == len)
				{
					CString cutstrtemp;
					cutstrtemp = strtemp.Left(29);               //二维码中截取前29位位流水号
					//Len = cutstrtemp.GetLength();//测试使用
					//CString strlen;
					//strlen.Format("%d",Len);
					//strlen+=_T("截取长度");
					//AfxMessageBox(strlen);
					//AfxMessageBox(cutstrtemp);
					ShowInfo(cutstrtemp,4);
					SetDlgItemText(IDC_EDIT_SN2,cutstrtemp);					
					m_strSNData2 = cutstrtemp;
					sprintf(LotSN2, "%s", cutstrtemp);
					UpdateData(false);
					SnReadOkFlag2 = true;
					//OnButtonOpen4();
				}
				else
				{
					strtemp = _T("");
					ShowInfo("扫描总位数与设置位数不符!",4);
				}
			}
		}
	}
}

void CCOMMDlg::OnComm5()
{
	VARIANT variant_inp;
	COleSafeArray safearray_inp;
	LONG len, k;
	BYTE rxdata[2048]; //设置BYTE数组 An 8-bit integerthat is not signed.
					   //const char b[6] = {0x04,0x11,0xA1,0x23,0x45,'\0'};
	CString strtemp, strHex;
	CString strErrCode;
	CString strErr;
	CString strShowMessage("");
	CString strRev("");
	int intRev = 0;
	BOOL Rev;
	//static int erroCount = 2;   //容错次数
	//static int erroFlag = 2;	//出错处理标志，2：首次发现错误，1：出错后已经发送提起命令，0：已经收到AA指令并发送了测试数据

	//lcx text
	char adc;
	CString stradc, strFlag;
	static int adc_flag = 0;
	//end;
	if (m_Comm5.GetCommEvent() == 2) //事件值为2表示接收缓冲区内有字符
	{
		variant_inp = m_Comm5.GetInput(); //读缓冲区
		safearray_inp = variant_inp; //VARIANT型变量转换为ColeSafeArray型变量
		len = safearray_inp.GetOneDimSize(); //得到有效数据长度
		for (k = 0; k < len; k++)
		{
			safearray_inp.GetElement(&k, rxdata + k);//转换为BYTE型数组
			BYTE bt = *(char*)(rxdata + k); //字符型
			strHex.Format("%C", bt); //将字符送入临时变量strtemp存放
			m_strRXData += strHex;//加入接收编辑框对应字符串
			m_strCom5Data += strHex;
			stradc += strHex;
		}
	//	SetDlgItemText(IDC_EDIT_KEY,m_strCom5Data);
		
		UpdateData(false);
		//PrintLog("Oncomm5事件接收:", FALSE);

		PrintLog(stradc, FALSE);
		ScrollEditText(IDC_EDIT_RECEIVE);
		ScrollEditText(IDC_EDIT_RECEIVE2);
	}

	// 判断本次接收的数据中是否包含版本信息
	CString strPattern = _T("TEST:VER(");
	int nFind = stradc.Find(strPattern);
	if (nFind != -1)
	{
		int nStart = nFind + strPattern.GetLength();          // 左括号后的起始位置
		int nEnd = stradc.Find(')', nStart);                  // 查找右括号
		if (nEnd != -1)
		{
			Version_Right = stradc.Mid(nStart, nEnd - nStart); // 提取括号内版本号
			// 可选：将提取的版本显示或记录
			PrintLog(_T("提取版本: ") + Version_Right, FALSE);
		}
	}
}

void CCOMMDlg::OnComm6()
{
	VARIANT variant_inp;
	COleSafeArray safearray_inp;
	LONG len, k;
	BYTE rxdata[2048]; //设置BYTE数组 An 8-bit integerthat is not signed.
					   //const char b[6] = {0x04,0x11,0xA1,0x23,0x45,'\0'};
	CString strtemp, strHex;
	CString strErrCode;
	CString strErr;
	CString strShowMessage("");
	CString strRev("");
	int intRev = 0;
	BOOL Rev;
	//static int erroCount = 2;   //容错次数
	//static int erroFlag = 2;	//出错处理标志，2：首次发现错误，1：出错后已经发送提起命令，0：已经收到AA指令并发送了测试数据

	//lcx text
	char adc;
	CString stradc, strFlag;
	static int adc_flag = 0;
	//end;
	if (m_Comm6.GetCommEvent() == 2) //事件值为2表示接收缓冲区内有字符
	{
		variant_inp = m_Comm6.GetInput(); //读缓冲区
		safearray_inp = variant_inp; //VARIANT型变量转换为ColeSafeArray型变量
		len = safearray_inp.GetOneDimSize(); //得到有效数据长度
		for (k = 0; k < len; k++)
		{
			safearray_inp.GetElement(&k, rxdata + k);//转换为BYTE型数组
			BYTE bt = *(char*)(rxdata + k); //字符型
			strHex.Format("%C", bt); //将字符送入临时变量strtemp存放
			m_strRXData2 += strHex;//加入接收编辑框对应字符串
			m_strCom6Data += strHex;
		}
		UpdateData(false);
		ScrollEditText(IDC_EDIT_RECEIVE);
		ScrollEditText(IDC_EDIT_RECEIVE2);
	}
}

void CCOMMDlg::OnButtonOpen2() 
{
	// TODO: Add your control notification handler code here
	CString csCaption;

	GetDlgItemText(IDC_BUTTON_OPEN2,csCaption);	
	if(csCaption.Compare("打开串口") == 0)  //执行打开动作
	{
		if(InitComm2())
		{
			ConnectSignTwo = true;
			//GetDlgItem(IDC_BUTTON_SEND)->EnableWindow();
			GetDlgItem(IDC_COMBO_PORT2)->EnableWindow(FALSE);
			GetDlgItem(IDC_COMBO_BAUD2)->EnableWindow(FALSE);
			//GetDlgItem(IDC_COMBO_STOP2)->EnableWindow(FALSE);
			SetDlgItemText(IDC_BUTTON_OPEN2,"关闭串口");
			
			UpdateData();
			::WritePrivateProfileString("COMM2","port",m_port2,m_strConfigFile);
			::WritePrivateProfileString("COMM2","baudRate",m_baud2,m_strConfigFile);
		}
	} else //执行关闭动作
	{
		m_Comm2.SetPortOpen(FALSE);
		//GetDlgItem(IDC_BUTTON_SEND)->EnableWindow(FALSE);
		GetDlgItem(IDC_COMBO_PORT2)->EnableWindow();
		GetDlgItem(IDC_COMBO_BAUD2)->EnableWindow();
		SetDlgItemText(IDC_BUTTON_OPEN2,"打开串口");
		m_bRcvSucc = false;
	}
///////////test////////////
	//m_ban1 = _T("测试NG");
	//UpdateData(FALSE);
	//m_ban2 = _T("测试NG");
	//if (Getkeyresult)
	//{
	//	m_ban1 = m_ban1 + _T("\r\n") + _T("获取PASS");
	//	m_ban2 = m_ban2 + _T("\r\n") + _T("获取PASS");

	//}
	//else
	//{
	//	m_ban1 = m_ban1 + _T("\r\n") + _T("获取NG");
	//	m_ban2 = m_ban2 + _T("\r\n") + _T("获取NG");

	//}
	//UpdateData(FALSE);

}
void CCOMMDlg::OnButtonOpen3()
{
	// TODO: Add your control notification handler code here
	CString csCaption;

	GetDlgItemText(IDC_BUTTON_OPEN3, csCaption);
	if (csCaption.Compare("打开串口") == 0)  //执行打开动作
	{
		if (InitComm3())
		{
			//ConnectSignTwo = true;
			//GetDlgItem(IDC_BUTTON_SEND)->EnableWindow();
			GetDlgItem(IDC_COMBO_PORT3)->EnableWindow(FALSE);
			GetDlgItem(IDC_COMBO_BAUD3)->EnableWindow(FALSE);
			SetDlgItemText(IDC_BUTTON_OPEN3, "关闭串口");

			UpdateData();
			::WritePrivateProfileString("COMM3", "port", m_port3, m_strConfigFile);
			::WritePrivateProfileString("COMM3", "baudRate", m_baud3, m_strConfigFile);
		}
	}
	else //执行关闭动作
	{
		m_Comm3.SetPortOpen(FALSE);
		GetDlgItem(IDC_COMBO_PORT3)->EnableWindow();
		GetDlgItem(IDC_COMBO_BAUD3)->EnableWindow();
		SetDlgItemText(IDC_BUTTON_OPEN3, "打开串口");
		//m_bRcvSucc = false;

	}
}

void CCOMMDlg::OnButtonOpen4()
{
	// TODO: Add your control notification handler code here
	CString csCaption;

	GetDlgItemText(IDC_BUTTON_OPEN4, csCaption);
	if (csCaption.Compare("打开串口") == 0)  //执行打开动作
	{
		if (InitComm4())
		{
			//ConnectSignTwo = true;
			GetDlgItem(IDC_COMBO_PORT4)->EnableWindow(FALSE);
			GetDlgItem(IDC_COMBO_BAUD4)->EnableWindow(FALSE);
			SetDlgItemText(IDC_BUTTON_OPEN4, "关闭串口");

			UpdateData();
			::WritePrivateProfileString("COMM4", "port", m_port4, m_strConfigFile);
			::WritePrivateProfileString("COMM4", "baudRate", m_baud4, m_strConfigFile);
		}
	}
	else //执行关闭动作
	{
		m_Comm4.SetPortOpen(FALSE);
		GetDlgItem(IDC_COMBO_PORT4)->EnableWindow();
		GetDlgItem(IDC_COMBO_BAUD4)->EnableWindow();
		SetDlgItemText(IDC_BUTTON_OPEN4, "打开串口");
		//m_bRcvSucc = false;

	}
}

void CCOMMDlg::OnButtonOpen5()
{
	// TODO: Add your control notification handler code here
	CString csCaption;

	GetDlgItemText(IDC_BUTTON_OPEN5, csCaption);
	if (csCaption.Compare("打开串口") == 0)  //执行打开动作
	{
		if (InitComm5())
		{
			//ConnectSignTwo = true;
			GetDlgItem(IDC_COMBO_PORT5)->EnableWindow(FALSE);
			GetDlgItem(IDC_COMBO_BAUD5)->EnableWindow(FALSE);
			SetDlgItemText(IDC_BUTTON_OPEN5, "关闭串口");

			UpdateData();
			::WritePrivateProfileString("COMM5", "port", m_port5, m_strConfigFile);
			::WritePrivateProfileString("COMM5", "baudRate", m_baud5, m_strConfigFile);
		}
	}
	else //执行关闭动作
	{
		m_Comm5.SetPortOpen(FALSE);
		GetDlgItem(IDC_COMBO_PORT5)->EnableWindow();
		GetDlgItem(IDC_COMBO_BAUD5)->EnableWindow();
		SetDlgItemText(IDC_BUTTON_OPEN5, "打开串口");
		//m_bRcvSucc = false;

	}
}

void CCOMMDlg::OnButtonOpen6()
{
	// TODO: Add your control notification handler code here
	CString csCaption;

	GetDlgItemText(IDC_BUTTON_OPEN6, csCaption);
	if (csCaption.Compare("打开串口") == 0)  //执行打开动作
	{
		if (InitComm6())
		{
			//ConnectSignTwo = true;
			GetDlgItem(IDC_COMBO_PORT6)->EnableWindow(FALSE);
			GetDlgItem(IDC_COMBO_BAUD6)->EnableWindow(FALSE);
			SetDlgItemText(IDC_BUTTON_OPEN6, "关闭串口");

			UpdateData();
			::WritePrivateProfileString("COMM6", "port", m_port6, m_strConfigFile);
			::WritePrivateProfileString("COMM6", "baudRate", m_baud6, m_strConfigFile);
		}
	}
	else //执行关闭动作
	{
		m_Comm6.SetPortOpen(FALSE);
		GetDlgItem(IDC_COMBO_PORT6)->EnableWindow();
		GetDlgItem(IDC_COMBO_BAUD6)->EnableWindow();
		SetDlgItemText(IDC_BUTTON_OPEN6, "打开串口");
		//m_bRcvSucc = false;

	}
}

BOOL CCOMMDlg::InitComm2()
{
	int port = 0;
	CString strSet = "";
	CString strBaud,strStop;
	
	if(m_Comm2.GetPortOpen())
		m_Comm2.SetPortOpen(FALSE);

	port = GetDlgItemInt(IDC_COMBO_PORT2);
	m_Comm2.SetCommPort(port);   //选择com
	if( !m_Comm2.GetPortOpen())
		m_Comm2.SetPortOpen(TRUE);//打开串口
	else
		AfxMessageBox("Cannot open serial port");

	GetDlgItemText(IDC_COMBO_BAUD2,strBaud);
	//GetDlgItemText(IDC_COMBO_STOP,strStop);
	strSet = strBaud + ",n,8,1";   //波特率，无校验，8个数据位，1个停止位

	m_Comm2.SetSettings(strSet); 
	//ly_update_增大缓冲区，减少界面阻塞情况
	SetupComm(m_Comm2,1024,1024);
	//ly_update
	m_Comm2.SetRThreshold(1); 
	//参数1表示每当串口接收缓冲区中有多于或等于1个字符时将引发一个接收数据的OnComm事件
	m_Comm2.SetInputLen(0);  //设置当前接收区数据长度为0
	m_Comm2.GetInput();//先预读缓冲区以清除残留数据

	return TRUE;
}
BOOL CCOMMDlg::InitComm3()
{
	int port = 0;
	CString strSet = "";
	CString strBaud, strStop, strSnLength;

	if (m_Comm3.GetPortOpen())
		m_Comm3.SetPortOpen(FALSE);

	port = GetDlgItemInt(IDC_COMBO_PORT3);
	m_Comm3.SetCommPort(port);   //选择com
	if (!m_Comm3.GetPortOpen())
		m_Comm3.SetPortOpen(TRUE);//打开串口
	else
		AfxMessageBox("Cannot open serial port");

	GetDlgItemText(IDC_COMBO_BAUD3, strBaud);
	//GetDlgItemText(IDC_COMBO_STOP,strStop);
	strSet = strBaud + ",n,8,1";   //波特率，无校验，8个数据位，1个停止位

	m_Comm3.SetSettings(strSet);
	//ly_update_增大缓冲区，减少界面阻塞情况
	SetupComm(m_Comm3, 1024, 1024);
	//ly_update
	GetDlgItemText(IDC_EDIT_SN_LENGTH, strSnLength);//获取流水号长度
	if (strSnLength != "")
	{
		intSnLength = _ttoi(strSnLength);
		m_Comm3.SetRThreshold(intSnLength);//参数1表示每当串口接收缓冲区中有多于或等于1个字符时将引发一个接收数据的OnComm事件
	}
	else
	{
		MessageBox("未设置SN数据长度,请填写对应的SN数据长度!");
		return FALSE;
	}

	m_Comm3.SetInputLen(0);  //设置当前接收区数据长度为0
	m_Comm3.GetInput();//先预读缓冲区以清除残留数据

	return TRUE;
}

BOOL CCOMMDlg::InitComm4()
{
	int port = 0;
	CString strSet = "";
	CString strBaud, strStop, strSnLength;

	if (m_Comm4.GetPortOpen())
		m_Comm4.SetPortOpen(FALSE);

	port = GetDlgItemInt(IDC_COMBO_PORT4);
	m_Comm4.SetCommPort(port);   //选择com
	if (!m_Comm4.GetPortOpen())
		m_Comm4.SetPortOpen(TRUE);//打开串口
	else
		AfxMessageBox("Cannot open serial port");

	GetDlgItemText(IDC_COMBO_BAUD4, strBaud);
	//GetDlgItemText(IDC_COMBO_STOP,strStop);
	strSet = strBaud + ",n,8,1";   //波特率，无校验，8个数据位，1个停止位

	m_Comm4.SetSettings(strSet);
	//ly_update_增大缓冲区，减少界面阻塞情况
	SetupComm(m_Comm4, 1024, 1024);
	//ly_update
	GetDlgItemText(IDC_EDIT_SN_LENGTH, strSnLength);//获取流水号长度
	if (strSnLength != "")
	{
		intSnLength = _ttoi(strSnLength);
		m_Comm4.SetRThreshold(intSnLength);//参数1表示每当串口接收缓冲区中有多于或等于1个字符时将引发一个接收数据的OnComm事件
	}
	else
	{
		MessageBox("未设置SN数据长度,请填写对应的SN数据长度!");
		return FALSE;
	}

	m_Comm4.SetInputLen(0);  //设置当前接收区数据长度为0
	m_Comm4.GetInput();//先预读缓冲区以清除残留数据

	return TRUE;
}

BOOL CCOMMDlg::InitComm5()
{
	int port = 0;
	CString strSet = "";
	CString strBaud, strStop, strSnLength;

	if (m_Comm5.GetPortOpen())
		m_Comm5.SetPortOpen(FALSE);

	port = GetDlgItemInt(IDC_COMBO_PORT5);
	m_Comm5.SetCommPort(port);   //选择com
	if (!m_Comm5.GetPortOpen())
		m_Comm5.SetPortOpen(TRUE);//打开串口
	else
		AfxMessageBox("Cannot open serial port");

	GetDlgItemText(IDC_COMBO_BAUD5, strBaud);
	//GetDlgItemText(IDC_COMBO_STOP,strStop);
	strSet = strBaud + ",n,8,1";   //波特率，无校验，8个数据位，1个停止位

	m_Comm5.SetSettings(strSet);
	//ly_update_增大缓冲区，减少界面阻塞情况
	SetupComm(m_Comm5, 2048, 2048);
	//ly_update
	//GetDlgItemText(IDC_EDIT_SN_LENGTH, strSnLength);//获取流水号长度
	//if (strSnLength != "")
	//{
	//	intSnLength = _ttoi(strSnLength);
	//	m_Comm5.SetRThreshold(intSnLength);//参数1表示每当串口接收缓冲区中有多于或等于1个字符时将引发一个接收数据的OnComm事件
	//}
	//else
	//{
	//	MessageBox("未设置SN数据长度,请填写对应的SN数据长度!");
	//	return FALSE;
	//}
	m_Comm5.SetRThreshold(1);
	//参数1表示每当串口接收缓冲区中有多于或等于1个字符时将引发一个接收数据的OnComm事件
	m_Comm5.SetInputLen(0);  //设置当前接收区数据长度为0
	m_Comm5.GetInput();//先预读缓冲区以清除残留数据

	return TRUE;
}

BOOL CCOMMDlg::InitComm6()
{
	int port = 0;
	CString strSet = "";
	CString strBaud, strStop, strSnLength;

	if (m_Comm6.GetPortOpen())
		m_Comm6.SetPortOpen(FALSE);

	port = GetDlgItemInt(IDC_COMBO_PORT6);
	m_Comm6.SetCommPort(port);   //选择com
	if (!m_Comm6.GetPortOpen())
		m_Comm6.SetPortOpen(TRUE);//打开串口
	else
		AfxMessageBox("Cannot open serial port");

	GetDlgItemText(IDC_COMBO_BAUD6, strBaud);
	//GetDlgItemText(IDC_COMBO_STOP,strStop);
	strSet = strBaud + ",n,8,1";   //波特率，无校验，8个数据位，1个停止位

	m_Comm6.SetSettings(strSet);
	//ly_update_增大缓冲区，减少界面阻塞情况
	SetupComm(m_Comm6, 2048, 2048);
	//ly_update
	//GetDlgItemText(IDC_EDIT_SN_LENGTH, strSnLength);//获取流水号长度
	//if (strSnLength != "")
	//{
	//	intSnLength = _ttoi(strSnLength);
	//	m_Comm6.SetRThreshold(intSnLength);//参数1表示每当串口接收缓冲区中有多于或等于1个字符时将引发一个接收数据的OnComm事件
	//}
	//else
	//{
	//	MessageBox("未设置SN数据长度,请填写对应的SN数据长度!");
	//	return FALSE;
	//}
	m_Comm6.SetRThreshold(1);
	//参数1表示每当串口接收缓冲区中有多于或等于1个字符时将引发一个接收数据的OnComm事件
	m_Comm6.SetInputLen(0);  //设置当前接收区数据长度为0
	m_Comm6.GetInput();//先预读缓冲区以清除残留数据

	return TRUE;
}
void CCOMMDlg::OnChkHex() 
{
	// TODO: Add your control notification handler code here
	UpdateData();
}

void CCOMMDlg::OnChkDebug() 
{
	// TODO: Add your control notification handler code here
	UpdateData();
	if(m_bDebug)
	{
		GetDlgItem(IDC_BUTTON_SEND)->EnableWindow(true);
		GetDlgItem(IDC_EDIT_MANUL_SEND)->EnableWindow(true);
		GetDlgItem(IDC_BUTTON_SEND)->ShowWindow(TRUE);
		GetDlgItem(IDC_EDIT_MANUL_SEND)->ShowWindow(TRUE); 
		GetDlgItem(IDC_STATIC9)->ShowWindow(TRUE);
	}
	else
	{
		GetDlgItem(IDC_BUTTON_SEND)->EnableWindow(false);
		GetDlgItem(IDC_EDIT_MANUL_SEND)->EnableWindow(false);
		GetDlgItem(IDC_BUTTON_SEND)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDIT_MANUL_SEND)->ShowWindow(FALSE);
		GetDlgItem(IDC_STATIC9)->ShowWindow(FALSE);
	}
}

#ifdef USBSCAN
void CCOMMDlg::OnBtnModify2()
{
	// TODO: Add your control notification handler code here
	GetDlgItem(IDC_EDT_LAXIAN)->EnableWindow(true);
	GetDlgItem(IDC_EDT_CESHIGONG)->EnableWindow(true);
	GetDlgItem(IDC_BTN_APPLY2)->EnableWindow(true);
}

void CCOMMDlg::OnBtnApply2()
{
	// TODO: Add your control notification handler code here
	UpdateData();
	if ((m_laxian != "") && (m_ceshigong != ""))
	{
		GetDlgItem(IDC_EDT_LAXIAN)->EnableWindow(false);
		GetDlgItem(IDC_EDT_CESHIGONG)->EnableWindow(false);
		GetDlgItem(IDC_BTN_APPLY2)->EnableWindow(false);
		m_bSet = true;
		//WriteDB("0");
		WriteConfig();
	}
	else
	{
		m_bSet = false;
		MessageBox("参数设置不完整，将不能进行测试！");
	}
}
#endif

 
//true 容错处理已经完成
bool CCOMMDlg::ProcessError()
{
	//bool bRet = false;
	//发两次
	if (erroCount > 0)
	{
		Sleep(3000);//wait 0.5s to send  
		if((testId == 0x78) && (erroCount == 3))
		{
			m_strSend = "08337855016501220a";
		}
		SendData(m_strSend);
		erroCount--;
		return false;
	}

	switch(erroFlag) {
	case 2: //首次发现错误
	//	SendData(CMD_RAISE_HEAD); //提起气缸
	//	SendData(CMD_END_HEAD); //0177 stop test
		boardfailed = true;
		if(boardfailed && boardfailed2)
		{
			EndTest();
		}
		m_nErrPoint = m_nStart;
		m_nErrBoardNum = m_nBoardNum; //出错板号

		erroCount = 5;
//		erroFlag = 1;
		return true;//false;
		//break;
	case 0:		//容错处理完成
		erroFlag = 2; 
		erroCount = 5;
		return true;
		//break;
	default:
		return false;
	}
}

//true 容错处理已经完成
bool CCOMMDlg::ProcessError2()
{
	//bool bRet = false;
	//发两次
	if (erroCount2 > 0)
	{
		Sleep(3000);//wait 0.5s to send 
		if((testId2 == 0x78) && (erroCount2 == 3))
		{
			m_strSend2 = "08337855026501220a";
		}
		SendData2(m_strSend2);
		erroCount2--;
		return false;
	}

	switch(erroFlag) {
	case 2: //首次发现错误
	//	SendData(CMD_RAISE_HEAD); //提起气缸
	//	SendData(CMD_END_HEAD); //0177 stop test
		boardfailed2 = true;
		if(boardfailed && boardfailed2)
		{
			EndTest();
		}
		m_nErrPoint2 = m_nStart2;
		m_nErrBoardNum = m_nBoardNum2; //出错板号

		erroCount2 = 5;
//		erroFlag = 1;
		return true;//false;
		//break;
	case 0:		//容错处理完成
		erroFlag = 2; 
		erroCount2 = 5;
		return true;
		//break;
	default:
		return false;
	}
}

int ReturnScale_7490(CString io)
{
	CString scale_1,scale_2,scale_3,scale_6;
	scale_1 = "0 A B" ;//统一用大写保持一致
	scale_2 = "1 3 6 F C";
	scale_3 = "4 D" ;
	scale_6 = "2 5 7 D 10" ;
	if(scale_1.Find(io) != -1)
		return 1;//通道的降压比例
	if(scale_2.Find(io) != -1)
		return 2;//通道的降压比例
	if(scale_3.Find(io) != -1)
		return 3;
	if(scale_6.Find(io) != -1)
		return 6;
	return 0;//通道错误
}
#define ERROR_LIMIT		0.1
bool CCOMMDlg::caculateADC(int adc)
{
	double  tem;
	bool connect = true;
//	MYSQL_RES *result;
//	MYSQL_ROW row;
	
	tem = (float)adc * 5 /4096;//采样的电压，待转换。
	//解析通道
	CString strIO,sql;
	strIO = m_strSend.Mid(6,m_strSend.GetLength()-6);   //跳过 测试id (测试id 64 和电压检测项64重复);
	strIO = strIO.Mid(strIO.Find("64")+3,1); //0-F:测试通道
    strIO.MakeUpper();//全部转成大写，防止大小写不一致
	
	tem = tem*ReturnScale_7490(strIO);//计算实际电压
	m_7490Adc.Format("%1.3f",tem);//记录每一次7490采样的实际电压。写入数据库
//	if(tem > 0)
	//	return true;
	//必须访问数据库
//	return true;//boardItem1.judgeVoltage(idmapbuf.findName(testId),tem);
	//read configuration from database
/*	sql.Format("select now(); ");
	if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
	{ 
		connect = false;
	}
	if(!(result=mysql_use_result(&mysql)))
	{ 
		connect = false;
	}
	while(row=mysql_fetch_row(result))  
	{
	}

	//
	if(connect)//judge whether database connect well
	{
		if(boardItem1.whetherVoltageHasSetType(idmapbuf.findName(testId)))  // whether does this id set voltage range,if not then let the below code to handle with.
			return boardItem1.judgeVoltage(idmapbuf.findName(testId),tem);
	}
	*/
	//scart handle
	//testid scart_rgb 1v-3.5v,  0x77
	//		 scart_cvbs 0-0.5v ,  0x76
	//		 scart_43  9v-13v     0x78
	//		 scart_169  4.5-7v    0x79
	switch(testId)
	{
	case 0x25://5 12V
		if(	m_checkBoard3.GetCheck() == 1)
		{//13.2 11.5
			if(tem <= atof(voltage_top) && tem >=atof(voltage_bottom))
			{
				return true;
			}
			else
			{
				if(m_Log.GetCheck() == 1)
					ShowInfo("12V屏电压错误");
				return false;
			}
		}
		else
		{//5.5 4.8
			if(tem <= atof(five_voltage_top) && tem >=atof(five_voltage_bottom))
			{
				return true;
			}
			else
			{
				if(m_Log.GetCheck() == 1)
					ShowInfo("5V屏电压错误");
				return false;
			}
		}
	
	case 0x24://scart_rgb
		if(tem <= atof(five_voltage_top) && tem >=atof(five_voltage_bottom))
			return true;
		else
		{
			if(m_Log.GetCheck() == 1)
				ShowInfo("5V电压错误");
			return false;
		}
	case 0x23://scart_43
		if(tem <= atof(voltage_top) && tem >=atof(voltage_bottom))
			return true;
		else
		{
			if(m_Log.GetCheck() == 1)
				ShowInfo("12V电压错误");
			return false;
		}
	default:
		return false;	
	}
	
	return false;
}

bool CCOMMDlg::caculateADC2(int adc)
{
	double  tem;
	bool connect = true;
//	MYSQL_RES *result;
//	MYSQL_ROW row;
	
	tem = (float)adc * 5 /4096;//采样的电压，待转换。
	//解析通道
	CString strIO,sql;
	strIO = m_strSend2.Mid(6,m_strSend2.GetLength()-6);   //跳过 测试id (测试id 64 和电压检测项64重复);
	strIO = strIO.Mid(strIO.Find("64")+3,1); //0-F:测试通道
    strIO.MakeUpper();//全部转成大写，防止大小写不一致
	
	tem = tem*ReturnScale_7490(strIO);//计算实际电压
	m_7490Adc2.Format("%1.3f",tem);//记录每一次7490采样的实际电压。写入数据库
//	if(tem > 0)
	//	return true;
	//必须访问数据库
//	return true;//boardItem1.judgeVoltage(idmapbuf.findName(testId),tem);
	//read configuration from database
/*	sql.Format("select now(); ");
	if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
	{ 
		connect = false;
	}
	if(!(result=mysql_use_result(&mysql)))
	{ 
		connect = false;
	}
	while(row=mysql_fetch_row(result))  
	{
	}

	//
	if(connect)//judge whether database connect well
	{
		if(boardItem1.whetherVoltageHasSetType(idmapbuf.findName(testId)))  // whether does this id set voltage range,if not then let the below code to handle with.
			return boardItem1.judgeVoltage(idmapbuf.findName(testId),tem);
	}
	*/
	//scart handle
	//testid scart_rgb 1v-3.5v,  0x77
	//		 scart_cvbs 0-0.5v ,  0x76
	//		 scart_43  9v-13v     0x78
	//		 scart_169  4.5-7v    0x79
	switch(testId2)
	{
	case 0x25://5 12V
		if(	m_checkBoard3.GetCheck() == 1)
		{
			if(tem <= atof(voltage_top) && tem >=atof(voltage_bottom))
			{
				return true;
			}
			else
			{
				if(m_Log.GetCheck() == 1)
					ShowInfo("12V屏电压错误");
				return false;
			}
		}
		else
		{
			if(tem <= atof(five_voltage_top) && tem >=atof(five_voltage_bottom))
			{
				return true;
			}
			else
			{
				if(m_Log.GetCheck() == 1)
					ShowInfo("5V屏电压错误");
				return false;
			}
		}
	case 0x24://scart_rgb
		if(tem <= atof(five_voltage_top) && tem >=atof(five_voltage_bottom))
			return true;
		else
			return false;
	case 0x23://scart_43
		if(tem <= atof(voltage_top) && tem >=atof(voltage_bottom))
			return true;
		else
			return false;
	default:
		return false;	
	}
	
	return false;
}

int stradcChangInt(CString stradc)
{
	int length = stradc.GetLength();
	int total = 0,cur;
	if(length != 3)
		return 0;
	for(int i =0;i< length;i++)
	{
		if(stradc[i] >='0' && stradc[i] <='9')
				cur = stradc[i] - 0x30;
		else if(stradc[i] >='A' && stradc[i] <='F')
			cur = stradc[i] - 65 +10; 
		else
			return 0;
		total += cur*(int)pow((double)16,length-1-i);	
	}

	return total;
}

Audio strAudioAdcChangInt(CString stradc)
{
	Audio t;
	t.max = 0;
	t.min = 0;
    t.freq = 0;
	int length = stradc.GetLength();
	int cur;
	if(length != 6)
		return t;
	for(int i = 0;i<6;i++)
	{
		if(stradc[i] >='0' && stradc[i] <='9')
				cur = stradc[i] - 0x30;
		else if(stradc[i] >='A' && stradc[i] <='F')
			cur = stradc[i] - 65 +10; 
	
		switch(i)
		{
		case 0:
			t.max = cur*16;
			break;
		case 1:
			t.max+= cur;
			break;
		case 2:
			t.min = cur*16;
			break;
		case 3:
			t.min += cur;
			break;
		case 4:
			t.freq = cur*16;
			break;
		case 5:
			t.freq += cur;
			break;
		}
	}
	return t;
}
#define SCALE 2//降压比例
bool CCOMMDlg::caculateAudioADC(Audio t,int boardnum)
{
	float vmax,vmin; 
	float afterMax,afterMin,vbase;
	char str[25];
	double audio_v;
	int Mac_v,Min_v;
	int testaudio;
	CString strtestID;
	CByteArray temid ;

	//vmax = (float)(t.max*5/256);
	//vmin = (float)(t.min*5/256);//音频短路电压，测出该值进行判断

	if(boardnum == 1)
	{
		strtestID = m_strSend.Mid(12,2);
		String2Hex(strtestID,temid);
		testaudio = temid[0];

		if((testId == 0x19||testId == 0x20)||(testId == 0x15||testId == 0x16)||(testId == 0x17||testId == 0x18))
		{
			if((t.freq > 84) && (t.freq < 112))//ly_change 84<x<112
				return true;
		}
		else if((testId == 0x22) || ((testId == 0x78)&&(testaudio == 0x00)))
		{
			vmax = atof(leftaudio_voltage_top);
			vmin = atof(leftaudio_voltage_bottom);

			Mac_v = vmax*256/5;
			Min_v = vmin*256/5;
			
			audio_v = (double)t.min*5/256;
			gcvt(audio_v,5,str);
			m_strRXData += "\r\n";
			m_strRXData +="left_v_1 = ";
			m_strRXData += str;
			m_strRXData += "\r\n";

			if(t.min > Min_v && t.min < Mac_v)
				return true;

		}
		else if((testId == 0x21) || ((testId == 0x78)&&(testaudio == 0x01)))
		{
			
			vmax = atof(rightaudio_voltage_top);
			vmin = atof(rightaudio_voltage_bottom);

			Mac_v = vmax*256/5;
			Min_v = vmin*256/5;

			audio_v = (double)t.min*5/256;
			gcvt(audio_v,5,str);
			m_strRXData += "\r\n";
			m_strRXData+= "right_v_1 = ";
			m_strRXData += str;
			m_strRXData += "\r\n";


			if(t.min > Min_v && t.min < Mac_v)
				return true;
		}
		else
		{
			return false;
		}
	}

	if(boardnum == 2)
	{
		strtestID = m_strSend2.Mid(12,2);
		String2Hex(strtestID,temid);
		testaudio = temid[0];

		if((testId2 == 0x19||testId2 == 0x20)||(testId2 == 0x15||testId2 == 0x16)||(testId2 == 0x17||testId2 == 0x18))
		{
			if((t.freq > 84) && (t.freq < 112))//ly_change 84<x<112
				return true;
		}
		else if((testId2 == 0x22) || ((testId2 == 0x78)&&(testaudio == 0x00)))
		{
			vmax = atof(leftaudio_voltage_top);
			vmin = atof(leftaudio_voltage_bottom);

			Mac_v = vmax*256/5;
			Min_v = vmin*256/5;

			audio_v = (double)t.min*5/256;
			gcvt(audio_v,5,str);
			m_strRXData2 += "\r\n";
			m_strRXData2 += "left_v_2 = ";
			m_strRXData2 += str;
			m_strRXData2 += "\r\n";


			if(t.min > Min_v && t.min < Mac_v)
				return true;
		}
		else if((testId2 == 0x21) || ((testId2 == 0x78)&&(testaudio == 0x01)))
		{
			vmax = atof(rightaudio_voltage_top);
			vmin = atof(rightaudio_voltage_bottom);

			Mac_v = vmax*256/5;
			Min_v = vmin*256/5;

			audio_v = (double)t.min*5/256;
			gcvt(audio_v,5,str);
			m_strRXData2 += "\r\n";
			m_strRXData2 += "right_v_2 = ";
			m_strRXData2 += str;
			m_strRXData2 += "\r\n";


			if(t.min > Min_v && t.min < Mac_v)
				return true;
		}
		else
		{
			return false;
		}
	}


	
	//AfxMessageBox(str_test);
	//1074985984 - ok
	//1072685056 - ng
/*	if((t.freq > 84) && (t.freq < 112))//ly_change 84<x<112
		return true;
	else if(t.min > 150)
		return true;
	//else if(vmin > 1.8)//N->HEX*5/256
	//	return true;
	//if(vmax > 1.8)
	//	return true;
	else
		return false;*/  //liuyang_modify




	vbase = (vmax + vmin)/2;

	//周期
	//freq单位、范围、大小调整在这里

	//转换为实际电压
	afterMax = (vmax-vbase)*SCALE;
	afterMin = (vbase - vmin)*SCALE;
	//判断基准电压是否正确 基准电压2.5 v
	
	if(vmax <= 2.62)//N->HEX*5/256
	{
		return false;
	}
	//记录实际电压 存入数据库
	//m_audio.Format("%1.3f,-%1.3f",afterMax,afterMin);
	if(( t.freq < 89)||(t.freq > 111))
	{
		if(m_Log.GetCheck() == 1)
			ShowInfo("音频信号频率不为1KHz!");
		return false;
	}
	else
	{
		return true;
	}
	//周期
	//如需要写入数据库记录freq
	m_audio.Format("%1.3f,-%1.3f,频率:%1.2fKHz,",afterMax,afterMin,(float)t.freq / 100.0);
    
	if(vmax == vmin)
	{
		if(m_Log.GetCheck() == 1)
			ShowInfo("不是音频信号!");
		return false;
	}

	//判断基准电压是否正确 基准电压2.5 v
	if(vbase < 2.4 || vbase > 2.7)
	{
		if(m_Log.GetCheck() == 1)
			ShowInfo("基准不正确");
		return false;
	}
	//实际电压的绝对值差值 的误差应在 5% 之内
	if(fabs(afterMax-afterMin) >= afterMax*0.05 )
	{
		return false;
	}
	//从数据库获取电压的范围
//	if(boardItem1.whetherVoltageHasSetType(idmapbuf.findName(testId)))  // whether does this id set voltage range,if not then let the below code to handle with.
	if(!boardItem1.judgeVoltage(idmapbuf.findName(testId),afterMax))
		return false;

//	if(!boardItem1.judgeVoltage(idmapbuf.findName("audio_freq"),***))
//		return false;
//周期

	//  电压的有效范围
/*
	if(afterMax < 1 ||afterMax > 4.2)
		return false;
	//记录实际电压 存入数据库
*/
  //	m_audio.Format("%1.3f,%1.3f",afterMax,afterMin);
	
	return true;
}
void CCOMMDlg::showFaild(int nNum)
{
	switch (nNum)
	{
	case 1:
		GetDlgItem(IDC_STATIC_FAILD1)->ShowWindow(SW_SHOW);
		//GetDlgItem(IDC_EDT_BAN1)->ShowWindow(SW_HIDE);
		break;
	case 2:
		GetDlgItem(IDC_STATIC_FAILD2)->ShowWindow(SW_SHOW);
		//GetDlgItem(IDC_EDT_BAN2)->ShowWindow(SW_HIDE);
		break;
	}	
}

void CCOMMDlg::saveResultToBuf(int boardNum,BYTE _testid,bool OKorNg)
{
	CString itemName = idmapbuf.findName(_testid);
	Item item = boardItem1.findItem(itemName);
	if(boardNum ==1)//board 1
	{					
		if(item.testType == 0)//需要存入实际电压
		{
			if("" != m_7490Adc)
				boardItem1.AddItem(itemName,m_7490Adc);
			else if("" != m_audio)
				boardItem1.AddItem(itemName,m_audio);
		}
		else if(item.testType == 1)//需要写入OK or NG
		{
			if(OKorNg)
				boardItem1.AddItem(itemName,"OK");
			else
				boardItem1.AddItem(itemName,"NG");
		}
	}
	else if(boardNum == 2)//board 2
	{
		if(item.testType == 0)//需要存入实际电压
		{
			if("" != m_7490Adc)
				boardItem2.AddItem(itemName,m_7490Adc);
			else if("" != m_audio)
				boardItem2.AddItem(itemName,m_audio);
		}
		else if(item.testType == 1)//需要写入OK or Ng
		{
			if(OKorNg )
				boardItem2.AddItem(itemName,"OK");
			else
				boardItem2.AddItem(itemName,"NG");
		}	
  }
	m_7490Adc = "";
	m_7490Adc2 = "";
	m_audio = "";
 item = boardItem1.findItem(itemName);
}


bool CCOMMDlg::createTable(CString order)
{
	CString sql;
//	MYSQL_RES *result;
//	MYSQL_ROW row;
	int count = 0;
	bool flag = false;
	if(order == "")
	{
		AfxMessageBox("工单号为空");
		return false;
	}
	sql.Format(" show tables like '%%%s%%'",order);
//	if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
//	{ 
//		return false;
//	}
//	if(!(result=mysql_use_result(&mysql)))
//	{ 
//		return false;
//	}
//	while(row=mysql_fetch_row(result))
//	{
//		count++;///exist
//	}
	if(count == 2)//not need to create table . board,error both exist.
		return false ;
	//not exist then create order
	CString boardTable,errorTable;
	//	boardTable = order + "board";
	boardTable.Format("%sboard",order);
	errorTable.Format("%serror",order);
	//board table	
	sql = boardItem1.createTableString(boardTable);
//	if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
//	{ 
//		return false;
//	}
	//error table
	sql = boardItem1.createTableString(errorTable);
//	if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
//	{ 
//		return false;
//	}
	
	return true;
}

void CCOMMDlg::OnBtnConfig() 
{
	static char BASED_CODE szFilter[] = "文本文件(*.txt)|*.txt|所有文件(*.*)|*.*||";

	CFileDialog FileDlg( TRUE,  NULL,  NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, szFilter );

	if( FileDlg.DoModal() ==IDOK )
	{
	    CCOMMApp  *papp = (CCOMMApp*)AfxGetApp();                   // ***** 生成指向运用程序类的指针*****

		papp->cstrCfgFile = FileDlg.GetPathName( );
		papp->pDlg = (void*)this;
		m_dlgConfig.DoModal();
	}  
}
class dataColumn
{
public :
	CString column;
	int index;
	dataColumn(CString name = "",int ind = 0):column(name),index(ind){}
};
class dataColumnBuf
{
public:
	vector<dataColumn> dataColumnbuf;

	void addColumn(CString column,int ind)
	{
		dataColumn datacolumn(column,ind);
		dataColumnbuf.push_back(datacolumn);
	}
	CString returnColumnName(int ind)
	{
		vector<dataColumn>::iterator iter;
		for(iter =dataColumnbuf.begin();iter !=  dataColumnbuf.end();iter++)
		{
			if(iter->index == ind)
				return iter->column;
		}
		return "";
	}
	int size()
	{
		return dataColumnbuf.size() ;
	}
};
bool CCOMMDlg::ReadVoltageSetting(CString gongdanhao)
{
#if 0
	CString sql;
	MYSQL_RES *result;
	MYSQL_ROW row;
	dataColumnBuf Columnbuf;
	bool exists_flag = false;

	boardItem1.clearVolageRange();//clear voltage 
	sql = "desc pcba_setting";//read columns name 
	if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
	{ 
		return false;
	}
	if(!(result=mysql_use_result(&mysql)))
	{ 
		return false;
	}
	int i =0;
	while(row=mysql_fetch_row(result))//   
	{
		Columnbuf.addColumn(row[0],i++);
	}
	//firstly, read user define range
	sql.Format("select * from pcba_setting where parameterType='%s'",gongdanhao);
		if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
	{ 
		return false;
	}
	if(!(result=mysql_use_result(&mysql)))
	{ 
		return false;
	}
	int count = Columnbuf.size(); 
	i = 0;
	CString temrow;
	while(row=mysql_fetch_row(result))  
	{
		exists_flag = true;
		for(i = 2; i < count; i++)
		{	if(row[i] != NULL)
			{
				temrow.Format("%s",row[i]);
				boardItem1.ReadVoltageRangeToBuf( Columnbuf.returnColumnName(i),temrow);
			}
		}
	}
	if(exists_flag)//
	{
		return true;//user define parameters existed.
	}
	//user define parameters not exists , read the standard configuration
	sql.Format("select * from pcba_setting where parameterType='%s'","standard");
	if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
	{ 
		return false;
	}
	if(!(result=mysql_use_result(&mysql)))
	{ 
		return false;
	}
	count = Columnbuf.size(); 
	i = 0;
	while(row=mysql_fetch_row(result))  
	{
		for(i = 2; i < count; i++)
		{	if(row[i] != NULL)
			{
				temrow.Format("%s",row[i]);
				boardItem1.ReadVoltageRangeToBuf( Columnbuf.returnColumnName(i),temrow);
			}
		}
	}
#endif	
	return true;
}
bool CCOMMDlg::WriteVoltageSetting(CString standard)
{
#if 0
	CString sql;
	MYSQL_RES *result;
	MYSQL_ROW row; 
	bool exist = false;
	//judge whether user define existed
	sql.Format("select * from pcba_setting where parametertype='%s'",m_gongdan);
	if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
	{ 
		return false;
	}
	if(!(result=mysql_use_result(&mysql)))
	{ 
		return false;
	}
	while(row=mysql_fetch_row(result))  
	{
		exist = true;
	}
	//
	if(standard !="standard")
	{
		if(exist)
			sql =   boardItem1.updateVoltageString(m_gongdan);
		else
			sql =   boardItem1.insertVoltageString(m_gongdan);
	}
	else
	{
	//	sql =   boardItem1.createRangSettingTableString();
     //	sql =   boardItem1.insertVoltageString("standard");
    	sql =   boardItem1.updateVoltageString("standard");
	}
	
	if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
	{ 
		return false;
	}
	//for debug
	sql =   boardItem1.insertVoltageString("standard");
	if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
	{ 
		return false;
	}
#endif//


	return true;
}
void CCOMMDlg::OnButtonSetting() 
{
	// TODO: Add your control notification handler code here
	ReadVoltageSetting(m_gongdan);
	RangSetting rangSetting;
	rangSetting.DoModal();
}
void CCOMMDlg::OnStartTimer() 
{
   m_nTimer = SetTimer(1, 1000, 0);
   SetDlgItemText(IDC_STATIC_time,"0 秒");;
   TotalTime = 0;
}

void CCOMMDlg::OnStopTimer() 
{
   KillTimer(m_nTimer);   
}


void CCOMMDlg::DisableButton(bool flag)
{
	GetDlgItem(IDC_CHK_DEBUG)->EnableWindow(flag);
	GetDlgItem(IDC_BTN_OPENFILE)->EnableWindow(flag);
	GetDlgItem(IDC_BTN_CONFIG)->EnableWindow(flag);
	GetDlgItem(IDC_BUTTON_SETTING)->EnableWindow(flag);
//	GetDlgItem(IDC_BTN_MANUAL)->EnableWindow(flag);

	//m_checkBoard1.SetCheck(flag);
    m_checkBoard2.SetCheck(flag);
	m_checkBoard1.EnableWindow(flag);
	m_checkBoard2.EnableWindow(flag);
}

BOOL CCOMMDlg::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	  cs.style |= WS_OVERLAPPED | WS_SYSMENU | WS_BORDER;

   // Size the window to 1/3 screen size and center it
   cs.cy = ::GetSystemMetrics(SM_CYSCREEN) / 6;
   cs.cx = ::GetSystemMetrics(SM_CXSCREEN) / 6;
   cs.y = ((cs.cy * 3) - cs.cy) / 4;
   cs.x = ((cs.cx * 3) - cs.cx) / 4;
	return CDialog::PreCreateWindow(cs);
}

BOOL CCOMMDlg::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::Create(IDD, pParentWnd);
}

void CCOMMDlg::OnSetfocusEditManulSend() 
{
	// TODO: Add your control notification handler code here
		CString help;
	    GetDlgItemText(IDC_EDIT_MANUL_SEND,help);
    	if(help == "为空默认发送测试脚本命令");//SetDlgItemText(IDC_EDIT_MANUL_SEND,"");	
}


void CCOMMDlg::OnKillfocusEditManulSend() 
{
	// TODO: Add your control notification handler code here
/*		CString help;
	    GetDlgItemText(IDC_EDIT_MANUL_SEND,help);
    	if(help == "为空默认发送测试脚本命令")
			SetDlgItemText(IDC_EDIT_MANUL_SEND,"");	;//	SetDlgItemText(IDC_EDIT_MANUL_SEND,"为空默认发送测试脚本命令");
*/
  }

void CCOMMDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	/*
	CWnd *pPicCtrl = GetDlgItem(IDC_EDIT_MANUL_SEND);
	CRect rc;
	pPicCtrl->GetWindowRect(&rc);
	pPicCtrl->ClientToScreen(&rc);
	
	if(rc.PtInRect(point))
	{
		CString help;
		GetDlgItemText(IDC_BTN_MANUAL,help);//IDC_EDIT_MANUL_SEND
		MessageBox("dd");
		if(help == "")
		{
			SetDlgItemText(IDC_EDIT_MANUL_SEND,"默认发送测试脚本命令");
		}
	}*/
	
	CDialog::OnMouseMove(nFlags, point);
}

bool CCOMMDlg::setSystemTime()
{
//	MYSQL_RES *result;
//	MYSQL_ROW row;
	CString sql;
	sql.Format("select now(); ");
	CString systemTime;
//	if(mysql_real_query(&mysql,sql,(UINT)strlen(sql))!=0)
//	{ 
//		return false;
//	}
//	if(!(result=mysql_use_result(&mysql)))
//	{ 
//		return false;
//	}
//	while(row=mysql_fetch_row(result))  
//	{
//		systemTime.Format("%s",row[0]);
//	}

	//set local time reference to database time
	COleDateTime tm;
	SYSTEMTIME st;
	tm.ParseDateTime(systemTime);//"2007-11-24 8:00:00"

	tm.GetAsSystemTime(st);
	SetLocalTime(&st);

	return true;
}

void CCOMMDlg::BasicItemInfor()
{
	boardItem1.AddItem("zhubanhao",m_zhubanhao1);
	boardItem1.AddItem("zujianhao",m_zujian);
	boardItem1.AddItem("xianbie",m_laxian);
	boardItem1.AddItem("ceshiwei",m_ceshigong);
	boardItem1.AddItem("gongdanhao",m_gongdan);

	boardItem2.AddItem("zhubanhao",m_zhubanhao2);
	boardItem2.AddItem("zujianhao",m_zujian);
	boardItem2.AddItem("xianbie",m_laxian);
	boardItem2.AddItem("ceshiwei",m_ceshigong);
	boardItem2.AddItem("gongdanhao",m_gongdan);
}

void CCOMMDlg::OnChangeEditReceive2() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	
}

void CCOMMDlg::OnChangeEditReceive() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	
}

void CCOMMDlg::OnStaticFile() 
{
	// TODO: Add your control notification handler code here
	
}

void CCOMMDlg::OnChangeEdtBan1() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	
}

void CCOMMDlg::OnChangeEdtBan2() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	
}

void CCOMMDlg::OnChangeEDITtest() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	
}

void CCOMMDlg::OnButtonPowerSend() 
{
	// TODO: Add your control notification handler code here
	//CString content;
	//content = "0c3301550163001180fbf72210";
	//SendData(content);//发送数据给待测试板
}

void CCOMMDlg::OnButtonPowerSend2() 
{
	// TODO: Add your control notification handler code here
	//CString content;
	//content = "0c3301550163001100fbf72210";
	//SendData(content);//发送数据给待测试板
}


void CCOMMDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	// TODO: 在此处添加消息处理程序代码
	if(nType==SIZE_RESTORED||nType==SIZE_MAXIMIZED)
	{
		resize();
	}
}
void CCOMMDlg::resize()
{
	float fsp[2];
	POINT Newp; //获取现在对话框的大小
	CRect recta;    
	GetClientRect(&recta);     //取客户区大小  
	Newp.x=recta.right-recta.left;
	Newp.y=recta.bottom-recta.top;
	fsp[0]=(float)Newp.x/Old.x;
	fsp[1]=(float)Newp.y/Old.y;
	CRect Rect;
	int woc;
	CPoint OldTLPoint,TLPoint; //左上角
	CPoint OldBRPoint,BRPoint; //右下角
	HWND  hwndChild=::GetWindow(m_hWnd,GW_CHILD);  //列出所有控件  
	while(hwndChild)    
	{    
		woc=::GetDlgCtrlID(hwndChild);//取得ID
		GetDlgItem(woc)->GetWindowRect(Rect);  
		ScreenToClient(Rect);  
		OldTLPoint = Rect.TopLeft();  
		TLPoint.x = long(OldTLPoint.x*fsp[0]);  
		TLPoint.y = long(OldTLPoint.y*fsp[1]);  
		OldBRPoint = Rect.BottomRight();  
		BRPoint.x = long(OldBRPoint.x *fsp[0]);  
		BRPoint.y = long(OldBRPoint.y *fsp[1]);  
		Rect.SetRect(TLPoint,BRPoint);  
		GetDlgItem(woc)->MoveWindow(Rect,TRUE);
		hwndChild=::GetWindow(hwndChild, GW_HWNDNEXT);    
	}
	Old=Newp;

}

void CCOMMDlg::OnEnChangeEditSn1()
{
	// TODO:  如果该控件是 RICHEDIT 控件，它将不
	// 发送此通知，除非重写 CDialog::OnInitDialog()
	// 函数并调用 CRichEditCtrl().SetEventMask()，
	// 同时将 ENM_CHANGE 标志“或”运算到掩码中。

	// TODO:  在此添加控件通知处理程序代码
	CString strGetData, strSnLength;
	GetDlgItemText(IDC_EDIT_SN1, strGetData);
	GetDlgItemText(IDC_EDIT_SN_LENGTH, strSnLength);//获取流水号长度
	intSnLength = _ttoi(strSnLength);
	if (SnReadOkFlag == false)
	{
		if ((intSnLength == strGetData.GetLength()))
		{
			SnReadOkFlag = true;
			sprintf(LotSN, "%s", strGetData);
			if (m_checkBoard2.GetCheck())GetDlgItem(IDC_EDIT_SN2)->SetFocus();
		}
	}
}
void CCOMMDlg::OnEnChangeEditSn2()
{
	// TODO:  如果该控件是 RICHEDIT 控件，它将不
	// 发送此通知，除非重写 CDialog::OnInitDialog()
	// 函数并调用 CRichEditCtrl().SetEventMask()，
	// 同时将 ENM_CHANGE 标志“或”运算到掩码中。

	// TODO:  在此添加控件通知处理程序代码
	CString strGetData, strSnLength;
	GetDlgItemText(IDC_EDIT_SN2, strGetData);
	GetDlgItemText(IDC_EDIT_SN_LENGTH, strSnLength);//获取流水号长度
	intSnLength = _ttoi(strSnLength);
	if (SnReadOkFlag2 == false)
	{
		if (intSnLength == strGetData.GetLength())
		{
			SnReadOkFlag2 = true;
			sprintf(LotSN2, "%s", strGetData);
			if (m_checkBoard2.GetCheck())
			GetDlgItem(IDC_EDIT_SN1)->SetFocus();
		}

	}
}

////////////////////////////////////////////mes交互和网口烧录测试（add by dingyi）//////////////////////////////////

void CCOMMDlg::OnClickedButtonBurn()
{
	// TODO: 在此添加控件通知处理程序代码

	CBurnMAC Burn;
	Burn.DoModal();
//	WriteConfigData();

}
void CCOMMDlg::selectmode()
{
	if (0 == m_checkBoard2.GetCheck()) //单拼板测试
	{
		booldanban = true;
		//Sleep(10);
	}
	else
	{
		booldanban = false;
	}
}
CString CCOMMDlg::ADCGetResourceName()
{
	char charBuffer[MAX_PATH] = "DefaultResourceName";

	CString cstrResourceName;
	DWORD dwNameLen;
	dwNameLen = MAX_PATH;
	TCHAR ComputerName[MAX_PATH];
	if (GetComputerName(ComputerName, &dwNameLen))
	{
		cstrResourceName = ComputerName;
	}
	else
	{
		cstrResourceName = charBuffer;
	}

	return cstrResourceName;
	//CString strTest;
	//strTest.Format(_T("A4008956N"));
	//return strTest;
}
#ifdef USBSCAN
BOOL CCOMMDlg::ADCCheckLotSN(char* PostCode, char* LotSN, char* FieldName ,char* UserParameterA)//LotSN就是流水号，FieldName为SN，Mac在MES中对应的字段名，PostCode只能为“DIPWIRTE”,UserParameterA为客户SN和MAC的值
{

	char * codefile;
	char computername[100];
	memset(computername,0,100);
	sprintf(computername,"%s",ADCGetResourceName());
	codefile = m_WebService.ADCCheckLotSN(PostCode, LotSN, FieldName,OrderID, TestDevice,WorkcenterName,computername ,UserName,UserParameterA);
	//	codefile = m_WebService.ADCCheckLotSN(DIPWIRTE, 1010093538-00003, SN,MAC，201002824500, "DIP 写号",1A,QVLFEB09MBEPKGK , 1001572，123456789012345678901234,AA:BB:CC:DD:EF);
	if (strcmp(codefile, "error") != 0)
	{
		//AfxMessageBox(codefile);
		parserADCCheckorSubmitXML(codefile);
		delete[] codefile;//webservice new,使用完毕后要清理内存
		return true;
	}
	return false;
}
BOOL CCOMMDlg::ADCGetInterfaceParameter(char* PostCode, char* LotSN, char* FieldName)
{
	//CDApp  *papp = (CDApp*)AfxGetApp();                   // ***** 生成指向运用程序类的指针*****
	char * codefile;
	char computername[100];
	memset(computername,0,100);
	sprintf(computername,"%s",ADCGetResourceName());
	codefile = m_WebService.ADCGetInterfaceParameter(PostCode, LotSN, FieldName, OrderID, TestDevice, WorkcenterName,computername, UserName);
	//CString strTest;
	//strTest.Format(_T("PostCode=%s LotSN=%s FieldName=%s OrderID=%s\r\nTestDevice=%s WorkcenterName=%s computername=%s UserName=%s codefile=%s"),
	//	PostCode,LotSN,FieldName,OrderID,TestDevice,WorkcenterName,computername,UserName,codefile);
	//MessageBox(strTest);
	if (strcmp(codefile, "error") != 0)
	{
		parserADCGetInterfaceParameterXML(PostCode, codefile);
		delete[] codefile;//webservice new,使用完毕后要清理内存
		return true;
	}
	return false;
}
BOOL CCOMMDlg::ADCSubmitTestData(char* PostCode, char* LotSN, char* FieldName,int MacInput)
{
	//CDApp  *papp = (CDApp*)AfxGetApp();                   // ***** 生成指向运用程序类的指针*****
	char * codefile;
	GenTestDate(MacInput);//生成需要测试数据和需要插入数据库中的数据
	CMarkup xml;
	xml.Load(_T("./mes_data/mestestdata.xml"));
	MCD_STR strXML = xml.GetDoc();
	char strTestData[1024];
	memset(strTestData,0,1024);
	sprintf(strTestData,"%s",strXML);
	char computername[100];
	memset(computername,0,100);
	sprintf(computername,"%s",ADCGetResourceName());
	codefile = m_WebService.ADCSubmitTestData(PostCode, LotSN, FieldName, OrderID, TestDevice, WorkcenterName, computername, UserName,strTestData);
	//delete[] strTestData;//使用完毕后要清理内存

	if (strcmp(codefile, "error") != 0)
	{
		parserADCCheckorSubmitXML(codefile);
		delete[] codefile;//webservice new,使用完毕后要清理内存
		return true;
	}
	return false;
}
void CCOMMDlg::parserADCCheckorSubmitXML(char* parserxml)
{
	CMarkup xml;
	mesCheckorSubmitMap.clear();////先清理再使用map，以免重复使用时上一次的数据没清掉
	if (!xml.SetDoc((CString)parserxml))//setdoc返回0说明xml格式无效
	{
		CString cstrMesError;
		cstrMesError.Format(_T("[xml格式无效]调用parserADCCheckorSubmitXML时\n[MES服务器]%s"), parserxml);
		AfxMessageBox(cstrMesError);
		return;
	}
	xml.Save(_T("./mes_data/mesADCCheckLotSNorADCSubmitTestData.xml"));
	xml.FindElem(); // root DBSET element
	xml.IntoElem(); // inside DBSET
	while (xml.FindElem(_T("RESULT")))
	{
		xml.IntoElem();//inside RESULT
		CString strName("") ;
		CString strData ("");
		while (xml.FindElem())
		{
			strName = xml.GetTagName();
			strData = xml.GetData();
			mesCheckorSubmitMap.insert(map<CString, CString>::value_type(strName, strData));
		}
	}
	while (xml.FindElem(_T("RECORD")))
	{
		xml.IntoElem();//inside RECORD
		CString strName("") ;
		CString strData ("");
		while (xml.FindElem())
		{
			strName = xml.GetTagName();
			strData = xml.GetData();
			mesCheckorSubmitMap.insert(map<CString, CString>::value_type(strName, strData));
		}
	}
	xml.OutOfElem();
}
void CCOMMDlg::parserADCGetInterfaceParameterXML(char* PostCode, char* parserxml)
{
	CMarkup xml;
	if (!xml.SetDoc((CString)parserxml))//setdoc返回0说明xml格式无效
	{
		CString cstrMesError;
		cstrMesError.Format(_T("[xml格式无效]调用parserADCGetInterfaceParameterXML时\n[MES服务器]%s"), parserxml);
		AfxMessageBox(cstrMesError);
		return;
	}
	xml.Save(_T("./mes_data/mesADCGetInterfaceParameter.xml"));
	mesDataMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉
	mesSettingMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉
	mesGetDataMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉
	mesGetWordMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉
	xml.FindElem(); // root DBSET element
	xml.IntoElem(); // inside DBSET
	while (xml.FindElem(_T("RESULT")))
	{
		xml.IntoElem();
		CString strName("");
		CString strData ("");
		if (strcmp("FieldRule", PostCode) == 0)
		{
			std::vector<CString> resultvec;
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				resultvec.clear();
				resultvec.push_back(strData);
				mesSettingMap.insert(map<CString, vector<CString> >::value_type(strName, resultvec));
			}
		}
		else if (strcmp("FieldData", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesDataMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("GETDATE", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesGetTimeMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("FieldSet", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesGetDataMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("FieldWord", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesGetWordMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}

		xml.OutOfElem();
	}
	while (xml.FindElem(_T("RECORD")))
	{
		xml.IntoElem();
		CString strName("");
		CString strData ("");

		if (strcmp("FieldRule", PostCode) == 0)
		{
			std::vector<CString> recordvec;
			while (xml.FindElem())
			{
				if (xml.GetTagName().Compare(_T("FieldName")) == 0)
				{
					strName = xml.GetData();
				}
				else
				{
					strData = xml.GetData();
					recordvec.push_back(strData);
				}
			}
			mesSettingMap.insert(map<CString, vector<CString> >::value_type(strName, recordvec));
			recordvec.clear();
		}
		else if (strcmp("FieldData", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesDataMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("GETDATE", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesGetTimeMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("FieldSet", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesGetDataMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("FieldWord", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesGetWordMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}

		xml.OutOfElem();
	}
}
#endif
BOOL CCOMMDlg::ADCCheckLotSN(char* PostCode, char* LotSN, char* FieldName, char* UserParameterA, int Board_No)//LotSN就是流水号，FieldName为SN，Mac在MES中对应的字段名，PostCode只能为“DIPWIRTE”,UserParameterA为客户SN和MAC的值
{

	char * codefile;
	char computername[100];
	CString strData;
	memset(computername, 0, 100);
	sprintf(computername, "%s", ADCGetResourceName());
	GetDlgItemText(IDC_EDT_GONGDAN, strData);
	sprintf(OrderID, "%s", strData);
	GetDlgItemText(IDC_EDT_LAXIAN, strData);
	sprintf(WorkcenterName, "%s", strData);
	GetDlgItemText(IDC_EDIT_JNUMBER, strData);
	sprintf(UserName, "%s", strData);
	codefile = m_WebService.ADCCheckLotSN(PostCode, LotSN, FieldName, OrderID, TestDevice, WorkcenterName, computername, UserName, UserParameterA);
	//	codefile = m_WebService.ADCCheckLotSN(DIPWIRTE, 1010093538-00003, SN,MAC，201002824500, "DIP 写号",1A,QVLFEB09MBEPKGK , 1001572，123456789012345678901234,AA:BB:CC:DD:EF);
	if (strcmp(codefile, "error") != 0)
	{
		//AfxMessageBox(codefile);
		parserADCCheckorSubmitXML(codefile, Board_No);
		delete[] codefile;//webservice new,使用完毕后要清理内存
		return true;
	}
	return false;
}
BOOL CCOMMDlg::ADCGetInterfaceParameter(char* PostCode, char* LotSN, char* FieldName, int Board_No)
{
	//CDApp  *papp = (CDApp*)AfxGetApp();                   // ***** 生成指向运用程序类的指针*****
	char * codefile;
	char computername[100];
	memset(computername, 0, 100);
	sprintf(computername, "%s", ADCGetResourceName());
	codefile = m_WebService.ADCGetInterfaceParameter(PostCode, LotSN, FieldName, OrderID, TestDevice, WorkcenterName, computername, UserName);
	//CString strTest;
	//strTest.Format(_T("PostCode=%s LotSN=%s FieldName=%s OrderID=%s\r\nTestDevice=%s WorkcenterName=%s computername=%s UserName=%s codefile=%s"),
	//	PostCode,LotSN,FieldName,OrderID,TestDevice,WorkcenterName,computername,UserName,codefile);
	//MessageBox(strTest);
	if (strcmp(codefile, "error") != 0)
	{
		parserADCGetInterfaceParameterXML(PostCode, codefile, Board_No);
		delete[] codefile;//webservice new,使用完毕后要清理内存
		return true;
	}
	return false;
}
BOOL CCOMMDlg::ADCSubmitTestData(char* PostCode, char* LotSN, char* FieldName, int MacInput, CString TestResult, CString TestValue, int Board_No)
{
	//CDApp  *papp = (CDApp*)AfxGetApp();                   // ***** 生成指向运用程序类的指针*****
	char * codefile;
	GenTestDate(MacInput, TestResult, TestValue, Board_No);//生成需要测试数据和需要插入数据库中的数据
	CMarkup xml;
	if (1 == Board_No)
	{
		xml.Load(_T("./mes_data/mestestdata.xml"));
	}
	else
	{
		xml.Load(_T("./mes_data/mestestdata2.xml"));
	}
	MCD_STR strXML = xml.GetDoc();
	char strTestData[1024];
	memset(strTestData, 0, 1024);
	sprintf(strTestData, "%s", strXML);
	char computername[100];
	memset(computername, 0, 100);
	sprintf(computername, "%s", ADCGetResourceName());
	CString strData;
	GetDlgItemText(IDC_EDT_GONGDAN, strData);
	//sprintf(OrderID, "%s", "203000257810");
	sprintf(OrderID, "%s", strData);
	GetDlgItemText(IDC_EDT_LAXIAN, strData);
	sprintf(WorkcenterName, "%s", strData);
	GetDlgItemText(IDC_EDIT_JNUMBER, strData);
	sprintf(UserName, "%s", strData);
	codefile = m_WebService.ADCSubmitTestData(PostCode, LotSN, FieldName, OrderID, TestDevice, WorkcenterName, computername, UserName, strTestData);
	//delete[] strTestData;//使用完毕后要清理内存

	if (strcmp(codefile, "error") != 0)
	{
		parserADCCheckorSubmitXML(codefile, Board_No);
		delete[] codefile;//webservice new,使用完毕后要清理内存
		return true;
	}
	return false;
}
void CCOMMDlg::parserADCCheckorSubmitXML(char* parserxml, int Board_No)
{
	CMarkup xml;
	mesCheckorSubmitMap.clear();////先清理再使用map，以免重复使用时上一次的数据没清掉
	if (!xml.SetDoc((CString)parserxml))//setdoc返回0说明xml格式无效
	{
		CString cstrMesError;
		cstrMesError.Format(_T("[xml格式无效]调用parserADCCheckorSubmitXML时\n[MES服务器]%s"), parserxml);
		AfxMessageBox(cstrMesError);
		return;
	}
	if (1 == Board_No)
	{
		xml.Save(_T("./mes_data/mesADCCheckLotSNorADCSubmitTestData.xml"));
	}
	else
	{
		xml.Save(_T("./mes_data/mesADCCheckLotSNorADCSubmitTestData2.xml"));
	}
	xml.FindElem(); // root DBSET element
	xml.IntoElem(); // inside DBSET
	while (xml.FindElem(_T("RESULT")))
	{
		xml.IntoElem();//inside RESULT
		CString strName("");
		CString strData("");
		while (xml.FindElem())
		{
			strName = xml.GetTagName();
			strData = xml.GetData();
			mesCheckorSubmitMap.insert(map<CString, CString>::value_type(strName, strData));
		}
	}
	while (xml.FindElem(_T("RECORD")))
	{
		xml.IntoElem();//inside RECORD
		CString strName("");
		CString strData("");
		while (xml.FindElem())
		{
			strName = xml.GetTagName();
			strData = xml.GetData();
			mesCheckorSubmitMap.insert(map<CString, CString>::value_type(strName, strData));
		}
	}
	xml.OutOfElem();
}
void CCOMMDlg::parserADCGetInterfaceParameterXML(char* PostCode, char* parserxml, int Board_No)
{
	CMarkup xml;
	if (!xml.SetDoc((CString)parserxml))//setdoc返回0说明xml格式无效
	{
		CString cstrMesError;
		cstrMesError.Format(_T("[xml格式无效]调用parserADCGetInterfaceParameterXML时\n[MES服务器]%s"), parserxml);
		AfxMessageBox(cstrMesError);
		return;
	}
	if (1 == Board_No)
	{
		xml.Save(_T("./mes_data/mesADCGetInterfaceParameter.xml"));
	}
	else
	{
		xml.Save(_T("./mes_data/mesADCGetInterfaceParameter2.xml"));
	}
	mesDataMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉
	mesSettingMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉
	mesGetDataMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉
	mesGetWordMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉
	xml.FindElem(); // root DBSET element
	xml.IntoElem(); // inside DBSET
	while (xml.FindElem(_T("RESULT")))
	{
		xml.IntoElem();
		CString strName("");
		CString strData("");
		if (strcmp("FieldRule", PostCode) == 0)
		{
			std::vector<CString> resultvec;
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				resultvec.clear();
				resultvec.push_back(strData);
				mesSettingMap.insert(map<CString, vector<CString> >::value_type(strName, resultvec));
			}
		}
		else if (strcmp("DIPWRITE", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesDataMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("FieldData", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesDataMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("GETDATE", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesGetTimeMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("FieldSet", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesGetDataMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("FieldWord", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesGetWordMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}

		xml.OutOfElem();
	}
	while (xml.FindElem(_T("RECORD")))
	{
		xml.IntoElem();
		CString strName("");
		CString strData("");

		if (strcmp("FieldRule", PostCode) == 0)
		{
			std::vector<CString> recordvec;
			while (xml.FindElem())
			{
				if (xml.GetTagName().Compare(_T("FieldName")) == 0)
				{
					strName = xml.GetData();
				}
				else
				{
					strData = xml.GetData();
					recordvec.push_back(strData);
				}
			}
			mesSettingMap.insert(map<CString, vector<CString> >::value_type(strName, recordvec));
			recordvec.clear();
		}
		else if (strcmp("FieldData", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesDataMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("DIPWRITE", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesDataMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("GETDATE", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesGetTimeMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("FieldSet", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesGetDataMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}
		else if (strcmp("FieldWord", PostCode) == 0)
		{
			while (xml.FindElem())
			{
				strName = xml.GetTagName();
				strData = xml.GetData();
				mesGetWordMap.insert(map<CString, CString>::value_type(strName, strData));
			}
		}

		xml.OutOfElem();
	}
}


BOOL CCOMMDlg::GenTestDate(int MacInput, CString TestResult, CString TestValue, int Board_No)
{
	CMarkup xml;
	xml.AddElem(_T("TestData"));
	xml.IntoElem();
	multiMapTestData.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉
							 //CString timetmp = getServerTime();
	CString timetmp;
	//if (1 == Board_No)
	//{
	//	ADCGetInterfaceParameter("GETDATE", LotSN, "SN", Board_No);
	//}
	//else
	//{
	//	ADCGetInterfaceParameter("GETDATE", LotSN2, "SN", Board_No);
	//}
	//timetmp = mesGetTimeMap[_T("DATE")];

	char test[100];

	vectorTestData.clear();
	memset(test, 0, 100);
	if (1 == Board_No)
	{
		if (-1 != TestResult.Find(_T("FAIL")) || -1 != strSubResult.Find(_T("NG")))
		{
			TestResult = _T("FAIL");
		}
		else
		{
			TestResult = _T("PASS");
		}
	}
	else
	{
		if (-1 != TestResult.Find(_T("FAIL")) || -1 != strSubResult1.Find(_T("NG")))
		{
			TestResult = _T("FAIL");
		}
		else
		{
			TestResult = _T("PASS");
		}
	}

	sprintf(test, "%s", TestResult);
	vectorTestData.push_back(make_pair<string, string>(charMesTestResult, test));
	vectorTestData.push_back(make_pair<string, string>(charMesTestItem, "MotherboardTest"));
	memset(test, 0, 100);
	sprintf(test, "%s", timetmp);
	vectorTestData.push_back(make_pair<string, string>(charMesTestTime, test));
	memset(test, 0, 100);
	sprintf(test, "%s", TestValue);
	vectorTestData.push_back(make_pair<string, string>(charMesTestValue, test));
	multiMapTestData.insert(pair<string, vector<pair<string, string> > >(charMesData, vectorTestData));
	vectorTestData.clear();
	if (MacInput == 0)
	{
		memset(test, 0, 100);
		if (1 == Board_No)
		{
			if (ISdeviceSN)
			{
				CString IsATV = _T("1");
				sprintf(test, "%s", IsATV);
			}
			else
			{
				CString IsATV = _T("0");
				sprintf(test, "%s", IsATV);
			}
			vectorTestData.push_back(make_pair<string, string>(cstrATV, test));
			memset(test, 0, 100);
			if (ISdeviceSN)
			{
				sprintf(test, "%s", DEVICESN);
			}
			else
			{
				DEVICESN = _T("");
				sprintf(test, "%s", DEVICESN);
			}

			sprintf(test, "%s", strSubResult);
			vectorTestData.push_back(make_pair<string, string>(charMesWriteResult, test));
			memset(test, 0, 100);
		}
		else
		{
			if (ISdeviceSN1)
			{
				CString IsATV =_T("1");
				sprintf(test, "%s", IsATV);
			}
			else
			{
				CString IsATV =_T("0");
				sprintf(test, "%s", IsATV);
			}
			vectorTestData.push_back(make_pair<string, string>(cstrATV, test));
			memset(test, 0, 100);
			if (ISdeviceSN1)
			{
				sprintf(test, "%s", DEVICESN1);
			}
			else
			{
				DEVICESN1 = _T("");
				sprintf(test, "%s", DEVICESN1);
			}
			sprintf(test, "%s", strSubResult1);
			vectorTestData.push_back(make_pair<string, string>(charMesWriteResult, test));
			memset(test, 0, 100);
		}
		vectorTestData.push_back(make_pair<string, string>(charMesWriteData, test));
		multiMapTestData.insert(pair<string, vector<pair<string, string> > >(charMesWrite, vectorTestData));
		vectorTestData.clear();
	}
	if (MacInput == 1)
	{
		memset(test, 0, 100);
		if (_T("MAC/CustomerSN") == strWriteMeg)
		{
			sprintf(test, "%s=%s,%s=%s", cstrMesCusSNEth, CusSNth, cstrMesMacEth, MacEth);//cstrMesMacEth为要写进MES的MAC字段名，MacEth为MAC地址,CusSNth为客户SN
		}
		else
		{
			sprintf(test, "%s=%s", cstrMesMacEth, MacEth);
		}
		vectorTestData.push_back(make_pair<string, string>(charMesWriteData, test));
		multiMapTestData.insert(pair<string, vector<pair<string, string> > >(charMesWrite, vectorTestData));
		vectorTestData.clear();
	}
	if (MacInput == 2)
	{
		memset(test, 0, 100);
		sprintf(test, "%s=%s,%s=%s", cstrMesMacWIFI, MacEth, cstrMesEMMCId, EmmcId);
		vectorTestData.push_back(make_pair<string, string>(charMesWriteData, test));
		multiMapTestData.insert(pair<string, vector<pair<string, string> > >(charMesWrite, vectorTestData));
		vectorTestData.clear();
	}
	if (MacInput == 3)
	{
		memset(test, 0, 100);
		sprintf(test, "%s=%s,", cstrMesdevicekey, DeviceKey);
		vectorTestData.push_back(make_pair<string, string>(charMesWriteData, test));
		multiMapTestData.insert(pair<string, vector<pair<string, string> > >(charMesWrite, vectorTestData));
		vectorTestData.clear();
	}
	//if (MacInput == 4)
	//{
	//	memset(test, 0, 100);
	//	sprintf(test, "%s=%s,", cstrMesResult, cstrBurnResult);
	//	vectorTestData.push_back(make_pair<string, string>(charMesWriteData, test));
	//	multiMapTestData.insert(pair<string, vector<pair<string, string> > >(charMesWrite, vectorTestData));
	//	vectorTestData.clear();
	//}
	multimap<string, vector<pair<string, string> > >::iterator multitr;
	vector<pair<string, string> >::iterator intertr;
	for (multitr = multiMapTestData.begin(); multitr != multiMapTestData.end(); multitr++)
	{
		xml.AddElem((CString)(multitr->first).c_str());
		xml.IntoElem();
		for (intertr = multitr->second.begin(); intertr != multitr->second.end(); intertr++)
		{
			xml.AddElem((CString)(intertr->first).c_str(), (CString)(intertr->second).c_str());
		}
		xml.OutOfElem();
	}
	if (1 == Board_No)
	{
		xml.Save(_T("./mes_data/mestestdata.xml"));
	}
	else
	{
		xml.Save(_T("./mes_data/mestestdata2.xml"));
	}
	return TRUE;
}


//界面元件函数

void CCOMMDlg::ShowMessage(UINT iColor, CString cstrMessage, UINT idelay)
{
	if(BLACK == iColor)
		ControlID_Flag = BLACK;
	else if(RED == iColor)
		ControlID_Flag = RED;
	else if(BLUE == iColor)
		ControlID_Flag = BLUE;
	else if(GREEN == iColor)
		ControlID_Flag = GREEN;
	m_psdinfo1.SetWindowText(cstrMessage);
	//UpdateData(false); 
	Sleep(idelay);
}
void CCOMMDlg::ShowMessage1(UINT iColor, CString cstrMessage, UINT idelay)
{
	if(BLACK == iColor)
		ControlID_Flag = BLACK;
	else if(RED == iColor)
		ControlID_Flag = RED;
	else if(BLUE == iColor)
		ControlID_Flag = BLUE;
	else if(GREEN == iColor)
		ControlID_Flag = GREEN;
	m_psdinfo.SetWindowText(cstrMessage);
//	UpdateData(false); 
	Sleep(idelay);
}
void CCOMMDlg::ShowResult(UINT iColor, CString cstrMessage, UINT idelay)
{
	if (BLACK == iColor)
		ControlID_Flag = BLACK;
	else if (RED == iColor)
		ControlID_Flag = RED;
	else if (BLUE == iColor)
		ControlID_Flag = BLUE;
	else if (GREEN == iColor)
		ControlID_Flag = GREEN;
	m_ban1=cstrMessage;
	UpdateData(false);
	Sleep(idelay);
}
void CCOMMDlg::ShowResult1(UINT iColor, CString cstrMessage, UINT idelay)
{
	if (BLACK == iColor)
		ControlID_Flag = BLACK;
	else if (RED == iColor)
		ControlID_Flag = RED;
	else if (BLUE == iColor)
		ControlID_Flag = BLUE;
	else if (GREEN == iColor)
		ControlID_Flag = GREEN;
	m_ban2 = cstrMessage;
	UpdateData(false);
	Sleep(idelay);
}
void CCOMMDlg::WriteLogMessage(int logNum,CString strMessage)
{
	CString strLogName("");
	strLogName.Format(_T("步骤%d"),logNum);
	::WritePrivateProfileString(CONFIGMEG,strLogName,strMessage,m_strConfigFile);
}

void CCOMMDlg::WriteLogMessage01(int logNum,CString strMessage)
{
	CString strLogName("");
	strLogName.Format(_T("步骤0%d"),logNum);
	::WritePrivateProfileString(CONFIGMEG,strLogName,strMessage,m_strConfigFile);
}
void CCOMMDlg::WriteLogMessage14(int logNum, CString strMessage)
{
	CString strLogName("");
	strLogName.Format(_T("步骤%d"), logNum);
	::WritePrivateProfileString(CONFIGMEG, strLogName, strMessage, m_strConfigFile14);
}
#ifdef USBSCAN
void CCOMMDlg::OnBnClickedCheckCusSN()
{
	// TODO: 在此添加控件通知处理程序代码
	CString strConfigData("");
	if (BST_UNCHECKED == IsDlgButtonChecked(IDC_CHECK_CusSN))
	{
		SetDlgItemText(IDC_EDIT_CusSN_DATA, _T(""));
		GetDlgItem(IDC_EDIT_CusSN_DATA)->EnableWindow(false);
	}
	else
	{
		::GetPrivateProfileString(CONFIGMEG, _T("CusSNDataLen"), _T(""), strConfigData.GetBuffer(5), 5, m_strConfigFile);
		SetDlgItemText(IDC_EDIT_CusSN_DATA, strConfigData);
		intCusSNLen = _ttoi(strConfigData);
		GetDlgItem(IDC_EDIT_CusSN_DATA)->EnableWindow(true);
	}
}
void CCOMMDlg::OnBnClickedCheckMac()
{
	// TODO: 在此添加控件通知处理程序代码
	CString strConfigData("");
	if (BST_UNCHECKED == IsDlgButtonChecked(IDC_CHECK_MAC))
	{
		SetDlgItemText(IDC_EDIT_MAC_DATA, _T(""));
		//GetDlgItem(IDC_EDIT_MAINKEY)->EnableWindow(false);
		GetDlgItem(IDC_EDIT_MAC_DATA)->EnableWindow(false);
	}
	else
	{
		::GetPrivateProfileString(CONFIGMEG, _T("MACDataLen"), _T(""), strConfigData.GetBuffer(5), 5, m_strConfigFile);
		SetDlgItemText(IDC_EDIT_MAC_DATA, strConfigData);
		intMACLen = _ttoi(strConfigData);
		//GetDlgItem(IDC_EDIT_MAINKEY)->EnableWindow(true);
		GetDlgItem(IDC_EDIT_MAC_DATA)->EnableWindow(true);
	}
}
void CCOMMDlg::OnBnClickedCheckSn()
{
	// TODO: 在此添加控件通知处理程序代码
	CString strConfigData("");
	if (BST_UNCHECKED == IsDlgButtonChecked(IDC_CHECK_SN))
	{
		SetDlgItemText(IDC_EDIT_SN_DATA, _T(""));
		GetDlgItem(IDC_EDIT_SN_DATA)->EnableWindow(false);
	}
	else
	{
		::GetPrivateProfileString(CONFIGMEG, _T("SNDataLen"), _T(""), strConfigData.GetBuffer(5), 5, m_strConfigFile);
		SetDlgItemText(IDC_EDIT_SN_DATA, strConfigData);
		intSNLen = _ttoi(strConfigData);
		GetDlgItem(IDC_EDIT_SN_DATA)->EnableWindow(true);
	}
}
#endif

//数据处理函数
#ifdef USBSCAN
BOOL CCOMMDlg::GenTestDate(int MacInput)
{
	CMarkup xml;
	xml.AddElem(_T("TestData"));
	xml.IntoElem();
	multiMapTestData.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉
	//CString timetmp = getServerTime();
	CString timetmp;
	ADCGetInterfaceParameter("GETDATE",LotSN,FieldName);
	timetmp=mesGetTimeMap[_T("DATE")];

	char test[100];
	memset(test,0,100);
	sprintf(test,"%s",timetmp);

	vectorTestData.clear();
	vectorTestData.push_back(make_pair<string, string>(charMesTestResult, "PASS"));
	vectorTestData.push_back(make_pair<string, string>(charMesTestItem, "BurnMAC"));
	vectorTestData.push_back(make_pair<string, string>(charMesTestTime,test));
	vectorTestData.push_back(make_pair<string, string>(charMesTestValue, "default value"));
	multiMapTestData.insert(pair<string, vector<pair<string, string> > >(charMesData, vectorTestData));
	vectorTestData.clear();
	if(MacInput==1)
	{
		memset(test,0,100);
		if(_T("MAC/CustomerSN")==strWriteMeg)
		{
			sprintf(test,"%s=%s,%s=%s",cstrMesCusSNEth,CusSNth,cstrMesMacEth,MacEth);//cstrMesMacEth为要写进MES的MAC字段名，MacEth为MAC地址,CusSNth为客户SN
		}
		else
		{
			sprintf(test,"%s=%s",cstrMesMacEth,MacEth);
		}
		vectorTestData.push_back(make_pair<string, string>(charMesWriteData,test));
		multiMapTestData.insert(pair<string, vector<pair<string, string> > >(charMesWrite, vectorTestData));
		vectorTestData.clear();

	}
	if(MacInput==2)
	{
		memset(test,0,100);
		sprintf(test,"%s=%s,%s=%s",cstrMesMacWIFI,MacEth,cstrMesEMMCId,EmmcId);
		vectorTestData.push_back(make_pair<string, string>(charMesWriteData,test));
		multiMapTestData.insert(pair<string, vector<pair<string, string> > >(charMesWrite, vectorTestData));
		vectorTestData.clear();
	}
	if(MacInput==3)
	{
		memset(test,0,100);
		sprintf(test,"%s=%s,",cstrMesdevicekey,DeviceKey);
		vectorTestData.push_back(make_pair<string, string>(charMesWriteData,test));
		multiMapTestData.insert(pair<string, vector<pair<string, string> > >(charMesWrite, vectorTestData));
		vectorTestData.clear();
	}

	multimap<string, vector<pair<string, string> > >::iterator multitr;
	vector<pair<string, string> >::iterator intertr;
	for (multitr = multiMapTestData.begin(); multitr != multiMapTestData.end(); multitr++)
	{
		xml.AddElem((CString)(multitr->first).c_str());
		xml.IntoElem();
		for (intertr = multitr->second.begin(); intertr != multitr->second.end(); intertr++)
		{
			xml.AddElem((CString)(intertr->first).c_str(), (CString)(intertr->second).c_str());
		}
		xml.OutOfElem();
	}
	xml.Save(_T("./mes_data/mestestdata.xml"));
	return TRUE;
}

void CCOMMDlg::ScanData()
{
	CString strGetData(""), strShowMessage("");
	Sleep(100);
	GetDlgItemText(IDC_EDIT_INTO_MESSAGE, strGetData);
	if (strGetData.IsEmpty())
		return;
	ShowMessage(RED, "", 0);
	m_CutData += strGetData;
	for (int i = 0; i < 4; i++) {
		WriteLogMessage01(i, _T(""));
	}
	if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)) && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN)) && (BST_UNCHECKED == IsDlgButtonChecked(IDC_CHECK_CusSN)))
	{
		if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN)) && (boolSNRev == false))
		{
			SendDlgItemMessage(IDC_EDIT_INTO_MESSAGE, EM_LIMITTEXT, intSNLen, 0);

			if ((intSNLen == m_CutData.GetLength()))
			{
				strGetData = m_CutData;
				m_CutData = "";
			}
			else if ((intSNLen > m_CutData.GetLength()))
			{
				strShowMessage.Format(_T("NG\r\n流水号数据长度不够\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;
			}
			else
			{
				m_CutData = "";
				strShowMessage.Format(_T("NG\r\n请扫描流水号正确数据\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;
			}
			ShowMessage(BLUE, strGetData, 0);

			if ((intSNLen == strGetData.GetLength()) && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN)))
			{
				boolSNRev = true;

				sprintf(LotSN, "%s", strGetData);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				SendDlgItemMessage(IDC_EDIT_INTO_MESSAGE, EM_LIMITTEXT, intMACLen, 0);
				strShowMessage.Format(_T("扫描到流水号:%s,本地校验OK"), strGetData);
				WriteLogMessage01(0, strShowMessage);
				strShowMessage.Format("流水号已扫描,请扫描MAC");
				ShowMessage(BLUE, strShowMessage, 0);

				return;           //返回进入while循环，以便扫描mac值
			}
			else
			{
				BOOL boolSNRev = false;
				strShowMessage.Format(_T("NG\r\n请扫描流水号正确数据\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;

			}
		}
		if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)) && (boolSNRev = true))
		{

			if ((intMACLen == m_CutData.GetLength()))
			{
				strGetData = m_CutData;
				m_CutData = "";
			}
			else if ((intMACLen > m_CutData.GetLength()))
			{
				strShowMessage.Format(_T("NG\r\nMAC数据长度不够\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;
			}
			else
			{
				m_CutData = "";
				strShowMessage.Format(_T("NG\r\n请扫描正确MAC数据\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;
			}
			ShowMessage(BLUE, strGetData, 0);
			if (intMACLen == strGetData.GetLength() && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)))
			{
				boolMACRev = MACVerification(strGetData);
				if (boolMACRev)
				{
					//m_strMACData=strGetData;
					//SetDlgItemText(IDC_EDIT_INTO_MESSAGE,_T(""));
					strShowMessage.Format(_T("扫描到MAC:%s本地校验OK"), strGetData);
					WriteLogMessage01(1, strShowMessage);

					sprintf(FieldName, "MAC");
					sprintf(UserParameterA, "%s", strGetData);
					BOOL boolRev = ADCCheckLotSN("DIPWIRTE", LotSN, FieldName, UserParameterA);            //结果为TRUE或FALSE
					if (boolRev)                        //验证是否发送和反馈成功
					{
						strShowMessage.Format(_T("流水号,MAC 发送mes返回正确"), strGetData);
						WriteLogMessage01(2, strShowMessage);
					}
					else
					{
						strShowMessage.Format(_T("MES返回数据异常，请重新扫描流水号和MAC\r\n"));
						ShowMessage(RED, strShowMessage, 0);
						strShowMessage.Format(_T("流水号,MAC 发送mes反馈错误"), strGetData);
						WriteLogMessage01(3, strShowMessage);
						SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
						boolSNRev = false;
						boolMACRev = false;
						KillTimer(TIMER_GET_DATA);
						OnStopTimer();
						return;
					}

					CString strRev = mesCheckorSubmitMap[_T("ReturnResult")];//检查返回结果--CString 值为“1”或“0”如果为0
					int intRev = _ttoi(strRev);
					if (0 == intRev)
					{
						CString strRevMeg = mesCheckorSubmitMap[_T("ReturnMessage")];//检查返回结果如失败，这是一个CString的失败原因
						OnStopTimer();
						if (0)//(-1 !=strRevMeg.Find(strVerData.Mid(0,(strVerData.GetLength()/2))))
						{

						}
						else
						{
							boolCheckFail = true;
							boolCheckRev = false;
							strShowMessage.Format(_T("NG\r\n流水号与MAC MES校验NG,请重新扫描\r\n%s"), strRevMeg);
							ShowMessage(RED, strShowMessage, 0);
							SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
							boolScanDataOK = false;
							boolSNRev = false;
							boolMACRev = false;
							return;
						}
					}
					else
					{
						if (boolSNRev && boolMACRev && boolRev)
						{
							if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_BOARD2))
							{
								strShowMessage.Format("左板流水号与MAC MES校验OK，请扫描右板数据");
								GetDlgItem(IDC_EDIT_INTO_MESSAGE_R)->SetFocus();
							}
							else
							{
								strShowMessage.Format("流水号与MAC MES校验OK");
							}
							ShowMessage(BLUE, strShowMessage, 0);
							SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
							boolSNRev = false;
							boolMACRev = false;
							boolRev = false;
							boolScanDataOK = true;

							//  return;
						}
						else
						{
							strShowMessage.Format("流水号与MAC MES校验NG,请重新扫描");
							ShowMessage(RED, strShowMessage, 0);
							SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
							boolScanDataOK = false;
							boolSNRev = false;
							boolMACRev = false;
							return;
						}
						strLotSN = LotSN;
						//                GetMESData(LotSN);                                   //通过mes获取mac和客户SN以及主键对应的其他信息.
						CString cstritm0;
						cstritm0.Format(_T("%d"), number);
						m_list.InsertItem(0, cstritm0, 0);   //填入序号
						ADCGetInterfaceParameter("GETDATE", LotSN, FieldName);//获取当前时间
						m_list.SetItemText(0, 1, mesGetTimeMap[_T("DATE")]);   //填入时间
						mesGetTimeMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉,防止时间显示都一样

						m_list.SetItemText(0, 4, (CString)LotSN);   //填入流水号
						m_list.SetItemText(0, 3, (CString)UserParameterA);   //填入mac
						m_strMACData = UserParameterA;
						boolCheckFail = false;
						number++;
						return;
					}
				}
			}
		}
	}
	else if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN)) && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)) && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_CusSN)))
	{
		if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN)) && (boolSNRev == false))
		{
			SendDlgItemMessage(IDC_EDIT_INTO_MESSAGE, EM_LIMITTEXT, intSNLen, 0);

			if ((intSNLen == m_CutData.GetLength()))
			{
				strGetData = m_CutData;
				m_CutData = "";
			}
			else if ((intSNLen > m_CutData.GetLength()))
			{
				strShowMessage.Format(_T("NG\r\n流水号数据长度不够\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;
			}
			else
			{
				m_CutData = "";
				strShowMessage.Format(_T("NG\r\n请扫描流水号正确数据\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;
			}
			ShowMessage(BLUE, strGetData, 0);

			if ((intSNLen == strGetData.GetLength()) && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN)))
			{
				boolSNRev = true;

				sprintf(LotSN, "%s", strGetData);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				SendDlgItemMessage(IDC_EDIT_INTO_MESSAGE, EM_LIMITTEXT, intMACLen, 0);
				strShowMessage.Format(_T("扫描到流水号:%s,本地校验OK"), strGetData);
				WriteLogMessage01(00, strShowMessage);
				strShowMessage.Format("流水号已扫描,请扫描MAC");
				ShowMessage(BLUE, strShowMessage, 0);

				return;           //返回进入while循环，接下来扫描mac值
			}
			else
			{
				BOOL boolSNRev = false;
				strShowMessage.Format(_T("NG\r\n请扫描流水号正确数据\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;

			}
		}
		if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)) && (boolSNRev = true) && (boolMACRev == false))
		{

			if ((intMACLen == m_CutData.GetLength()))
			{
				strGetData = m_CutData;
				m_CutData = "";
			}
			else if ((intMACLen > m_CutData.GetLength()))
			{
				strShowMessage.Format(_T("NG\r\nMAC数据长度不够\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;
			}
			else
			{
				m_CutData = "";
				strShowMessage.Format(_T("NG\r\n请扫描正MAC确数据\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;
			}
			ShowMessage(BLUE, strGetData, 0);
			if (intMACLen == strGetData.GetLength() && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)))
			{
				boolMACRev = MACVerification(strGetData);
				if (boolMACRev)
				{
					//m_strMACData=strGetData;
					//SetDlgItemText(IDC_EDIT_INTO_MESSAGE,_T(""));
					boolMACRev = true;
					UserParameterA_MAC = strGetData;
					SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
					SendDlgItemMessage(IDC_EDIT_INTO_MESSAGE, EM_LIMITTEXT, intCusSNLen, 0);
					strShowMessage.Format(_T("扫描到MAC:%s,本地校验OK"), strGetData);
					WriteLogMessage01(01, strShowMessage);
					strShowMessage.Format("MAC已扫描,请扫描客户SN");
					ShowMessage(BLUE, strShowMessage, 0);

					return;           //返回进入while循环，接下来扫描客户SN值
				}
				else
				{
					BOOL boolMACRev = false;
					strShowMessage.Format(_T("NG\r\n请扫描MAC正确数据\r\n"));
					ShowMessage(RED, strShowMessage, 0);
					SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
					return;
				}
			}
		}
		if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_CusSN)) && (boolSNRev = true) && (boolMACRev == true))
		{
			if ((intCusSNLen == m_CutData.GetLength()))
			{
				strGetData = m_CutData;
				m_CutData = "";
			}
			else if ((intCusSNLen > m_CutData.GetLength()))
			{
				strShowMessage.Format(_T("NG\r\nMAC数据长度不够\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;
			}
			else
			{
				m_CutData = "";
				strShowMessage.Format(_T("NG\r\n请扫描正客户SN确数据\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;
			}
			ShowMessage(BLUE, strGetData, 0);
			if (intCusSNLen == strGetData.GetLength() && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_CusSN)))
			{

				boolCusSNRev = true;

				UserParameterA_CusSN = strGetData;
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				strShowMessage.Format(_T("扫描到客户SN:%s,本地校验OK"), strGetData);
				WriteLogMessage01(02, strShowMessage);
				strShowMessage.Format("客户SN已扫描");
				ShowMessage(BLUE, strShowMessage, 0);


				sprintf(FieldName, "SN,MAC");
				sprintf(UserParameterA, "%s,%s", UserParameterA_CusSN, UserParameterA_MAC);
				BOOL boolRev = ADCCheckLotSN("DIPWIRTE", LotSN, FieldName, UserParameterA);            //结果为TRUE或FALSE
				if (boolRev)                        //验证是否发送和反馈成功
				{
					strShowMessage.Format(_T("流水号,MAC,客户SN 发送mes返回正确"), strGetData);
					WriteLogMessage01(03, strShowMessage);
				}
				else
				{
					strShowMessage.Format(_T("MES返回数据异常，请重新扫描流水号，MAC和客户SN\r\n"));
					ShowMessage(RED, strShowMessage, 0);
					strShowMessage.Format(_T("流水号,MAC，客户SN 发送mes反馈错误"), strGetData);
					WriteLogMessage01(04, strShowMessage);
					SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
					boolSNRev = false;
					boolMACRev = false;
					boolCusSNRev = false;
					KillTimer(TIMER_GET_DATA);
					OnStopTimer();
					return;
				}

				CString strRev = mesCheckorSubmitMap[_T("ReturnResult")];//检查返回结果--CString 值为“1”或“0”
				int intRev = _ttoi(strRev);
				if (0 == intRev)
				{
					CString strRevMeg = mesCheckorSubmitMap[_T("ReturnMessage")];//检查返回结果如失败，这是一个CString的失败原因
					OnStopTimer();
					if (0)//(-1 !=strRevMeg.Find(strVerData.Mid(0,(strVerData.GetLength()/2))))
					{

					}
					else
					{
						boolCheckFail = true;
						boolCheckRev = false;
						strShowMessage.Format(_T("NG\r\n流水号，MAC和客户SN MES校验NG,请重新扫描\r\n%s"), strRevMeg);
						ShowMessage(RED, strShowMessage, 0);
						SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
						boolScanDataOK = false;
						boolSNRev = false;
						boolMACRev = false;
						boolCusSNRev = false;
						return;
					}
				}
				else
				{
					if (boolSNRev && boolMACRev &&boolCusSNRev&& boolRev)
					{
						if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_BOARD2))
						{
							strShowMessage.Format("左板流水号，MAC和客户SN MES校验OK，请扫描右板数据");
							GetDlgItem(IDC_EDIT_INTO_MESSAGE_R)->SetFocus();
						}
						else
						{
							strShowMessage.Format("流水号与MAC MES校验OK");
						}
						ShowMessage(BLUE, strShowMessage, 0);
						SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));

						boolSNRev = false;
						boolMACRev = false;
						boolCusSNRev = false;
						boolRev = false;
						boolScanDataOK = true;
						//  return;
					}
					else
					{
						strShowMessage.Format("流水号，MAC和客户SN MES校验NG,请重新扫描");

						ShowMessage(RED, strShowMessage, 0);
						SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
						boolScanDataOK = false;
						boolSNRev = false;
						boolMACRev = false;
						boolCusSNRev = false;

						return;
					}
					strLotSN = LotSN;
					//                GetMESData(LotSN);                                   //通过mes获取mac和客户SN以及主键对应的其他信息.
					CString cstritm0;
					cstritm0.Format(_T("%d"), number);
					m_list.InsertItem(0, cstritm0, 0);   //填入序号
					ADCGetInterfaceParameter("GETDATE", LotSN, FieldName);//获取当前时间
					m_list.SetItemText(0, 1, mesGetTimeMap[_T("DATE")]);   //填入时间
					mesGetTimeMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉,防止时间显示都一样

					m_list.SetItemText(0, 4, (CString)LotSN);   //填入流水号
					m_list.SetItemText(0, 3, (CString)UserParameterA_MAC);   //填入mac
					m_list.SetItemText(0, 5, (CString)UserParameterA_CusSN);
					m_strMACData = UserParameterA_MAC;
					m_strSNData = UserParameterA_CusSN;
					boolCheckFail = false;
					number++;
					return;
				}
			}
			else
			{
				BOOL boolCusSNRev = false;
				strShowMessage.Format(_T("NG\r\n请扫描客户SN正确数据\r\n"));
				ShowMessage(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE, _T(""));
				return;

			}
		}

	}
	else {
		strShowMessage.Format("勾选错误，请重新勾选");
		ShowMessage(RED, strShowMessage, 0);
	}
}
void CCOMMDlg::ScanData1()
{
	CString strGetData(""), strShowMessage("");
	Sleep(100);
	GetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, strGetData);
	if (strGetData.IsEmpty())
		return;
	ShowMessage1(RED, "", 0);
	m_CutData1 += strGetData;
	for (int i = 4; i < 9; i++) {
		WriteLogMessage01(i, _T(""));
	}
	if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)) && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN)) && (BST_UNCHECKED == IsDlgButtonChecked(IDC_CHECK_CusSN)))
	{
		if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN)) && (boolSNRev1 == false))
		{
			SendDlgItemMessage(IDC_EDIT_INTO_MESSAGE_R, EM_LIMITTEXT, intSNLen1, 0);

			if ((intSNLen1 == m_CutData1.GetLength()))
			{
				strGetData = m_CutData1;
				m_CutData1 = "";
			}
			else if ((intSNLen1 > m_CutData1.GetLength()))
			{
				strShowMessage.Format(_T("NG\r\n流水号数据长度不够\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;
			}
			else
			{
				m_CutData1 = "";
				strShowMessage.Format(_T("NG\r\n请扫描流水号正确数据\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;
			}
			ShowMessage1(BLUE, strGetData, 0);

			if ((intSNLen1 == strGetData.GetLength()) && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN)))
			{
				boolSNRev1 = true;

				sprintf(LotSN1, "%s", strGetData);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				SendDlgItemMessage(IDC_EDIT_INTO_MESSAGE_R, EM_LIMITTEXT, intMACLen, 0);
				strShowMessage.Format(_T("扫描到流水号:%s,本地校验OK"), strGetData);
				WriteLogMessage01(4, strShowMessage);
				strShowMessage.Format("流水号已扫描,请扫描MAC");
				ShowMessage1(BLUE, strShowMessage, 0);

				return;           //返回进入while循环，以便扫描mac值
			}
			else
			{
				BOOL boolSNRev1 = false;
				strShowMessage.Format(_T("NG\r\n请扫描流水号正确数据\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;

			}
		}
		if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)) && (boolSNRev1 = true))
		{

			if ((intMACLen1 == m_CutData1.GetLength()))
			{
				strGetData = m_CutData1;
				m_CutData1 = "";
			}
			else if ((intMACLen1 > m_CutData1.GetLength()))
			{
				strShowMessage.Format(_T("NG\r\nMAC数据长度不够\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;
			}
			else
			{
				m_CutData1 = "";
				strShowMessage.Format(_T("NG\r\n请扫描正MAC确数据\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;
			}
			ShowMessage1(BLUE, strGetData, 0);
			if (intMACLen1 == strGetData.GetLength() && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)))
			{
				boolMACRev1 = MACVerification1(strGetData);
				if (boolMACRev1)
				{
					//m_strMACData1=strGetData;
					//SetDlgItemText(IDC_EDIT_INTO_MESSAGE,_T(""));
					strShowMessage.Format(_T("扫描到MAC:%s本地校验OK"), strGetData);
					WriteLogMessage01(5, strShowMessage);

					sprintf(FieldName, "MAC");
					sprintf(UserParameterA, "%s", strGetData);
					BOOL boolRev = ADCCheckLotSN("DIPWIRTE", LotSN1, FieldName, UserParameterA);            //结果为TRUE或FALSE
					if (boolRev)                        //验证是否发送和反馈成功
					{
						strShowMessage.Format(_T("流水号,MAC 发送mes返回正确"), strGetData);
						WriteLogMessage01(6, strShowMessage);
					}
					else
					{
						strShowMessage.Format(_T("MES返回数据异常，请重新扫描流水号和MAC\r\n"));
						ShowMessage1(RED, strShowMessage, 0);
						strShowMessage.Format(_T("流水号,MAC 发送mes反馈错误"), strGetData);
						WriteLogMessage01(7, strShowMessage);
						SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
						boolSNRev1 = false;
						boolMACRev1 = false;
						KillTimer(TIMER_GET_DATA);
						OnStopTimer();
						return;
					}

					CString strRev = mesCheckorSubmitMap[_T("ReturnResult")];//检查返回结果--CString 值为“1”或“0”如果为0
					int intRev = _ttoi(strRev);
					if (0 == intRev)
					{
						CString strRevMeg = mesCheckorSubmitMap[_T("ReturnMessage")];//检查返回结果如失败，这是一个CString的失败原因
						OnStopTimer();
						if (0)//(-1 !=strRevMeg.Find(strVerData.Mid(0,(strVerData.GetLength()/2))))
						{

						}
						else
						{
							boolCheckFail = true;
							boolCheckRev = false;
							strShowMessage.Format(_T("NG\r\n流水号与MAC MES校验NG,请重新扫描\r\n%s"), strRevMeg);
							ShowMessage1(RED, strShowMessage, 0);
							SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
							boolScanDataOK1 = false;
							boolSNRev1 = false;
							boolMACRev1 = false;
							return;
						}
					}
					else
					{
						if (boolSNRev1 && boolMACRev1 && boolRev)
						{
							strShowMessage.Format("流水号与MAC MES校验OK");
							SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
							boolSNRev1 = false;
							boolMACRev1 = false;
							boolRev = false;
							boolScanDataOK1 = true;

							//  return;
						}
						else
						{
							strShowMessage.Format("流水号与MAC MES校验NG,请重新扫描");
							ShowMessage1(RED, strShowMessage, 0);
							SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
							boolScanDataOK = false;
							boolSNRev1 = false;
							boolMACRev1 = false;
							return;
						}
						strLotSN1 = LotSN1;
						//                GetMESData(LotSN);                                   //通过mes获取mac和客户SN以及主键对应的其他信息.
						CString cstritm0;
						cstritm0.Format(_T("%d"), number);
						m_list.InsertItem(0, cstritm0, 0);   //填入序号
						ADCGetInterfaceParameter("GETDATE", LotSN1, FieldName);//获取当前时间
						m_list.SetItemText(0, 1, mesGetTimeMap[_T("DATE")]);   //填入时间
						mesGetTimeMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉,防止时间显示都一样

						m_list.SetItemText(0, 4, (CString)LotSN1);   //填入流水号
						m_list.SetItemText(0, 3, (CString)UserParameterA);   //填入mac
						m_strMACData1 = UserParameterA;
						boolCheckFail = false;
						number++;
						return;
					}
				}
			}
		}
	}
	else if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN)) && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)) && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_CusSN)))
	{
		if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN)) && (boolSNRev1 == false))
		{
			SendDlgItemMessage(IDC_EDIT_INTO_MESSAGE_R, EM_LIMITTEXT, intSNLen1, 0);

			if ((intSNLen1 == m_CutData1.GetLength()))
			{
				strGetData = m_CutData1;
				m_CutData1 = "";
			}
			else if ((intSNLen1 > m_CutData1.GetLength()))
			{
				strShowMessage.Format(_T("NG\r\n流水号数据长度不够\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;
			}
			else
			{
				m_CutData1 = "";
				strShowMessage.Format(_T("NG\r\n请扫描流水号正确数据\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;
			}
			ShowMessage1(BLUE, strGetData, 0);

			if ((intSNLen1 == strGetData.GetLength()) && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN)))
			{
				boolSNRev1 = true;

				sprintf(LotSN1, "%s", strGetData);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				SendDlgItemMessage(IDC_EDIT_INTO_MESSAGE_R, EM_LIMITTEXT, intMACLen1, 0);
				strShowMessage.Format(_T("扫描到流水号:%s,本地校验OK"), strGetData);
				WriteLogMessage01(4, strShowMessage);
				strShowMessage.Format("流水号已扫描,请扫描MAC");
				ShowMessage1(BLUE, strShowMessage, 0);

				return;           //返回进入while循环，接下来扫描mac值
			}
			else
			{
				BOOL boolSNRev1 = false;
				strShowMessage.Format(_T("NG\r\n请扫描流水号正确数据\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;

			}
		}
		if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)) && (boolSNRev1 = true) && (boolMACRev1 == false))
		{

			if ((intMACLen1 == m_CutData1.GetLength()))
			{
				strGetData = m_CutData1;
				m_CutData1 = "";
			}
			else if ((intMACLen1 > m_CutData1.GetLength()))
			{
				strShowMessage.Format(_T("NG\r\nMAC数据长度不够\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;
			}
			else
			{
				m_CutData1 = "";
				strShowMessage.Format(_T("NG\r\n请扫描正MAC确数据\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;
			}
			ShowMessage1(BLUE, strGetData, 0);
			if (intMACLen1 == strGetData.GetLength() && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)))
			{
				boolMACRev1 = MACVerification1(strGetData);
				if (boolMACRev1)
				{
					//m_strMACData1=strGetData;
					//SetDlgItemText(IDC_EDIT_INTO_MESSAGE,_T(""));
					boolMACRev1 = true;
					UserParameterA_MAC = strGetData;
					SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
					SendDlgItemMessage(IDC_EDIT_INTO_MESSAGE_R, EM_LIMITTEXT, intCusSNLen1, 0);
					strShowMessage.Format(_T("扫描到MAC:%s,本地校验OK"), strGetData);
					WriteLogMessage01(5, strShowMessage);
					strShowMessage.Format("MAC已扫描,请扫描客户SN");
					ShowMessage1(BLUE, strShowMessage, 0);

					return;           //返回进入while循环，接下来扫描客户SN值
				}
				else
				{
					BOOL boolMACRev1 = false;
					strShowMessage.Format(_T("NG\r\n请扫描MAC正确数据\r\n"));
					ShowMessage1(RED, strShowMessage, 0);
					SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
					return;
				}
			}
		}
		if ((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_CusSN)) && (boolSNRev1 = true) && (boolMACRev1 == true))
		{
			if ((intCusSNLen1 == m_CutData1.GetLength()))
			{
				strGetData = m_CutData1;
				m_CutData1 = "";
			}
			else if ((intCusSNLen1 > m_CutData1.GetLength()))
			{
				strShowMessage.Format(_T("NG\r\nMAC数据长度不够\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;
			}
			else
			{
				m_CutData1 = "";
				strShowMessage.Format(_T("NG\r\n请扫描正确客户SN数据\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;
			}
			ShowMessage1(BLUE, strGetData, 0);
			if (intCusSNLen1 == strGetData.GetLength() && (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_CusSN)))
			{

				boolCusSNRev1 = true;

				UserParameterA_CusSN = strGetData;
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				strShowMessage.Format(_T("扫描到客户SN:%s,本地校验OK"), strGetData);
				WriteLogMessage01(6, strShowMessage);
				strShowMessage.Format("客户SN已扫描");
				ShowMessage1(BLUE, strShowMessage, 0);


				sprintf(FieldName, "SN,MAC");
				sprintf(UserParameterA, "%s,%s", UserParameterA_CusSN, UserParameterA_MAC);
				BOOL boolRev = ADCCheckLotSN("DIPWIRTE", LotSN1, FieldName, UserParameterA);            //结果为TRUE或FALSE
				if (boolRev)                        //验证是否发送和反馈成功
				{
					strShowMessage.Format(_T("流水号,MAC,客户SN 发送mes返回正确"), strGetData);
					WriteLogMessage01(7, strShowMessage);
				}
				else
				{
					strShowMessage.Format(_T("MES返回数据异常，请重新扫描流水号，MAC和客户SN\r\n"));
					ShowMessage1(RED, strShowMessage, 0);
					strShowMessage.Format(_T("流水号,MAC，客户SN 发送mes反馈错误"), strGetData);
					WriteLogMessage01(8, strShowMessage);
					SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
					boolSNRev1 = false;
					boolMACRev1 = false;
					boolCusSNRev1 = false;
					KillTimer(TIMER_GET_DATA);
					OnStopTimer();
					return;
				}

				CString strRev = mesCheckorSubmitMap[_T("ReturnResult")];//检查返回结果--CString 值为“1”或“0”
				int intRev = _ttoi(strRev);
				if (0 == intRev)
				{
					CString strRevMeg = mesCheckorSubmitMap[_T("ReturnMessage")];//检查返回结果如失败，这是一个CString的失败原因
					OnStopTimer();
					if (0)//(-1 !=strRevMeg.Find(strVerData.Mid(0,(strVerData.GetLength()/2))))
					{

					}
					else
					{
						boolCheckFail = true;
						boolCheckRev = false;
						strShowMessage.Format(_T("NG\r\n流水号，MAC和客户SN MES校验NG,请重新扫描\r\n%s"), strRevMeg);
						ShowMessage1(RED, strShowMessage, 0);
						SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
						boolScanDataOK1 = false;
						boolSNRev1 = false;
						boolMACRev1 = false;
						boolCusSNRev1 = false;
						return;
					}
				}
				else
				{
					if (boolSNRev1 && boolMACRev1 &&boolCusSNRev1&& boolRev)
					{
						strShowMessage.Format("流水号，MAC和客户SN MES校验OK");
						ShowMessage1(BLUE, strShowMessage, 0);
						SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
						boolSNRev1 = false;
						boolMACRev1 = false;
						boolCusSNRev1 = false;
						boolRev = false;
						boolScanDataOK1 = true;

						//  return;
					}
					else
					{
						strShowMessage.Format("流水号，MAC和客户SN MES校验NG,请重新扫描");
						ShowMessage1(RED, strShowMessage, 0);
						SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
						boolScanDataOK1 = false;
						boolSNRev1 = false;
						boolMACRev1 = false;
						boolCusSNRev1 = false;
						return;
					}
					strLotSN1 = LotSN1;
					//                GetMESData(LotSN);                                   //通过mes获取mac和客户SN以及主键对应的其他信息.
					CString cstritm0;
					cstritm0.Format(_T("%d"), number);
					m_list.InsertItem(0, cstritm0, 0);   //填入序号
					ADCGetInterfaceParameter("GETDATE", LotSN1, FieldName);//获取当前时间
					m_list.SetItemText(0, 1, mesGetTimeMap[_T("DATE")]);   //填入时间
					mesGetTimeMap.clear();//先清理再使用map，以免重复使用时上一次的数据没清掉,防止时间显示都一样
					m_list.SetItemText(0, 4, (CString)LotSN1);   //填入流水号
					m_list.SetItemText(0, 3, (CString)UserParameterA_MAC);   //填入mac
					m_list.SetItemText(0, 5, (CString)UserParameterA_CusSN);
					m_strMACData1 = UserParameterA_MAC;
					m_strSNData1 = UserParameterA_CusSN;
					boolCheckFail = false;
					number++;
					return;
				}
			}
			else
			{
				BOOL boolCusSNRev1 = false;
				strShowMessage.Format(_T("NG\r\n请扫描客户SN正确数据\r\n"));
				ShowMessage1(RED, strShowMessage, 0);
				SetDlgItemText(IDC_EDIT_INTO_MESSAGE_R, _T(""));
				return;

			}
		}

	}
	else {
		strShowMessage.Format("勾选错误，请重新勾选");
		ShowMessage1(RED, strShowMessage, 0);
	}
}
void CCOMMDlg::GetIntoData()
{
	CString strDataLength;
	intSNLen = 0;
	intMACLen = 0;
	intCusSNLen = 0;
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN))
	{
		GetDlgItemText(IDC_EDIT_SN_DATA, strDataLength);
		if (strDataLength != "")
			intSNLen = _ttoi(strDataLength);
	}
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC))
	{
		GetDlgItemText(IDC_EDIT_MAC_DATA, strDataLength);
		if (strDataLength != "")
			intMACLen = _ttoi(strDataLength);
	}
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_CusSN))
	{
		GetDlgItemText(IDC_EDIT_CusSN_DATA, strDataLength);
		if (strDataLength != "")
			intCusSNLen = _ttoi(strDataLength);
	}
}
void CCOMMDlg::GetIntoData1()
{
	CString strDataLength;
	intSNLen1 = 0;
	intMACLen1 = 0;
	intCusSNLen1 = 0;
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN))
	{
		GetDlgItemText(IDC_EDIT_SN_DATA, strDataLength);
		if (strDataLength != "")
			intSNLen1 = _ttoi(strDataLength);
	}
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC))
	{
		GetDlgItemText(IDC_EDIT_MAC_DATA, strDataLength);
		if (strDataLength != "")
			intMACLen1 = _ttoi(strDataLength);
	}
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_CusSN))
	{
		GetDlgItemText(IDC_EDIT_CusSN_DATA, strDataLength);
		if (strDataLength != "")
			intCusSNLen1 = _ttoi(strDataLength);
	}
}
#endif

BOOL CCOMMDlg::MACVerification(CString strVerData)
{
	int color =BLUE;
	CString strShowMessage("");
	for (int i=0;i<strVerData.GetAllocLength();i++)
	{
		if ((2==i)||(5==i)||(8==i)||(11==i)||(14==i))
		{
			if (':'!=strVerData.GetAt(i))
			{
				strShowMessage.Format(_T("MAC数据扫描失败\r\n请重新扫描MAC"));
				ShowMessage(color,strShowMessage,0);
				return false;
			}
			else
				return true;
		}else{
			if (!((('0'<=strVerData.GetAt(i))&&('9'>=strVerData.GetAt(i)))||
				(('A'<=strVerData.GetAt(i))&&('F'>=strVerData.GetAt(i)))||
				(('a'<=strVerData.GetAt(i))&&('f'>=strVerData.GetAt(i)))))
			{
				strShowMessage.Format(_T("MAC数据扫描失败\r\n请重新扫描MAC"));
				ShowMessage(color,strShowMessage,0);
				return false;
			}
			else
			{
				return true;
			}
		}
	}
}
BOOL CCOMMDlg::MACVerification1(CString strVerData)
{
	int color =BLUE;
	CString strShowMessage("");
	for (int i=0;i<strVerData.GetAllocLength();i++)
	{
		if ((2==i)||(5==i)||(8==i)||(11==i)||(14==i))
		{
			if (':'!=strVerData.GetAt(i))
			{
				strShowMessage.Format(_T("MAC数据扫描失败\r\n请重新扫描MAC"));
				ShowMessage1(color,strShowMessage,0);
				return false;
			}
			else
				return true;
		}else{
			if (!((('0'<=strVerData.GetAt(i))&&('9'>=strVerData.GetAt(i)))||
				(('A'<=strVerData.GetAt(i))&&('F'>=strVerData.GetAt(i)))||
				(('a'<=strVerData.GetAt(i))&&('f'>=strVerData.GetAt(i)))))
			{
				strShowMessage.Format(_T("MAC数据扫描失败\r\n请重新扫描MAC"));
				ShowMessage1(color,strShowMessage,0);
				return false;
			}
			else
			{
				return true;
			}
		}
	}
}
BOOL CCOMMDlg::WriteResultMES(CHAR* LOTSN,CString Result,CString Value,int Board_No)
{
	bool Rev;
	CString strShowMessage("");
	CString strRev("");
	CString tr("");
	int color = BLACK;
	boolScanDataOK = false;

	Rev = ADCSubmitTestData("DIPWRITE", LOTSN, "LOTSN", 0, Result, Value, Board_No);
	if (Rev)   //验证是否发送和反馈成功
	{
	strRev = mesCheckorSubmitMap[_T("ReturnResult")];
	int intRev = _ttoi(strRev);
	if (0 == intRev)
	{
		strShowMessage.Format(_T("NG\r\n%s"), mesCheckorSubmitMap[_T("ReturnMessage")]);
		if (Board_No == 1)
		{
			ShowMessage(RED, strShowMessage, 2000);
		}
		else
		{
			ShowMessage1(RED, strShowMessage, 2000);
		}
		return false;
	}
	else
	{
		m_list.SetItemText(0, 2, (CString)_T("PASS"));
		return true;

	}
	}
	else
	{
		tr = LotSN;
		tr += "测试结果提交MES错误!";
		if (Board_No == 1)
		{
			ShowMessage(RED, tr, 2000);
		}
		else
		{
			ShowMessage1(RED, tr, 2000);
		}
		return false;
	}
}
#ifdef USBSCAN
BOOL CCOMMDlg::WriteResultMES(CString strVerData, int intoMac)
{
	CString strShowMessage("");
	CString strRev("");
	int color = BLACK;
	boolScanDataOK = false;

	if (1 == intoMac)
	{
		if (strVerData == _T("0"))
		{
			ADCSubmitTestData("DIPWIRTE", LotSN, FieldName, 1);
		}
		else
		{
			ADCSubmitTestData("DIPWIRTE", LotSN1, FieldName, 1);
		}
	}
	//	else if((BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SN))&&(BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_MAC)))
	//	{
	//		sprintf(MacEth,"%s",strVerData);
	//		ADCSubmitTestData("TEST",  LotSN,  FieldName,1);
	//	}
	else if (0 == intoMac)
	{
		ADCSubmitTestData("TEST", LotSN, FieldName, 0);//1代表要讲MAC地址写入MES 0代表否
	}
	else if (2 == intoMac)
	{
		ADCSubmitTestData("TEST", LotSN, FieldName, 2);
	}
	else if (3 == intoMac)
	{
		ADCSubmitTestData("TEST", LotSN, FieldName, 3);
	}

	strRev = mesCheckorSubmitMap[_T("ReturnResult")];
	int intRev = _ttoi(strRev);
	if (0 == intRev)
	{
		strShowMessage.Format(_T("NG\r\n%s"), mesCheckorSubmitMap[_T("ReturnMessage")]);
		if (strVerData == _T("0"))
		{
			ShowMessage(RED, strShowMessage, 2000);
		}
		else
		{
			ShowMessage1(RED, strShowMessage, 2000);
		}
		return false;
	}
	else
	{
		m_list.SetItemText(0, 2, (CString)_T("PASS"));
		return true;

	}

}
#endif


//加到次级界面里
BOOL CCOMMDlg::ReadFileData(CString sFileName)//读取脚本文件
{
	CFile myFile;
	CFileException fileException;
	BYTE *szInBuff;
	int  nStart,nEnd,nRN,nComment; 
	if(!myFile.Open( sFileName,  CFile::modeReadWrite , &fileException ))
	{
		MessageBox(_T("测试配置文件打开失败！"));
		return false;
	}
	myFile.Seek( 0, CFile::begin );
    int nLen = (int)myFile.GetLength();
    szInBuff = new BYTE[nLen];
	myFile.Read(szInBuff, nLen); 
	m_FileData = (const char*)szInBuff;	
	delete []szInBuff;
	m_FileData.Replace("）",")");
	m_FileData.Replace("（","(");

	nEnd = m_FileData.ReverseFind(')');
	if (nEnd == -1)
	{
		return false;
	}
	m_FileData = m_FileData.Left(nEnd + 1);
	m_FileData.Remove(' ');
	m_Show_Comfig_Data = m_FileData;
	//取得拼板数
	int n = m_FileData.Find('<');
	int m = m_FileData.Find('>');
	CString strBoardCount = m_FileData.Mid(n+1, m-n-1);

	nComment = m_FileData.Find(_T("//")); //注释
	while (nComment != -1 )  //有注释
	{
		nRN = m_FileData.Find(_T(")"),nComment);
		m_FileData.Delete(nComment, nRN-nComment+2); //去掉注释行，包括"\r\n"
		nComment = m_FileData.Find(_T("//"));
	}
	//CString strtest;
	//strtest = "去注释m_FileData:" + m_FileData;
	//AfxMessageBox(strtest);
	nStart = m_FileData.Find('(');
	if (nStart == -1)
		return false;
	m_FileData = m_FileData.Mid(nStart); //从‘(’开始,到')'结束
	m_FileData.Remove(' ');
	m_FileData.Remove('\r');
	m_FileData.Remove('\n');
	UpdateData(false);
	//CString strtest1;
	//strtest1 = "m_FileData:" + m_FileData;
	//AfxMessageBox(strtest1);
	myFile.Close();
	return true;
}

BOOL CCOMMDlg::ReadKeyFileData(CString sFilekeyName)//读取Key脚本文件
{
	CStdioFile myFile1;
	CFileException fileException;
	BYTE *szInBuff;
	CString strline;
	CString strcut;
	CString Freturn2 = _T("DEVICE_ID");
	CString Freturn3 = _T("PID");
	GetCurrentDirectory(300, m_strConfigFile.GetBuffer(300));  //取得当前运行路径
	m_strConfigFile.ReleaseBuffer();
	m_strConfigFile += "\\config.ini";
	if (!myFile1.Open(sFilekeyName, CFile::modeReadWrite, &fileException))
	{
		MessageBox(_T("获取KEY配置文件打开失败！"));
		return false;
	}
	myFile1.Seek(0, CFile::begin);
	myFile1.ReadString(strline);

	if (-1 != strline.Find(Freturn2))
	{
		strcut = strline.Mid(10);    //获取Device ID名
		int n = strcut.Find(_T(","));
		DeviceIDData = strcut.Left(n);
		//ID = "sugamo";
		KEYOrder = strcut.Mid(n + 1);
	}
	else
	{
		AfxMessageBox("请填写DeviceID信息！");
	}
	//if (-1 != strline.Find(Freturn3))
	//{
	//	CString getstrpid;
	//	strcut = strcut.Mid(4);
	//	int n = strcut.Find(_T(","));
	//	getstrpid = strcut.Left(n);
	//	PIDData = getstrpid;
	//	KEYOrder= strcut.Mid(n+1);
	//}
	//else
	//{
	//	AfxMessageBox("请填写PID信息！");
	//}

	CString strgetkey;
	strgetkey = DeviceIDData+"\r\n" + KEYOrder;
	//KEYOrder = strline;
	strgetkey = _T("要从MES获取以下KEY:") + "\r\nDeviceID:" + strgetkey;
	::WritePrivateProfileString(CONFIGMEG, _T("KeyType"), KEYOrder, m_strConfigFile);
	AfxMessageBox(strgetkey);
	myFile1.Close();
	return true;
}

CString CCOMMDlg::SendData()//发送读取文件中的命令，区分由哪个串口发送数据
{
	UINT nLeft, nRight;
	char cLastDate; //板的最后一条数据
	CString strlineData;
	if(m_FileData !="")
	{
		nLeft = m_FileData.Find(_T("("),n_StartData);
		if((-1 == nLeft))
		{
			//正常结束
			EndTest(true);
			return "";
		}
		else
		{
			//正常发送
			nRight = m_FileData.Find(_T(")"),nLeft);
			if((-1 == nRight))
			{
				//正常结束
				EndTest(true);
				return "";
			}
			cLastDate = m_FileData.GetAt(nLeft+1);//带有‘+’标志行默认定义为最后一行
			if(cLastDate == '+')
			{
				nLeft++;
			}
			strlineData = m_FileData.Mid(nLeft+1, nRight-nLeft-1);
			n_StartData = nRight+1;
		}
	}
	return strlineData;
}

CString CCOMMDlg::SendAgainData()//发送读取文件中的命令，区分由哪个串口发送数据
{
	UINT nLeft, nRight;
	char cLastDate; //板的最后一条数据
	CString strlineData;
	if(m_strReTest !="")
	{
		nLeft = m_strReTest.Find(_T("("),n_ReTest);
		if((-1 == nLeft))
		{
			//正常结束
			EndTest(true);
			return "";
		}
		else
		{
			//正常发送
			nRight = m_strReTest.Find(_T(")"),nLeft);
			if((-1 == nRight))
			{
				//正常结束
				EndTest(true);
				return "";
			}
			cLastDate = m_strReTest.GetAt(nLeft+1);//带有‘+’标志行默认定义为最后一行
			if(cLastDate == '+')
			{
				nLeft++;
			}
			strlineData = m_strReTest.Mid(nLeft+1, nRight-nLeft-1);
			n_ReTest = nRight+1;
		}
	}
	return strlineData;
}

void CCOMMDlg::EndTest(bool boolTestRet)//停止测试
{
	n_StartData = 0;
	//OnStopTimer();
	if(boolTestRet)//测试成功停止
	{
		
	}else//测试失败停止
	{
		
	}
}

void CCOMMDlg::SendLineAnalusis(CString strLineData)//发送脚本数据
{
	char sendBuf[1024]; 
	sprintf(sendBuf,"%s",strLineData);//发送OK到客户端
	send(sockConn,sendBuf,strlen(sendBuf)+1,0);
}

BOOL MyIsNetworkAlive()
{
	BOOL bool_IsNetworkAlive = false;
    DWORD dw;
    if(!IsNetworkAlive(&dw))
    {
		bool_IsNetworkAlive = false;
        // error or no connection
        DWORD const e = GetLastError();
        if( e == ERROR_SUCCESS)
        {
            //printf("No connection!\n");
			//AfxMessageBox(_T("test1"));
        }
        else
        {
            //printf("Connection error!\n");
			//AfxMessageBox(_T("test2"));
        }
    }
    else
    {
        //printf("Connected to network!\n");
        if(dw == NETWORK_ALIVE_LAN)
		{
			bool_IsNetworkAlive = true;
			//AfxMessageBox(_T("test3"));
//The computer has one or more LAN cards that are  active
        }
        else if(dw == NETWORK_ALIVE_WAN)
        {
			//AfxMessageBox(_T("test4"));
    // The computer has one or more active RAS connections.
        }
        else
        {
			//AfxMessageBox(_T("test5"));
            //invalid flag
        }
    }
	return bool_IsNetworkAlive;
}

BOOL CheckNetIsOK(const CString sUpdateIP)
{
    //Judge Network is Connected
    /*int nCount = 1;
    do 
    {
        DWORD dw;
        if( IsNetworkAlive(&dw))
        {
            break;
        }
        else
        {
            Sleep(1000);
            CString sNetWorkConnect;
            sNetWorkConnect.Format("第%d次网络未成功连接, 10秒后重试", nCount);
            //m_recvCtrl.SetWindowText(sNetWorkConnect);
            nCount++ ;
        }
    } while (nCount <1);

    if (nCount == 4)
    {
        //m_recvCtrl.SetWindowText("网络连接失败, 共检测40秒");
        return FALSE;
    }*/

    DWORD n = m_CCommonFun.WinExecAndWait32(_T("ping.exe"), sUpdateIP + " -n 2"/*sCmdPara*/, NULL, 1500, true, SW_HIDE );
    if (n == 0)
    {
//		AfxMessageBox("172.16.13.179");
        return TRUE;
    }
    else
    {
        //CString sNetWorkConnect;
        //sNetWorkConnect.Format("网络连接正常, Ping:%s 失败, 请检测此IP对应的服务器是否正常工作", sUpdateIP);
        //m_recvCtrl.SetWindowText(sNetWorkConnect);
//		AfxMessageBox("172.16.13.179未连接");
        return FALSE;
    }
}

BOOL CheckNetIsOK1(const CString sUpdateIP)
{
	//Judge Network is Connected
	/*int nCount = 1;
	do
	{
	DWORD dw;
	if( IsNetworkAlive(&dw))
	{
	break;
	}
	else
	{
	Sleep(1000);
	CString sNetWorkConnect;
	sNetWorkConnect.Format("第%d次网络未成功连接, 10秒后重试", nCount);
	//m_recvCtrl.SetWindowText(sNetWorkConnect);
	nCount++ ;
	}
	} while (nCount <1);

	if (nCount == 4)
	{
	//m_recvCtrl.SetWindowText("网络连接失败, 共检测40秒");
	return FALSE;
	}*/

	DWORD n = m_CCommonFun.WinExecAndWait32(_T("ping.exe"), sUpdateIP + " -n 2"/*sCmdPara*/, NULL, 1500, true, SW_HIDE);
	if (n == 0)
	{
//		AfxMessageBox("172.18.14.179");
		return TRUE;
	}
	else
	{
		//CString sNetWorkConnect;
		//sNetWorkConnect.Format("网络连接正常, Ping:%s 失败, 请检测此IP对应的服务器是否正常工作", sUpdateIP);
		//m_recvCtrl.SetWindowText(sNetWorkConnect);
//		AfxMessageBox("172.18.14.179未连接");
		return FALSE;
	}
}

CString NetflixComandExplain(CString getstr)
{
	CString RETURNPID;
	if (-1!= getstr.Find(_T("6886")))
	{

		if (getstr == _T("MTCMSD6886US"))
		{
			RETURNPID = _T("4KOEM");
			return RETURNPID;
		}
		else
		{
			RETURNPID = _T("4KODM");
			return RETURNPID;
		}
	}
	if (-1 != getstr.Find(_T("6683")))
	{	
		if ((getstr == _T("MTCMSD6683US")) || (getstr == _T("MTCMSD6683UK")))
		{
			RETURNPID = _T("2KOEM");
			return RETURNPID;
		}
		else
		{
			RETURNPID = _T("2KODM");
			return RETURNPID;
		}
	}
}
BOOL CCOMMDlg::StringAnalysis(CString strTVToPC,int nTime)         
{
	CString strPCToTV("");
	CString strTestRet("");
	CString strTestMessage("");
	CString strCutStr("");
	CString strShowMessage("");
	CString strKeyMessage("");
	BYTE b_KeyNum=0x00;
	BOOL bo_Reulst = true;
	int findAddr = 0, findKuoHaoAddr = 0;
	int PCToTVLenStrLen = 0,TVToPCLenStrLen = 0;
	TVToPCLenStrLen = strTVToPC.GetLength();

	if((strTVToPC == _T("(_OK)"))||(strTVToPC == _T("(_NG)"))||(strTVToPC == _T("")))
	{
		MessageBox(_T("TV数据反馈错误，请告知对应工程师！"));
		exit(0);
	}
	while(true)
	{
		if(1==nTime)//若nTime==1 则发送配置文件数据
			strPCToTV = SendData();
		else//若nTime==2 则对按键结果进行获取
		    strPCToTV = SendAgainData();
		if(strPCToTV=="")//已到最后数据立即跳出循环
		{
			break;
		}
		PCToTVLenStrLen = strPCToTV.GetLength();
		findAddr = strTVToPC.Find(strPCToTV);//对发送的测试进行分析显示
		if(-1 !=findAddr)
		{
			strTestMessage = strTVToPC.Mid(findAddr+PCToTVLenStrLen,3);
			if(strTestMessage=="_OK")
			{
				if((-1!=strPCToTV.Find(_T("KEY")))&&1!=nTime)
				{
					bo_Reulst = false;
					//按键处理显示
//					bo_Reulst = KeyStringAnalysis(strPCToTV);
					if(bo_Reulst)
						return bo_Reulst;
				}else
				{
					if((_T("WIFI")==strPCToTV)&&(MAC_WIFI==strWriteMeg))
					{
						int addNum = strTVToPC.Find(strPCToTV);
						CString strMAC = strTVToPC.Mid(4+addNum+strPCToTV.GetLength(),17);
						if(!strMACMeg.Compare(strMAC.Mid(0,strMACMeg.GetLength())))
						{
							b_WifiMac = true;
							sprintf(MacEth,"%s",strMAC);
							m_list.SetItemText(0,5,(CString) strMAC);
							/*if(b_WifiMac&&b_emmcID)
							{
								BOOL bo_Reulst1 = FALSE;
								bo_Reulst1=WriteResultMES(strMAC,2);
								if (!bo_Reulst1)
								{
									ShowTestItems(strPCToTV,_T("NG"));
									return bo_Reulst1;
								}
							}*/
//							ShowTestItemsOK(strPCToTV,_T("OK"));
							ShowInfo(strPCToTV+_T("OK"),3);
						}else
						{
//							ShowTestItems(strPCToTV,_T("NG"));
							ShowInfo(strPCToTV+_T("NG"),3);
							ShowMessage(RED,_T("WIFI MAC校验失败！"),2000);
						}
						
					}else
					{
//						ShowTestItemsOK(strPCToTV,_T("OK"));
						ShowInfo(strPCToTV+_T("OK"),3);
					}
				}
				continue;
			}else if(strTestMessage=="_NG")
			{
				bo_Reulst = false;
				ShowInfo(strPCToTV + _T(":NG"), 3);
//				ShowTestItems(strPCToTV,_T("NG"));
				//strTestRet.Format(_T("%s(%s)"),strTestRet,strPCToTV);
				/*if(-1 !=strPCToTV.Find(_T("KEY")))
				{
					strKeyMessage.Format(_T("%s\r\n%s"),strKeyMessage,strPCToTV);
				}*/
			}else 
			{
				strCutStr = strTVToPC.Mid(findAddr,TVToPCLenStrLen-findAddr);
				findAddr = strCutStr.Find(')');
				strTestMessage = strCutStr.Mid(0,findAddr);
				if(-1!=strTestMessage.Find(m_strSNData.MakeLower())&&!(m_strSNData.IsEmpty()))
				{
					ShowInfo(strPCToTV+_T(":OK"),3);
					sprintf(CusSNth,"%s",m_strSNData);
				}
				else if(-1!=strTestMessage.Find(m_strSNData.MakeUpper())&&!(m_strSNData.IsEmpty()))
				{
					ShowInfo(strPCToTV+_T(":OK"),3);
					sprintf(CusSNth,"%s",m_strSNData);
				}
				else if(-1!=strTestMessage.Find(m_strMACData.MakeLower())&&!(m_strMACData.IsEmpty()))
				{
					ShowInfo(strPCToTV+_T(":OK"),3);
					sprintf(MacEth,"%s",m_strMACData);
				}else if(-1!=strTestMessage.Find(m_strMACData.MakeUpper())&&!(m_strMACData.IsEmpty()))
				{
					ShowInfo(strPCToTV+_T(":OK"),3);
					sprintf(MacEth,"%s",m_strMACData);
                }else if(-1!=strTestMessage.Find(m_strDEVKEYData)&&!(m_strMACData.IsEmpty())&&!(m_strDEVKEYData.IsEmpty()))   //DEVKEY TV返回结果分析
				{
					ShowInfo(strPCToTV+_T(":OK"),3);
				}
				else if(-1!=strTestMessage.Find(strBuildTime) && -1!=strTestMessage.Find(strSWVersion) && !(strBuildTime.IsEmpty()) && !(strSWVersion.IsEmpty()))
				{
					ShowInfo(strPCToTV+_T(":OK"),3);
				}
				else if(_T("EMMCID")==strPCToTV)              //TV返回EmmcID
				{
					b_emmcID = true;
					strTestMessage = strTestMessage.Mid(strPCToTV.GetLength()+1,strTestMessage.GetLength()-strPCToTV.GetLength()+1);
					sprintf(EmmcId,"%s",strTestMessage);

					/*if(b_WifiMac&&b_emmcID)
					{
						BOOL bo_Reulst1 = FALSE;
						bo_Reulst1=WriteResultMES(strTestMessage,2);
						if (!bo_Reulst1)
						{
							ShowTestItems(strPCToTV,_T("NG"));
							return bo_Reulst1;
						}
					}*/
//					ShowTestItemsOK(strPCToTV,_T("OK"));
				}

				else 
				{
#ifdef NO_FACTORY_TEST
#else 
#ifdef WRITE_MAC
					bo_Reulst = false;
					ShowInfo(strPCToTV + _T(":NG"), 3);
//					ShowTestItems(strPCToTV,_T("NG"));
					
#else
					if(_T("TEST_MAC")==strPCToTV)//外购板卡MAC单独处理
					{
						int addNum = strTestMessage.Find(strPCToTV);
						if(-1!=addNum)
						{
							CString strMAC = strTestMessage.Mid(1+addNum+strPCToTV.GetLength(),17);
							m_list.SetItemText(0,3, (CString) strMAC);
							if(!strMACMeg.Compare(strMAC.Mid(0,strMACMeg.GetLength())))
							{
								BOOL bo_MacRead = false;
								bo_MacRead = WriteResultMES(strMAC,1);//对外购板卡的MAC进行上传MES数据库
								if(bo_MacRead)
								{
									ShowTestItemsOK(strPCToTV,"OK");
								}
								else
								{
									bo_Reulst = false;
									ShowTestItems(strPCToTV,_T("NG"));
								}
							}else //验证失败
							{
								bo_Reulst = false;
								ShowTestItems(strPCToTV,_T("NG"));
								ShowMessage(RED,_T("MAC校验失败！"),1000);
							}
						}else
						{
							bo_Reulst = false;
							ShowTestItems(strPCToTV,_T("NG"));
						}
					}else
					{
						bo_Reulst = false;
						ShowTestItems(strPCToTV,_T("NG"));
					}
#endif
#endif
					//strTestRet.Format(_T("%s(%s)"),strTestRet,strPCToTV);
				}

			}

		}

	}
	//if((1==nTime)&&(strKeyMessage!="")),
	if(m_strReTest.IsEmpty())
	{
		m_strReTest.Format(_T("%s"),strKeyMessage);
		n_KeyNum= b_KeyNum;
	}
	if(!(strKeyMessage.IsEmpty()))
	{
		//strShowMessage.Format(_T("请按按键\n"));
		//ShowMessage(BLUE,strShowMessage,0);
	}
	return bo_Reulst;
}
//UINT SocketServerinit(LPVOID lpParam)
//{
//	//if (g_bExtiThread)
//	//{
//		CCOMMDlg *tDlg = (CCOMMDlg*)lpParam;
//		CString strShowMessage("");
//
//		WORD wVersionRequested;
//		WSADATA wsaData;
//		int err;
//		int socklen = sizeof(SOCKADDR);
//		char rxdata[1024]; //设置BYTE数组 An 8-bit integerthat is not signed.
//		memset(rxdata, 0, sizeof(rxdata));
//		wVersionRequested = MAKEWORD(2, 2);
//		err = WSAStartup(wVersionRequested, &wsaData);
//		if (err != 0)
//		{
//			return NULL;
//		}
//		if (LOBYTE(wsaData.wVersion) != 2 || HIBYTE(wsaData.wHighVersion) != 2)
//		{
//			WSACleanup();
//			return NULL;
//		}
//		sockSrv = socket(AF_INET, SOCK_STREAM, 0);
//		//addrSrv.sin_addr.S_un.S_addr = htonl(INADDR_ANY);  //INADDR_ANY 本机地址
//		addrSrv.sin_addr.S_un.S_addr = inet_addr("172.16.13.180");
//		addrSrv.sin_family = AF_INET;
//		addrSrv.sin_port = htons(6000);						//端口号
//		if (bind(sockSrv, (SOCKADDR*)&addrSrv, sizeof(addrSrv)) == -1)  //绑定端口号
//		{
//			exit(1);
//		}
//		listen(sockSrv, 1);
//		//strShowMessage.Format(_T("数据待检测"));
//		//tDlg->ShowMessage(BLUE,strShowMessage,0);
//		char recvBuf[RECVLEN];
//		int len = 0;
//		int dataFileLen = 0;
//		int sendDataLen = 0;
//		int retestNum = 1;
//		int color = BLUE;
//		int total = 0;
//		char *date = NULL;
//		CString strModel("");
//		CString strSendMeg("");
//		CString strRecvMeg("");
//		//CString strRecvRut("");
//		CString strShowResult("");
//		CString ID("");
//		CString PID("");
//		BOOL bo_Result = TRUE;
//		BOOL bo_KeyResult = TRUE;
//		BOOL boolNetIsOK = FALSE;
//		BOOL IsSendkeyOK = TRUE;
//		int showwait = 1;
//		int logNum = 0;
//		sockConn = -1;
//		Burnresult = false;
//		int num = 5;
//
//		while (true)
//		{
//			while (boolScanDataOK&&boolTestOK)
//			{			
//			tDlg->ShowMessage(BLUE, _T("等待TV连接"), 0);
//			//while (true) {
//			//	//num--;
//			sockConn = accept(sockSrv, (SOCKADDR*)&addrClient, &socklen);//阻塞等待客户端来连
//			//tDlg->ShowMessage(RED, _T("TV socket未连接!"), 0);
//				if (sockConn == 4294967295)
//				{
//					closesocket(sockConn);
//					continue;
//				}
//			//	Sleep(1000);
//			//}
//
//			strShowMessage.Format(_T("172.16.13.179网络连接成功"));
//			tDlg->ShowMessage(BLUE, strShowMessage, 0);
//			IntoBurn = TRUE;
//			for (int i = 1; i < 18; i++) {
//				tDlg->WriteLogMessage(i, _T(""));
//			}
//			strShowMessage.Format(_T("172.16.13.179网络连接成功！测试次数%d"), retestNum);
//			tDlg->WriteLogMessage(1, strShowMessage);
//			//tDlg->OnStartTimer();
//			//if((_T("MAC") == strWriteMeg)&&(1==retestNum))//根据下拉选择框选择是否烧录到电视的数据信息 
//			if (_T("MAC") == strWriteMeg)
//				strModel.Format(_T("(MAC:%s)"), tDlg->m_strMACData);
//			//else if((_T("SN/MAC") == strWriteMeg)&&(1==retestNum))
//			else if ((_T("SN/MAC") == strWriteMeg) || (MAC_WIFI == strWriteMeg))
//				strModel.Format(_T("(MAC:%s)(SN:%s)"), tDlg->m_strMACData.MakeLower(), tDlg->m_strSNData);
//			else if (_T("SN/MAC/DEVKEY") == strWriteMeg)
//				strModel.Format(_T("(MAC:%s)(SN:%s)(DEVICEKEY:%s)"), tDlg->m_strMACData.MakeLower(), tDlg->m_strSNData, tDlg->m_strDEVKEYData);
//			else if (_T("MAC/CustomerSN") == strWriteMeg)
//				strModel.Format(_T("(MAC:%s)(SN:%s)"), tDlg->m_strMACData.MakeLower(), tDlg->m_strSNData);
//			else
//				strModel.Format(_T(""));
//			if (date != NULL)
//			{
//				delete[]date;
//				date = NULL;
//			}
//			//if(1 ==retestNum)
//			strSendMeg.Format(_T("%s%s"), strModel, m_FileData);//将数据与测试项进行组合
//			//AfxMessageBox(strSendMeg);
//		//else if(2 ==retestNum)
//		//	strSendMeg.Format(_T("%s"),tDlg->m_strReTest);//仅发送重测数据
//			strShowMessage.Format(_T("获取得到MAC和SN/CustomerSN:%s"), strModel);
//			tDlg->WriteLogMessage(2, strShowMessage);
//			dataFileLen = strSendMeg.GetLength();//获取发送报文长度
//			total = 0;
//			Sleep(100);
//			if (IntoBurn)
//			{
//				while (dataFileLen > total)//主要是为大数据量发送做准备
//				{
//					sendDataLen = (dataFileLen - total) + 1;
//					if (sendDataLen >= 1024 * 100)
//					{
//						date = new char[(1024 * 100) + 1];
//						memset(date, 0, (1024 * 100) + 1);
//						strSendMeg.Format(_T("%s"), strSendMeg.Mid(total, 1024 * 100));
//						sprintf(date, "%s", strSendMeg);
//						len = send(sockConn, date, (1024 * 100) - 1, 0);
//						//int ret = WSAGetLastError();
//						//CString Ret;
//						//Ret.Format(_T("%s"), ret);
//						//AfxMessageBox(Ret);
//					}
//					else
//					{
//						date = new char[sendDataLen];
//						memset(date, 0, sendDataLen);
//						strSendMeg.Format(_T("%s"), strSendMeg.Mid(total, dataFileLen - total));
//						sprintf(date, "%s", strSendMeg);
//						len = send(sockConn, date, sendDataLen - 1, 0);
//						//int ret = WSAGetLastError();
//						//CString Ret;
//						//Ret.Format(_T("%s"), ret);
//						//AfxMessageBox(Ret);
//						if (len > 0)
//						{
//						}
//						else
//						{
//							////tDlg->StopSend();
//							tDlg->ShowMessage(BLUE, _T("TV socket未连接,发送数据失败!"), 0);
//							tDlg->m_ban1 += _T("自动重新连接\r\n");
//							tDlg->ShowResult(BLUE, tDlg->m_ban1, 0);
//							//tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//							boolScanDataOK = TRUE;
//							boolTestOK = TRUE;
//							closesocket(sockConn);//关闭套接字
//							break;
//						}
//					}
//					Sleep(100);
//					total += len;
//					strShowMessage.Format(_T("发送数据%s"), strSendMeg);
//					tDlg->WriteLogMessage(3, strShowMessage);
//					if (date != NULL)
//					{
//						delete[]date;
//						date = NULL;
//					}
//				}
//			}
//
//			Sleep(100);
//			int nNetTimeout = intTimeOut * 1000;//设置接收超时
//			setsockopt(sockConn, SOL_SOCKET, SO_RCVTIMEO, (char *)&nNetTimeout, sizeof(int));
//			memset(recvBuf, 0, sizeof(recvBuf));
//			strRecvMeg.Format(_T(""));
//			len = recv(sockConn, recvBuf, 100, 0);//接收第一次客户端回传的数据
//			if (len > 0)
//			{
//				strRecvMeg.Format(_T("%s"), recvBuf);
//				CString Freturn = _T("ACK_OK");
//				CString Freturn2 = _T("DEVICE_ID");
//				CString Freturn3 = _T("PID");
//				CString Freturn4 = _T("DEVICE_SN");
//
//				CString strcut;
//				if (-1 == strRecvMeg.Find(Freturn))//若回传数据没有ACK_OK就执行错误显示并断开网络连接
//				{
//					////tDlg->StopSend();
//					tDlg->ShowMessage(RED, _T("TV未回发ACK_OK数据"), 0);
//					tDlg->m_ban1 += _T("BURN:NG\r\n");
//					tDlg->ShowResult(RED, tDlg->m_ban1, 0);
//					tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//					boolScanDataOK = false;
//					boolTestOK = FALSE;
//					break;
//				}
//				if (-1 != strRecvMeg.Find(Freturn2))
//				{
//					strcut = strRecvMeg.Mid(17);    //获取Device ID名
//					int n = strcut.Find(_T(","));
//					ID = strcut.Left(n);
//					//					ID = "sugamo";
//					strcut = strcut.Mid(n + 1);
//
//				}
//				if (-1 != strRecvMeg.Find(Freturn3))
//				{
//					CString getstrpid;
//					strcut = strcut.Mid(4);
//					int n = strcut.Find(_T(","));
//					getstrpid = strcut.Left(n);
//					PID = NetflixComandExplain(getstrpid);
//				}
//				else
//				{
//					PID = _T("4KODM");
//				}
//
//				if (-1 != strRecvMeg.Find(Freturn4))
//				{
//					ISdeviceSN = true;
//					DEVICESN = strRecvMeg.Right(10);
//				}
//				CString str;
//				//				str = Freturn + _T("\r\n") + _T("正在从MES获取KEY文件...");
//				//				tDlg->ShowMessage(BLUE, str, 0);
//				strShowMessage.Format(_T("接收回发%s"), strRecvMeg);
//				tDlg->WriteLogMessage(4, strShowMessage);
//				boolScanDataOK = false;
//				boolTestOK = FALSE;
//
//			}
//			else
//			{
//				////tDlg->StopSend();
//				tDlg->ShowMessage(BLUE, _T("接收TV第一次回传数据超时！"), 0);
//				strShowMessage.Format(_T("接收TV第一次回传数据超时！"));
//				tDlg->WriteLogMessage(4, strShowMessage);
//				tDlg->m_ban1 += _T("接收超时,自动重新连接\r\n");
//				tDlg->ShowResult(BLUE, tDlg->m_ban1, 0);
////				tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//				//tDlg->ShowResult(RED,_T("NG"),0);
//				boolScanDataOK = TRUE;
//				boolTestOK = TRUE;
//				closesocket(sockConn);//关闭套接字
//				break;
//			}
//
//#ifdef OPENBURNKEY
//
//			//*************************************在这里添加烧key的代码**************************************************
//			CString getkeymsg = _T("");
//			CString DirectoryName = _T("");
//			CString getkeyresult;
//			//			ID="bangbae";
//
//			GetCurrentDirectory(300, KeyFilePath.GetBuffer(300));  //取得当前运行路径
//			KeyFilePath.ReleaseBuffer();
//			DirectoryName = strLotSN;
//			if (DirectoryName.Find("/") != -1)
//			{
//				DirectoryName.Replace("/", "_");
//			}
//			KeyFilePath = KeyFilePath + "\\" + DirectoryName;
//			if (DeviceIDData != ID || PIDData != PID)
//			{
//				////tDlg->StopSend();
//				strShowMessage.Format(_T("板卡中读出的DeviceID:%s或者PID:%s与KeyOrder文件中不符！请检查后重新烧录"), ID, PID);
//				tDlg->ShowMessage(RED, strShowMessage,0);
//				AfxMessageBox(strShowMessage);
//				tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);					
//				boolScanDataOK = false;
//			    boolTestOK = FALSE;
//				tDlg->WriteLogMessage(5, strShowMessage);
//				closesocket(sockConn);//关闭套接字
//			    break;
//			}
//
////******************此处为从keylog.txt中读取key名字和路径的函数**********************
//			m_dwPos = 0;
//			CString m_id;
//			CString strline;//定义一个变量用于接收读取的一行内容
//			CStdioFile file;//定义一个CStdioFile类的对象 file
//			CString strKeylogname;//定义一个变量用于接收读取的一行内容
//			CString KeyFileName("");     //Key name
//			CString KeyFilePath_Name("");     //Key name
//			CString m_strKeylog; //Keylog文件
//
//
//			strKeylogname.Format(_T("%s.txt"), strLotSN);
//			if (strKeylogname.Find("/") != -1)
//			{
//				strKeylogname.Replace("/", "_");
//			}
//			m_strKeylog = KeyFilePath + "\\" + strKeylogname;///Keylog文件全路径
//		//	m_strKeylog += "\\FUN201005100419150102020.txt";//基板测试修改，写死文件名
//		//	AfxMessageBox(m_strKeylog);
//
//			if (!PathFileExists(m_strKeylog)) {
//				////tDlg->StopSend();
//				tDlg->ShowMessage(RED, _T("右板未找到从MES获取的Keylog文件！"), 0);
//				tDlg->WriteLogMessage(6, _T("右板未找到从MES获取的Keylog文件！"));
//				tDlg->m_ban1 += _T("MES:NG");
//				tDlg->ShowResult(RED, tDlg->m_ban1, 0);
//				tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//				boolTestOK = FALSE;
//				boolScanDataOK = false;
//				closesocket(sockConn);//关闭套接字
//				break;
//			}
//			Sleep(100);
//			BOOL flag = file.Open(m_strKeylog, CFile::modeRead);//open函数需要传两个参数，前一个是文件路径，后一个是文件的打开模式
//			if (flag == FALSE)
//			{
//				////tDlg->StopSend();
//				AfxMessageBox("右板从MES获取的Keylog文件打开失败！");
//				strShowMessage.Format(_T("右板从MES获取的Keylog文件打开失败！"));
//				tDlg->WriteLogMessage(6, strShowMessage);
//				tDlg->m_ban1 += _T("BURNKEY:NG");
//				tDlg->ShowResult(RED, tDlg->m_ban1, 0);
//				tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//				boolScanDataOK = false;
//				boolTestOK = FALSE;
//				closesocket(sockConn);//关闭套接字
//				break;
//			}
//			else {//测试时加的
//				strShowMessage.Format(_T("右板从MES获取的Keylog文件打开成功！"));
//				tDlg->WriteLogMessage(6, strShowMessage);
//				file.Seek(m_dwPos, CFile::begin);
//				//int N;
//				//N = 0;
//				while (file.ReadString(strline) != FALSE)
//				{
//					//CString line;
//					//line.Format("strline:%s", strline);
//					//AfxMessageBox(line);
//
//					//m_dwPos = file.GetPosition();//获取当前文件指针
//					//m_id = strtok(strline.GetBuffer(0), "\n");//分隔文件数据，取不同keyname
//					m_id = strline;
//
//					if (-1 != m_id.Find(_T("!")) || -1 != m_id.Find(_T(",")) || -1 != m_id.Find(_T("->")) || -1 != m_id.Find(_T("1,")) || -1 != m_id.Find(_T("0,")))
//					{
//						//CString mid;
//						//mid.Format("m_id:%s", m_id);
//						//AfxMessageBox(mid);
//						getkeyresult = m_id.Left(1);
//						if (getkeyresult != "1")
//						{
//							//tDlg->StopSend();
//							tDlg->ShowMessage(BLUE, _T("右板接收KEY文件失败，请检查数据库预置情况"), 0);
//							strShowMessage.Format(_T("右板接收KEY文件失败，请检查数据库预置情况"));
//							AfxMessageBox(_T("右板接收KEY文件失败，请检查数据库预置情况"));
//							tDlg->WriteLogMessage(7, strShowMessage);
//							tDlg->m_ban1 += _T("GETKEY:NG");
//							tDlg->ShowResult(RED, tDlg->m_ban1, 0);
//							tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//							boolScanDataOK = false;
//							boolTestOK = FALSE;
//							IsSendkeyOK = FALSE;
//							break;
//						}
//						else
//						{
//							tDlg->ShowMessage(BLUE, _T("右板接收KEY文件成功,\r\n等待TV烧录结果..."), 0);
//							strShowMessage.Format(_T("右板接收KEY文件成功,等待TV烧录结果..."));
//							tDlg->WriteLogMessage(7, strShowMessage);
//							break;
//						}
//						
//					}
//
//					char *pStr = m_id.GetBuffer(m_id.GetLength()); //取得str对象的原始字符串
//					int nBufferSize = MultiByteToWideChar(CP_UTF8, 0, pStr, -1, NULL, 0); //取得所需缓存的多少
//					wchar_t *pBuffer = (wchar_t*)malloc(nBufferSize * sizeof(wchar_t));//申请缓存空间
//					MultiByteToWideChar(CP_UTF8, 0, pStr, -1, pBuffer, nBufferSize * sizeof(wchar_t));//转码
//					CString KEYNAME("");
//					KeyFileName = pStr;
//					KeyFilePath_Name = pStr;
//					if (-1 != KeyFileName.Find("?"))
//					{
//						KeyFileName = KeyFileName.Mid(1);
//					}
//					//	    file.Close();
//
//
//					//*************************传输keyname、MD5和key文件************************************
//					KeyFilePath_Name = KeyFilePath + "\\" + KeyFileName;//8.13更改，增加以流水号为名的文件夹放keylog和keyname
//
//					if (!PathFileExists(KeyFilePath_Name)) {
//						CString CheckFileExit;
//						////tDlg->StopSend();
//						CheckFileExit.Format(_T("右板未找到从MES获取的%s文件！\r\n请检查Log.txt和Key文件"), KeyFilePath_Name);
//						AfxMessageBox(_T("右板未找到从MES获取的%s文件！\r\n请检查Log.txt和Key文件"));
//						tDlg->ShowMessage(RED, CheckFileExit, 0);
//						tDlg->WriteLogMessage(8, CheckFileExit);
//						tDlg->m_ban1 += _T("BURNKEY:NG");
//						tDlg->ShowResult(RED, tDlg->m_ban1, 0);
//						tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//						boolScanDataOK = false;
//						boolTestOK = FALSE;
//						IsSendkeyOK = FALSE;
//						break;
//					}
//					fpkey1 = tDlg->OpenKeyFile(KeyFilePath_Name);
//
//					char sendData[BUFSIZ];
//
//					CString strSendName;
//					strSendName = KeyFileName;
//					strShowMessage.Format(_T("从MES回传的log文件获取到文件名:%s"), strSendName);
//					tDlg->WriteLogMessage(8, strShowMessage);
//					int nCount;
//					CString TestDevID;
//					if (-1 != KeyFileName.Find(_T("KeyBox_")))
//					{
//						int m = strSendName.Find(_T("_"));
//						CString TestDevID;
//						TestDevID = strSendName.Mid(m + 1);
//						int n = TestDevID.Find(_T("_"));
//						TestDevID = TestDevID.Left(n);
//						if (TestDevID != ID)
//						{
//							////tDlg->StopSend();
//							AfxMessageBox(_T("WidewineKEY或KeyMasterKEY预置错误，请检查"));
//							strShowMessage.Format(_T("WidewineKEY或KeyMasterKEY预置错误，请检查"));
//							tDlg->WriteLogMessage(9, strShowMessage);
//							tDlg->ShowMessage(RED, strShowMessage, 0);
//							tDlg->m_ban1 += _T("BURNKEY:NG");
//							tDlg->ShowResult(RED, tDlg->m_ban1, 0);
//							tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//							boolScanDataOK = false;
//							boolTestOK = FALSE;
//							IsSendkeyOK = FALSE;
//							break;
//						}
//					}
//					//*******************MD5校验*********************
//					MD5 md5;
//					CString strSendMD5("");
//					CString SendMD5("");
//					md5.reset();
//					md5.update(ifstream(KeyFilePath_Name, ios::binary));
//					SendMD5.Format("%s", md5.toString());
//					strSendMD5 = SendMD5.Left(32);
//					strShowMessage.Format(_T("KEY文件log:工具生成MD5:%s"), strSendMD5);
//					tDlg->WriteLogMessage(10, strShowMessage);
//
//					CString strSendNameaMD5;
//					strSendNameaMD5 = strSendName + ",MD5:" + strSendMD5;
//					sprintf(sendData, "%s", strSendNameaMD5);
//					//		date = new char[sendDataLen];
//					//		memset(date,0,sendDataLen);
//					//***********************************************
//					Sleep(100);
//					len = send(sockConn, sendData, strlen(sendData), 0);
//					if (len > 0)
//					{
//						strShowMessage.Format(_T("KEY文件log:已发送文件名和MD5:%s"), strSendNameaMD5);
//					}
//					else
//					{
//						////tDlg->StopSend();
//						strShowMessage.Format(_T("KEY文件log:发送文件名和MD5失败"));
//						tDlg->m_ban1 += _T("BURNKEY:NG");
//						tDlg->ShowResult(RED, tDlg->m_ban1, 0);
//						tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//						boolScanDataOK = false;
//						boolTestOK = FALSE;
//						IsSendkeyOK = FALSE;
//						break;
//					}
//					tDlg->WriteLogMessage(11, strShowMessage);
//					memset(recvBuf, 0, sizeof(recvBuf));
//					strRecvMeg.Format(_T(""));
//
//					//CString strN;
//					//strN.Format("%i", N);
//					//AfxMessageBox(strN);
//					Sleep(100);
//					int nNetTimeout = intTimeOut * 1000;//设置接收超时
//					setsockopt(sockConn, SOL_SOCKET, SO_RCVTIMEO, (char *)&nNetTimeout, sizeof(int));
//					int ret = recv(sockConn, recvBuf, RECVLEN, 0);   //这里TV端返回的recvBuf要为RECIVE_NAME_MD5
//					strRecvMeg.Format(_T("%s"), recvBuf);
//					if (strRecvMeg == "RECIVE_NAME_MD5")
//					{
//						strShowMessage.Format(_T("KEY文件log:TV已收到文件名和MD5码"));
//						tDlg->WriteLogMessage(12, strShowMessage);
//						strShowMessage.Format(_T("TV已收到文件名和MD5码"));
//						tDlg->ShowMessage(GREEN, strShowMessage, 0);
//						//N++;
//					}
//					else
//					{
//						////tDlg->StopSend();
//						strShowMessage.Format(_T("KEY文件log:TV未回复RECIVE_NAME_MD5"));
//						tDlg->WriteLogMessage(12, strShowMessage);
//						strShowMessage.Format(_T("TV未回复RECIVE_NAME_MD5"));
//						tDlg->ShowMessage(RED, strShowMessage, 0);
//						tDlg->m_ban1 += _T("BURNKEY:NG");
//						tDlg->ShowResult(RED, tDlg->m_ban1, 0);
//						tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//						boolScanDataOK = false;
//						boolTestOK = FALSE;
//						IsSendkeyOK = FALSE;
//						break;
//					}
//					Sleep(100);
//					//sendData[BUFSIZ]=NULL;
//					memset(sendData, 0, sizeof sendData);
//					while ((nCount = fread(sendData, 1, BUFSIZ, fpkey1)) > 0)
//					{
//
//						len = send(sockConn, sendData, nCount, 0);                           //发送key文件
//						CString ncount;
//						ncount.Format(_T("%i"), len);
//						//AfxMessageBox(ncount);
//					}
//
//					Sleep(100);
//					//		send(sockConn, over, BUFSIZ, 0);//发送结束字符给TV
//					fclose(fpkey1);
//					memset(recvBuf, 0, sizeof(recvBuf));
//					strRecvMeg.Format(_T(""));
//					recv(sockConn, recvBuf, 100, 0);//TV检测MD5结果
//					strRecvMeg.Format(_T("%s"), recvBuf);
//					CString MD5RESULT_OK = _T("MD5_OK");
//					if (-1 != strRecvMeg.Find(MD5RESULT_OK))//若回传数据没有OK就执行错误显示并断开网络连接
//					{
//						tDlg->ShowMessage(GREEN, _T("MD5校验成功"), 0);
//						strShowMessage.Format(_T("MD5校验成功"));
//						tDlg->WriteLogMessage(13, strShowMessage);
//
//					}
//					else
//					{
//						////tDlg->StopSend();
//						tDlg->ShowMessage(RED, _T("MD5校验失败，请重新扫描数据"), 0);
//						tDlg->m_ban1 += _T("BURNKEY:NG");
//						tDlg->ShowResult(RED, tDlg->m_ban1, 0);
//						tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//						boolScanDataOK = false;
//						boolTestOK = FALSE;
//						IsSendkeyOK = FALSE;
//						strShowMessage.Format(_T("MD5校验失败"));
//						tDlg->WriteLogMessage(13, strShowMessage);
//						break;
//					}
//				}
//			}
//			//*********************************************烧key代码结束************************************************************
//#endif // OPENBURNKEY
//			if (!IsSendkeyOK)//sendkey过程中出错直接跳出
//			{
//				break;
//			}
//			CString strSendlastMeg = _T("");
//			//int nNetTimeout=5000;//设置接收超时5秒
//			nNetTimeout = intTimeOut * 1000;//设置接收超时
//			setsockopt(sockConn, SOL_SOCKET, SO_RCVTIMEO, (char *)&nNetTimeout, sizeof(int));
//			memset(recvBuf, 0, sizeof(recvBuf));
//			strRecvMeg.Format(_T(""));
//			Sleep(100);
//			len = recv(sockConn, recvBuf, RECVLEN, 0);//暂定阻塞接收客户端的回传测试数据
//			if (len > 0)
//			{
//				strRecvMeg.Format(_T("%s"), recvBuf);
//				bo_Result = tDlg->StringAnalysis(strRecvMeg, 1);//解析回传数据
//				strShowMessage.Format(_T("接收回传的测试数据%s,通道测试结果%d"), strRecvMeg, bo_Result);
//				tDlg->WriteLogMessage(14, strShowMessage);
//				if (1)//(!(tDlg->m_strReTest.IsEmpty()))
//				{
//					//					strSendMeg.Format(_T("(KEYTEST:OK)"));//测试按键
//					//				}else
//					//				{
//					strSendMeg.Format(_T("(KEYTEST:NG)"));//不测试按键
//				}
//				//发送是否测试按键的协议 send
//				dataFileLen = strSendMeg.GetLength() + 1;
//				date = new char[dataFileLen];
//				memset(date, 0, dataFileLen);
//				sprintf(date, "%s", strSendMeg);
//				len = send(sockConn, date, dataFileLen - 1, 0);
//				if (len > 0)
//				{
//					//tDlg->m_strSNData.Empty();
//					//tDlg->m_strMACData.Empty();
//					//tDlg->m_strDEVKEYData.Empty();
//					strShowMessage.Format(strSendMeg);
//					strShowMessage.Format(_T("发送测试按键的命令成功%s"), strSendMeg);
//					tDlg->WriteLogMessage(15, strShowMessage);
//				}
//				if (date != NULL)
//				{
//					delete[]date;
//					date = NULL;
//				}
//				tDlg->GetDlgItem(IDC_EDT_BAN2)->ShowWindow(SW_SHOW);
//				if (bo_Result)//若无测试失败项则发送OK并断开socket连接
//				{
//					//retestNum = 1;
//					tDlg->m_ban1 = _T("KEY传输OK");
//					tDlg->ShowResult(GREEN, tDlg->m_ban1, 0);
//					tDlg->WriteResultMES(LotSN, "PASS", "PASS", 1);
//					strSendlastMeg.Format(_T("(OK)(JUMP:%s)"), strCheckMeg);
//					strShowMessage.Format(_T("PASS"));
//					tDlg->WriteLogMessage(16, strShowMessage);
//					tDlg->ShowMessage(GREEN, _T("延时等待\r\nTV处理文件中..."), 0);
//					int deley1 = deley * 1000;
//					Sleep(deley1);
//					tDlg->ShowPass(1);
//					tDlg->ShowMessage(GREEN, _T("烧录成功"), 0);
//					Burnresult = true;
//					boolScanDataOK = false;
//					boolTestOK = FALSE;
//				}
//				else
//				{
//					////tDlg->StopSend();
//					//retestNum = 1;
//					tDlg->m_ban1 += _T("BURN:NG\r\n");
//					tDlg->ShowResult(RED, tDlg->m_ban1, 0);
//					strSendlastMeg.Format(_T("(NG)(JUMP:%s)"), strCheckMeg);
//					tDlg->ShowMessage(RED, _T("烧录有NG项"), 0);
//					strShowMessage.Format(_T("NG"));
//					tDlg->WriteLogMessage(16, strShowMessage);
//					Burnresult = false;
//					tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//					boolScanDataOK = false;
//					boolTestOK = FALSE;
//					break;
//				}
//				Sleep(100);
//				dataFileLen = strSendlastMeg.GetLength() + 1;
//				date = new char[dataFileLen];
//				memset(date, 0, dataFileLen);
//				sprintf(date, "%s", strSendlastMeg);
//				len = send(sockConn, date, dataFileLen - 1, 0);
//				if (len > 0)
//				{
//					strShowMessage.Format(strSendlastMeg);
//					strShowMessage.Format(_T("最后发送测试的结果%s"), strSendlastMeg);
//					tDlg->WriteLogMessage(17, strShowMessage);
//				}
//
//				Sleep(500);
//				if (date != NULL)
//				{
//					delete[]date;
//					date = NULL;
//				}
//			}
//			else
//			{
//				////tDlg->StopSend();
//				tDlg->ShowMessage(RED, _T("接收TV烧录结果超时！"), 0);
//				//				tDlg->ShowResult(RED,_T("NG"),0);
//				tDlg->m_ban1 += _T("BURN:NG\r\n");
//				tDlg->ShowResult(RED, tDlg->m_ban1, 0);
//				tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//				strShowMessage.Format(_T("接收TV烧录结果超时！"));
//				tDlg->WriteLogMessage(14, strShowMessage);
//				strShowMessage.Format(_T("最后发送测试的结果%s"), strSendlastMeg);
//				tDlg->WriteLogMessage(15, strShowMessage);
//				Burnresult = false;
//				boolScanDataOK = FALSE;
//				boolTestOK = FALSE;
//				break;
//			}
//
//			tDlg->selectmode();
//			int Exitcount = 1;
//			if (Burnresult)
//			{
//				if (booldanban)
//				{
//					if (!QGcontrol)
//					{
//						//tDlg->StopSend();
//					}
//					tDlg->OnStopTimer();
//					Burnresult = false;
//
//				}
//				else
//				{
//					if (tDlg->IsResultOK(Burnresult, 1))
//					{
//						Burnresult = false;
//						tDlg->ShowMessage(GREEN, _T("气缸抬起"), 0);
//
//					}
//					else
//					{
//						if (showwait)
//						{
//							tDlg->ShowMessage(GREEN, _T("等待左板..."), 0);
//							showwait = 0;
//						}
//						/*							Sleep(1000);
//													Exitcount++;
//													if (Exitcount > deley)
//													{
//														tDlg->ShowMessage(GREEN, _T("等待左板超时"), 0);
//														break;
//													}	*/
//					}
//
//				}
//
//			}
//			//tDlg->OnStopTimer();
//			
//			}
//			sockConn = -1;
//			IsSendkeyOK = TRUE;			
//			closesocket(sockConn);
//			//shutdown(sockConn, 1);
//			
//			
//		}
//			//closesocket(sockSrv);//关闭套接字
//		WSACleanup();
//		//sockConn = -1;
//	//}
//	return NULL;
//}
BOOL CCOMMDlg::StringAnalysis1(CString strTVToPC,int nTime)         
{
	CString strPCToTV("");
	CString strTestRet("");
	CString strTestMessage("");
	CString strCutStr("");
	CString strShowMessage("");
	CString strKeyMessage("");
	BYTE b_KeyNum=0x00;
	BOOL bo_Reulst = true;
	int findAddr = 0, findKuoHaoAddr = 0;
	int PCToTVLenStrLen = 0,TVToPCLenStrLen = 0;
	TVToPCLenStrLen = strTVToPC.GetLength();

	if((strTVToPC == _T("(_OK)"))||(strTVToPC == _T("(_NG)"))||(strTVToPC == _T("")))
	{
		MessageBox(_T("TV数据反馈错误，请告知对应工程师！"));
		exit(0);
	}
	while(true)
	{
		if(1==nTime)//若nTime==1 则发送配置文件数据
			strPCToTV = SendData();
		else//若nTime==2 则对按键结果进行获取
		    strPCToTV = SendAgainData();
		if(strPCToTV=="")//已到最后数据立即跳出循环
		{
			break;
		}
		PCToTVLenStrLen = strPCToTV.GetLength();
		findAddr = strTVToPC.Find(strPCToTV);//对发送的测试进行分析显示
		if(-1 !=findAddr)
		{
			strTestMessage = strTVToPC.Mid(findAddr+PCToTVLenStrLen,3);
			if(strTestMessage=="_OK")
			{
				if((-1!=strPCToTV.Find(_T("KEY")))&&1!=nTime)
				{
					bo_Reulst = false;
					//按键处理显示
//					bo_Reulst = KeyStringAnalysis(strPCToTV);
					if(bo_Reulst)
						return bo_Reulst;
				}else
				{
					if((_T("WIFI")==strPCToTV)&&(MAC_WIFI==strWriteMeg))
					{
						int addNum = strTVToPC.Find(strPCToTV);
						CString strMAC = strTVToPC.Mid(4+addNum+strPCToTV.GetLength(),17);
						if(!strMACMeg.Compare(strMAC.Mid(0,strMACMeg.GetLength())))
						{
							b_WifiMac = true;
							sprintf(MacEth,"%s",strMAC);
							m_list.SetItemText(0,5,(CString) strMAC);
							/*if(b_WifiMac&&b_emmcID)
							{
								BOOL bo_Reulst1 = FALSE;
								bo_Reulst1=WriteResultMES(strMAC,2);
								if (!bo_Reulst1)
								{
									ShowTestItems(strPCToTV,_T("NG"));
									return bo_Reulst1;
								}
							}*/
//							ShowTestItemsOK(strPCToTV,_T("OK"));
							ShowInfo(strPCToTV+_T("OK"),4);
						}else
						{
//							ShowTestItems(strPCToTV,_T("NG"));
							ShowInfo(strPCToTV+_T("NG"),4);
							ShowMessage1(RED,_T("WIFI MAC校验失败！"),2000);
						}
						
					}else
					{
//						ShowTestItemsOK(strPCToTV,_T("OK"));
						ShowInfo(strPCToTV+_T("OK"),4);
					}
				}
				continue;
			}else if(strTestMessage=="_NG")
			{
				bo_Reulst = false;
				ShowInfo(strPCToTV + _T(":NG"), 4);
//				ShowTestItems(strPCToTV,_T("NG"));
				//strTestRet.Format(_T("%s(%s)"),strTestRet,strPCToTV);
				/*if(-1 !=strPCToTV.Find(_T("KEY")))
				{
					strKeyMessage.Format(_T("%s\r\n%s"),strKeyMessage,strPCToTV);
				}*/
			}else 
			{
				strCutStr = strTVToPC.Mid(findAddr,TVToPCLenStrLen-findAddr);
				findAddr = strCutStr.Find(')');
				strTestMessage = strCutStr.Mid(0,findAddr);
				if(-1!=strTestMessage.Find(m_strSNData1.MakeLower())&&!(m_strSNData1.IsEmpty()))
				{
					ShowInfo(strPCToTV+_T(":OK"),4);
					sprintf(CusSNth,"%s",m_strSNData1);
				}else if(-1!=strTestMessage.Find(m_strSNData1.MakeUpper())&&!(m_strSNData1.IsEmpty()))
				{
					ShowInfo(strPCToTV+_T(":OK"),4);
					sprintf(CusSNth,"%s",m_strSNData1);
				}else if(-1!=strTestMessage.Find(m_strMACData1.MakeLower())&&!(m_strMACData1.IsEmpty()))
				{
					ShowInfo(strPCToTV+_T(":OK"),4);
					sprintf(MacEth,"%s",m_strMACData1);
				}else if(-1!=strTestMessage.Find(m_strMACData1.MakeUpper())&&!(m_strMACData1.IsEmpty()))
				{
					ShowInfo(strPCToTV+_T(":OK"),4);
					sprintf(MacEth,"%s",m_strMACData1);
                }else if(-1!=strTestMessage.Find(m_strDEVKEYData1)&&!(m_strMACData1.IsEmpty())&&!(m_strDEVKEYData1.IsEmpty()))   //DEVKEY TV返回结果分析
				{
					ShowInfo(strPCToTV+_T(":OK"),4);
				}
				else if (-1 != strTestMessage.Find(strBuildTime) && -1 != strTestMessage.Find(strSWVersion) && !(strBuildTime.IsEmpty()) && !(strSWVersion.IsEmpty()))
				{
					ShowInfo(strPCToTV+_T(":OK"),4);
				}else if(_T("EMMCID")==strPCToTV)              //TV返回EmmcID
				{
					b_emmcID = true;
					strTestMessage = strTestMessage.Mid(strPCToTV.GetLength()+1,strTestMessage.GetLength()-strPCToTV.GetLength()+1);
					sprintf(EmmcId,"%s",strTestMessage);

					/*if(b_WifiMac&&b_emmcID)
					{
						BOOL bo_Reulst1 = FALSE;
						bo_Reulst1=WriteResultMES(strTestMessage,2);
						if (!bo_Reulst1)
						{
							ShowTestItems(strPCToTV,_T("NG"));
							return bo_Reulst1;
						}
					}*/
//					ShowTestItemsOK(strPCToTV,_T("OK"));
				}

				else 
				{
#ifdef NO_FACTORY_TEST
#else 
#ifdef WRITE_MAC
					bo_Reulst = false;
					ShowInfo(strPCToTV + _T(":NG"), 4);
//					ShowTestItems(strPCToTV,_T("NG"));
					
#else
					if(_T("TEST_MAC")==strPCToTV)//外购板卡MAC单独处理
					{
						int addNum = strTestMessage.Find(strPCToTV);
						if(-1!=addNum)
						{
							CString strMAC = strTestMessage.Mid(1+addNum+strPCToTV.GetLength(),17);
							m_list.SetItemText(0,3, (CString) strMAC);
							if(!strMACMeg.Compare(strMAC.Mid(0,strMACMeg.GetLength())))
							{
								BOOL bo_MacRead = false;
								bo_MacRead = WriteResultMES(strMAC,1);//对外购板卡的MAC进行上传MES数据库
								if(bo_MacRead)
								{
									ShowTestItemsOK(strPCToTV,"OK");
								}
								else
								{
									bo_Reulst = false;
									ShowTestItems(strPCToTV,_T("NG"));
								}
							}else //验证失败
							{
								bo_Reulst = false;
								ShowTestItems(strPCToTV,_T("NG"));
								ShowMessage1(RED,_T("MAC校验失败！"),1000);
							}
						}else
						{
							bo_Reulst = false;
							ShowTestItems(strPCToTV,_T("NG"));
						}
					}else
					{
						bo_Reulst = false;
						ShowTestItems(strPCToTV,_T("NG"));
					}
#endif
#endif
					//strTestRet.Format(_T("%s(%s)"),strTestRet,strPCToTV);
				}

			}

		}

	}
	//if((1==nTime)&&(strKeyMessage!="")),
	if(m_strReTest.IsEmpty())
	{
		m_strReTest.Format(_T("%s"),strKeyMessage);
		n_KeyNum= b_KeyNum;
	}
	if(!(strKeyMessage.IsEmpty()))
	{
		//strShowMessage.Format(_T("请按按键\n"));
		//ShowMessage1(BLUE,strShowMessage,0);
	}
	return bo_Reulst;
}
//UINT SocketServerinit1(LPVOID lpParam)          //左板socket
//{
//		CCOMMDlg *tDlg = (CCOMMDlg*)lpParam;
//		CString strShowMessage("");
//
//		WORD wVersionRequested;
//		WSADATA wsaData;
//		int err;
//		int socklen1 = sizeof(SOCKADDR);
//		char rxdata[1024]; //设置BYTE数组 An 8-bit integerthat is not signed.
//		memset(rxdata, 0, sizeof(rxdata));
//		wVersionRequested = MAKEWORD(2, 2);
//		err = WSAStartup(wVersionRequested, &wsaData);
//		if (err != 0)
//		{
//			return NULL;
//		}
//		if (LOBYTE(wsaData.wVersion) != 2 || HIBYTE(wsaData.wHighVersion) != 2)
//		{
//			WSACleanup();
//			return NULL;
//		}
//		sockSrv1 = socket(AF_INET, SOCK_STREAM, 0);
//		//addrSrv1.sin_addr.S_un.S_addr = htonl(INADDR_ANY);  //INADDR_ANY 本机地址
//		addrSrv1.sin_addr.S_un.S_addr = inet_addr("172.18.14.180");
//		addrSrv1.sin_family = AF_INET;
//		addrSrv1.sin_port = htons(6001);						//端口号
//		if (bind(sockSrv1, (SOCKADDR*)&addrSrv1, sizeof(addrSrv1)) == -1)  //绑定端口号
//		{
//			exit(1);
//		}
//		listen(sockSrv1, 1);
////		strShowMessage.Format(_T("数据待检测"));
////		tDlg->ShowMessage1(BLUE, strShowMessage, 0);
//		char recvBuf[RECVLEN];
//		int len = 0;
//		int dataFileLen = 0;
//		int sendDataLen = 0;
//		int retestNum = 1;
//		int color = BLUE;
//		int total = 0;
//		char *date = NULL;
//		CString strModel("");
//		CString strSendMeg("");
//		CString strRecvMeg("");
//		//CString strRecvRut("");
//		CString strShowResult("");
//		CString ID("");
//		CString PID1("");
//		BOOL bo_Result = TRUE;
//		BOOL bo_KeyResult = TRUE;
//		BOOL boolNetIsOK1 = TRUE;
//
//		BOOL IsSendkeyOK1 = TRUE;
//		
//		int logNum = 0;
//		sockConn1 = -1;
//		int showwait1 = 1;
//		Burnresult1 = false;		
//		int num = 5;
//		while (true)
//		{
//			while (boolScanDataOK1&&boolTestOK1)
//			{
//				tDlg->ShowMessage1(BLUE, _T("等待TV连接"), 0);
//				//while (true) {
//				//	//num--;
//				sockConn1 = accept(sockSrv1, (SOCKADDR*)&addrClient1, &socklen1);//阻塞等待客户端来连
//				//tDlg->ShowMessage1(RED, _T("TV socket未连接!"), 0);
//					if (sockConn1 == 4294967295)
//					{
//						closesocket(sockConn1);
//						continue;
//						
//					}
//				//	Sleep(1000);
//				//}
//				strShowMessage.Format(_T("172.18.14.179网络连接成功"));
//				tDlg->ShowMessage1(BLUE, strShowMessage, 0);
//				IntoBurn1 = TRUE;
//				for (int i = 1; i < 18; i++) {
//					tDlg->WriteLogMessage14(i, _T(""));
//				}
//				strShowMessage.Format(_T("172.18.14.179网络连接成功！测试次数%d"), retestNum);
//				tDlg->WriteLogMessage14(1, strShowMessage);
//				//tDlg->OnStartTimer();
//				//if((_T("MAC") == strWriteMeg)&&(1==retestNum))//根据下拉选择框选择是否烧录到电视的数据信息 
//				if (_T("MAC") == strWriteMeg)
//					strModel.Format(_T("(MAC:%s)"), tDlg->m_strMACData1);
//				//else if((_T("SN/MAC") == strWriteMeg)&&(1==retestNum))
//				else if ((_T("SN/MAC") == strWriteMeg) || (MAC_WIFI == strWriteMeg))
//					strModel.Format(_T("(MAC:%s)(SN:%s)"), tDlg->m_strMACData1.MakeLower(), tDlg->m_strSNData1);
//				else if (_T("SN/MAC/DEVKEY") == strWriteMeg)
//					strModel.Format(_T("(MAC:%s)(SN:%s)(DEVICEKEY:%s)"), tDlg->m_strMACData1.MakeLower(), tDlg->m_strSNData1, tDlg->m_strDEVKEYData1);
//				else if (_T("MAC/CustomerSN") == strWriteMeg)
//					strModel.Format(_T("(MAC:%s)(SN:%s)"), tDlg->m_strMACData1.MakeLower(), tDlg->m_strSNData1);
//				else
//					strModel.Format(_T(""));
//				if (date != NULL)
//				{
//					delete[]date;
//					date = NULL;
//				}
//				//if(1 ==retestNum)
//				strSendMeg.Format(_T("%s%s"), strModel, m_FileData);//将数据与测试项进行组合
//			//else if(2 ==retestNum)
//			//	strSendMeg.Format(_T("%s"),tDlg->m_strReTest);//仅发送重测数据
//				strShowMessage.Format(_T("获取得到MAC和SN/CustomerSN:%s"), strModel);
//				tDlg->WriteLogMessage14(2, strShowMessage);
//				dataFileLen = strSendMeg.GetLength();//获取发送报文长度
//				total = 0;
//				Sleep(100);
//				if (IntoBurn1)
//				{
//					while (dataFileLen > total)//主要是为大数据量发送做准备
//					{
//						sendDataLen = (dataFileLen - total) + 1;
//						if (sendDataLen >= 1024 * 100)
//						{
//							date = new char[(1024 * 100) + 1];
//							memset(date, 0, (1024 * 100) + 1);
//							strSendMeg.Format(_T("%s"), strSendMeg.Mid(total, 1024 * 100));
//							sprintf(date, "%s", strSendMeg);
//							len = send(sockConn1, date, (1024 * 100) - 1, 0);
//							//int ret = WSAGetLastError();
//							//CString Ret;
//							//Ret.Format(_T("%s"), ret);
//							//AfxMessageBox(Ret);
//						}
//						else
//						{
//							date = new char[sendDataLen];
//							memset(date, 0, sendDataLen);
//							strSendMeg.Format(_T("%s"), strSendMeg.Mid(total, dataFileLen - total));
//							sprintf(date, "%s", strSendMeg);
//							len = send(sockConn1, date, sendDataLen - 1, 0);
//							//int ret = WSAGetLastError();
//							//CString Ret;
//							//Ret.Format(_T("%s"), ret);
//							//AfxMessageBox(Ret);
//							if (len > 0)
//							{
//							}
//							else
//							{
//								//tDlg->//StopSend2();
//								tDlg->ShowMessage1(BLUE, _T("TV socket未连接,发送数据失败!"), 0);
//								tDlg->m_ban2 += _T("自动重新连接\r\n");
//								tDlg->ShowResult1(BLUE, tDlg->m_ban2, 0);
//								//tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
//								boolScanDataOK1 = TRUE;
//								boolTestOK1 = TRUE;
//								closesocket(sockConn1);//关闭套接字
//								break;
//							}
//						}
//						Sleep(10);
//						total += len;
//						strShowMessage.Format(_T("发送数据%s"), strSendMeg);
//						tDlg->WriteLogMessage14(3, strShowMessage);
//						if (date != NULL)
//						{
//							delete[]date;
//							date = NULL;
//						}
//					}
//
//				}
//				Sleep(100);
//				int nNetTimeout = intTimeOut * 1000;//设置接收超时
//				setsockopt(sockConn1, SOL_SOCKET, SO_RCVTIMEO, (char *)&nNetTimeout, sizeof(int));
//				memset(recvBuf, 0, sizeof(recvBuf));
//				strRecvMeg.Format(_T(""));
//				len = recv(sockConn1, recvBuf, 100, 0);//接收第一次客户端回传的数据
//				if (len > 0)
//				{
//					strRecvMeg.Format(_T("%s"), recvBuf);
//					CString Freturn = _T("ACK_OK");
//					CString Freturn2 = _T("DEVICE_ID");
//					CString Freturn3 = _T("PID");
//					CString Freturn4 = _T("DEVICE_SN");
//
//					CString strcut1;
//					if (-1 == strRecvMeg.Find(Freturn))//若回传数据没有ACK_OK就执行错误显示并断开网络连接
//					{
//						//tDlg->//StopSend2();
//						tDlg->ShowMessage1(RED, _T("TV未回发ACK_OK数据"), 0);
//						tDlg->m_ban2 += _T("BURN:NG\r\n");
//						tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
//						tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
//						boolTestOK1 = FALSE;
//						boolScanDataOK1 = FALSE;
//						break;
//					}
//
//					if (-1 != strRecvMeg.Find(Freturn2))
//					{
//						strcut1 = strRecvMeg.Mid(17);    //获取Device ID名
//						int n = strcut1.Find(_T(","));
//						ID = strcut1.Left(n);
//						/*				ID = "sugamo";*/
//						strcut1 = strcut1.Mid(n + 1);
//					}
//
//					if (-1 != strRecvMeg.Find(Freturn3))
//					{
//						CString getstrpid;
//						strcut1 = strcut1.Mid(4);
//						int n = strcut1.Find(_T(","));
//						getstrpid = strcut1.Left(n);
//						PID1 = NetflixComandExplain(getstrpid);
//					}
//					else
//					{
//						PID1 = _T("4KODM");
//					}
//
//					if (-1 != strRecvMeg.Find(Freturn4))
//					{
//						ISdeviceSN1 = true;
//						DEVICESN1 = strRecvMeg.Right(10);
//					}
//
//					CString str;
//					//				str = Freturn + _T("\r\n") + _T("正在从MES获取KEY文件...");
//					//				tDlg->ShowMessage1(BLUE, str, 0);
//					strShowMessage.Format(_T("接收回发%s"), strRecvMeg);
//					tDlg->WriteLogMessage14(4, strShowMessage);
//					boolScanDataOK1 = false;
//				}
//				else
//				{
//					//tDlg->//StopSend2();
//					tDlg->ShowMessage1(BLUE, _T("接收TV第一次回传数据超时！"), 0);
//					strShowMessage.Format(_T("接收TV第一次回传数据超时！"));
//					tDlg->WriteLogMessage14(4, strShowMessage);
//					tDlg->m_ban2 += _T("接收超时,自动重新连接\r\n");
//					tDlg->ShowResult1(BLUE, tDlg->m_ban2, 0);
//					//tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
//					//tDlg->ShowResult(RED,_T("NG"),0);
//					boolScanDataOK1 = TRUE;
//					boolTestOK1 = TRUE;
//					closesocket(sockConn1);//关闭套接字
//					break;
//				}
//
//#ifdef OPENBURNKEY
//
//				//*************************************在这里添加烧key的代码**************************************************
//				CString getkeymsg1 = _T("");
//				CString DirectoryName = _T("");
//				CString getkeyresult1;
//				//			ID="bangbae";
//				//			tDlg->SelectKey();//获取各个key命令
//				GetCurrentDirectory(300, KeyFilePath1.GetBuffer(300));  //取得当前运行路径
//				KeyFilePath1.ReleaseBuffer();
//				DirectoryName = strLotSN1;//以流水号命名文件夹
//				if (DirectoryName.Find("/") != -1)
//				{
//					DirectoryName.Replace("/", "_");
//				}
//				KeyFilePath1 = KeyFilePath1 + "\\" + DirectoryName;
//				if (DeviceIDData != ID || PIDData != PID1)
//				{
//					//tDlg->//StopSend2();
//					strShowMessage.Format(_T("板卡中读出的DeviceID:%s或者PID:%s与KeyOrder文件中不符！请检查后重新烧录"), ID, PID1);
//				    tDlg->ShowMessage1(RED, strShowMessage, 0);
//					AfxMessageBox(strShowMessage);
//					tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);			
//					boolScanDataOK1 = false;
//				    boolTestOK1 = FALSE;
//					tDlg->WriteLogMessage14(5, strShowMessage);
//					closesocket(sockConn1);//关闭套接字
//					break;
//				}
//
//
////******************此处为从keylog.txt中读取key名字和路径的函数**********************
//				m_dwPos = 0;
//				CString m_id;
//				CString strline;//定义一个变量用于接收读取的一行内容
//				CStdioFile file1;//定义一个CStdioFile类的对象 file
//				CString strKeylogname;//用流水号命名从mes获取到的文件名
//				CString KeyFileName1("");     //Key name
//				CString KeyFilePath_Name1("");
//				CString m_strKeylog; //Keylog文件
//
//				strKeylogname.Format(_T("%s.txt"), strLotSN1);
//				if (strKeylogname.Find("/") != -1)
//				{
//					strKeylogname.Replace("/", "_");
//				}
//				m_strKeylog = KeyFilePath1 + "\\" + strKeylogname;///Keylog文件全路径
//
//				if (!PathFileExists(m_strKeylog)) {
//					//tDlg->//StopSend2();
//					tDlg->ShowMessage1(RED, _T("左板未找到从MES获取的Keylog文件！"), 0);
//					tDlg->WriteLogMessage14(6, _T("左板未找到从MES获取的Keylog文件！"));
//					tDlg->m_ban2 += _T("MES:NG\r\n");
//					tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
//					tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
//					boolTestOK1 = FALSE;
//					boolScanDataOK1 = false;
//					closesocket(sockConn1);//关闭套接字
//					break;
//				}
//				Sleep(100);
//				BOOL flag = file1.Open(m_strKeylog, CFile::modeRead);//open函数需要传两个参数，前一个是文件路径，后一个是文件的打开模式
//				if (flag == FALSE)
//				{
//					//tDlg->//StopSend2();
//					AfxMessageBox("左板从MES获取的Keylog文件打开失败！");
//					strShowMessage.Format(_T("左板从MES获取的Keylog文件打开失败！"));
//					tDlg->WriteLogMessage14(6, strShowMessage);					
//					tDlg->m_ban2 += _T("BURNKEY:NG");
//					tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
//					tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
//					boolScanDataOK1 = false;
//					boolTestOK1 = FALSE;
//					closesocket(sockConn1);//关闭套接字
//					break;
//				}
//				else {//测试时加的
//					strShowMessage.Format(_T("左板从MES获取的Keylog文件打开成功！"));
//					tDlg->WriteLogMessage14(6, strShowMessage);
//					file1.Seek(m_dwPos, CFile::begin);
//
//					while (file1.ReadString(strline) != FALSE)
//					{
//						//CString line;
//						//line.Format("strline1:%s", strline);
//						//AfxMessageBox(line);
//
//						//m_dwPos = file1.GetPosition();//获取当前文件指针
//						//m_id = strtok(strline.GetBuffer(0), "\n");//分隔文件数据，取不同keyname
//
//						m_id = strline;
//
//						if (-1 != m_id.Find(_T("!")) || -1 != m_id.Find(_T(",")) || -1 != m_id.Find(_T("->")) || -1 != m_id.Find(_T("1,")) || -1 != m_id.Find(_T("0,")))
//						{
//							//CString mid;
//							//mid.Format("m_id1:%s", m_id);
//							//AfxMessageBox(mid);
//							getkeyresult1 = m_id.Left(1);
//							if (getkeyresult1 != "1")
//							{
//								//tDlg->//StopSend2();
//								tDlg->ShowMessage1(BLUE, _T("左板接收KEY文件失败，请检查数据库预置情况"), 0);
//								strShowMessage.Format(_T("左板接收KEY文件失败，请检查数据库预置情况"));
//								tDlg->WriteLogMessage14(7, strShowMessage);
//								tDlg->m_ban2 += _T("GETKEY:NG");
//								tDlg->ShowResult1(RED, tDlg->m_ban1, 0);
//								tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 2);
//								boolScanDataOK1 = false;
//								boolTestOK1 = FALSE;
//								IsSendkeyOK1 = FALSE;
//								break;
//							}
//							else
//							{
//								tDlg->ShowMessage1(BLUE, _T("左板接收KEY文件成功,\r\n等待TV烧录结果..."), 0);
//								strShowMessage.Format(_T("左板接收KEY文件成功，等待TV烧录结果..."));
//								tDlg->WriteLogMessage14(7, strShowMessage);
//								break;
//							}
//						}
//
//						char *pStr = m_id.GetBuffer(m_id.GetLength()); //取得str对象的原始字符串
//						int nBufferSize = MultiByteToWideChar(CP_UTF8, 0, pStr, -1, NULL, 0); //取得所需缓存的多少
//						wchar_t *pBuffer = (wchar_t*)malloc(nBufferSize * sizeof(wchar_t));//申请缓存空间
//						MultiByteToWideChar(CP_UTF8, 0, pStr, -1, pBuffer, nBufferSize * sizeof(wchar_t));//转码
//						CString KEYNAME("");
//						KeyFileName1 = pStr;
//						KeyFilePath_Name1 = pStr;
//						if (-1 != KeyFileName1.Find("?"))
//						{
//							KeyFileName1 = KeyFileName1.Mid(1);
//						}
//						//	    file.Close();
//
//						////*************************传输keyname、MD5和key文件************************************
//						KeyFilePath_Name1 = KeyFilePath1 + "\\" + KeyFileName1;//8.13更改，增加以流水号为名的文件夹放keylog和keyname
//
//						if (!PathFileExists(KeyFilePath_Name1)) {
//
//							CString CheckFileExit;
//							//tDlg->//StopSend2();
//							CheckFileExit.Format(_T("左板未找到从MES获取的%s文件！\r\n请检查Log.txt和Key文件"), KeyFilePath_Name1);
//							AfxMessageBox(_T("左板未找到从MES获取的%s文件！\r\n请检查Log.txt和Key文件"));
//							tDlg->ShowMessage1(RED, CheckFileExit, 0);
//							tDlg->WriteLogMessage14(8, CheckFileExit);							
//							tDlg->m_ban2 += _T("BURNKEY:NG");
//							tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
//							tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
//							boolScanDataOK1 = false;
//							boolTestOK1 = FALSE;
//							IsSendkeyOK1 = FALSE;
//							break;
//						}
//
//						fpkey2 = tDlg->OpenKeyFile(KeyFilePath_Name1);
//
//						char sendData[BUFSIZ];
//
//						CString strSendName;
//						strSendName = KeyFileName1;
//						strShowMessage.Format(_T("从MES回传的log文件获取到文件名:%s"), strSendName);
//						tDlg->WriteLogMessage14(8, strShowMessage);
//						int nCount;
//						CString TestDevID;
//						if (-1 != KeyFileName1.Find(_T("KeyBox_")))
//						{
//							int m = strSendName.Find(_T("_"));
//							CString TestDevID;
//							TestDevID = strSendName.Mid(m + 1);
//							int n = TestDevID.Find(_T("_"));
//							TestDevID = TestDevID.Left(n);
//							if (TestDevID != ID)
//							{
//								//tDlg->//StopSend2();
//								AfxMessageBox(_T("WidewineKEY或KeyMasterKEY预置错误，请检查"));
//								strShowMessage.Format(_T("WidewineKEY或KeyMasterKEY预置错误，请检查"));
//								tDlg->WriteLogMessage14(9, strShowMessage);
//								tDlg->ShowMessage1(RED, strShowMessage, 0);
//								tDlg->m_ban2 += _T("BURNKEY:NG");
//								tDlg->ShowResult1(RED, tDlg->m_ban1, 0);
//								tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
//								boolScanDataOK1 = false;
//								boolTestOK1 = FALSE;
//								IsSendkeyOK1 = FALSE;
//								break;
//							}
//						}
//						//*******************MD5校验*********************
//						MD5 md51;
//						CString strSendMD51("");
//						CString SendMD51("");
//						md51.reset();
//						md51.update(ifstream(KeyFilePath_Name1, ios::binary));
//						SendMD51.Format("%s", md51.toString());
//						strSendMD51 = SendMD51.Left(32);
//						strShowMessage.Format(_T("KEY文件log:工具生成MD5:%s"), strSendMD51);
//						tDlg->WriteLogMessage14(10, strShowMessage);
//
//						CString strSendNameaMD5;
//						strSendNameaMD5 = strSendName + ",MD5:" + strSendMD51;
//						sprintf(sendData, "%s", strSendNameaMD5);
//						//		date = new char[sendDataLen];
//						//		memset(date,0,sendDataLen);
//						//***********************************************
//						Sleep(100);
//						len = send(sockConn1, sendData, strlen(sendData), 0);
//						if (len > 0)
//						{
//							strShowMessage.Format(_T("KEY文件log:已发送文件名和MD5:%s"), strSendNameaMD5);
//						}
//						else
//						{
//							//tDlg->//StopSend2();
//							strShowMessage.Format(_T("KEY文件log:发送文件名和MD5失败"));
//							tDlg->m_ban2 += _T("BURNKEY:NG");
//							tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
//							tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
//							boolScanDataOK1 = false;
//							boolTestOK1 = FALSE;
//							IsSendkeyOK1 = FALSE;
//							break;
//
//						}
//						tDlg->WriteLogMessage14(11, strShowMessage);
//						memset(recvBuf, 0, sizeof(recvBuf));
//						strRecvMeg.Format(_T(""));
//						Sleep(100);
//						int nNetTimeout = intTimeOut * 1000;//设置接收超时
//						setsockopt(sockConn1, SOL_SOCKET, SO_RCVTIMEO, (char *)&nNetTimeout, sizeof(int));
//						int ret = recv(sockConn1, recvBuf, RECVLEN, 0);   //这里TV端返回的recvBuf要为RECIVE_NAME_MD5
//						strRecvMeg.Format(_T("%s"), recvBuf);
//						if (strRecvMeg == "RECIVE_NAME_MD5")
//						{
//							strShowMessage.Format(_T("KEY文件log:TV已收到文件名和MD5码"));
//							tDlg->WriteLogMessage14(12, strShowMessage);
//							strShowMessage.Format(_T("TV已收到文件名和MD5码"));
//							tDlg->ShowMessage1(GREEN, strShowMessage, 0);
//
//						}
//						else
//						{
//							//tDlg->//StopSend2();
//							strShowMessage.Format(_T("KEY文件log:TV未回复RECIVE_NAME_MD5"));
//							tDlg->WriteLogMessage14(12, strShowMessage);
//							strShowMessage.Format(_T("TV未回复RECIVE_NAME_MD5"));
//							tDlg->ShowMessage1(RED, strShowMessage, 0);
//							tDlg->m_ban2 += _T("BURNKEY:NG");
//							tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
//							tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
//							boolScanDataOK1 = false;
//							boolTestOK1 = FALSE;
//							IsSendkeyOK1 = FALSE;
//							break;
//						}
//						//sendData[BUFSIZ]=NULL;
//						Sleep(100);
//						memset(sendData, 0, sizeof sendData);
//						while ((nCount = fread(sendData, 1, BUFSIZ, fpkey2)) > 0)
//						{
//
//							len = send(sockConn1, sendData, nCount, 0);                           //发送key文件
//							CString ncount;
//							ncount.Format(_T("%i"), len);
//							//AfxMessageBox(ncount);
//						}
//
//						Sleep(100);
//						//		send(sockConn1, over, BUFSIZ, 0);//发送结束字符给TV
//						fclose(fpkey2);
//						memset(recvBuf, 0, sizeof(recvBuf));
//						strRecvMeg.Format(_T(""));
//						recv(sockConn1, recvBuf, 100, 0);//TV检测MD5结果
//						strRecvMeg.Format(_T("%s"), recvBuf);
//						CString MD5RESULT_OK = _T("MD5_OK");
//						if (-1 != strRecvMeg.Find(MD5RESULT_OK))//若回传数据没有OK就执行错误显示并断开网络连接
//						{
//							tDlg->ShowMessage1(GREEN, _T("MD5校验成功"), 0);
//							strShowMessage.Format(_T("MD5校验成功"));
//							tDlg->WriteLogMessage14(13, strShowMessage);
//
//						}
//						else
//						{
//							//tDlg->//StopSend2();
//							tDlg->ShowMessage1(RED, _T("MD5校验失败，请重新扫描数据"), 0);
//							tDlg->m_ban2 += _T("BURNKEY:NG");
//							tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
//							strShowMessage.Format(_T("MD5校验失败"));
//							tDlg->WriteLogMessage14(13, strShowMessage);
//							tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
//							tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
//							boolScanDataOK1 = false;
//							boolTestOK1 = FALSE;
//							IsSendkeyOK1 = FALSE;
//							break;
//						}
//					}
//				}
//
//				//*********************************************烧key代码结束************************************************************
//#endif // OPENBURNKEY
//				if (!IsSendkeyOK1)//sendkey过程中出错直接跳出
//				{
//					break;
//				}
//				CString strSendlastMeg = _T("");
//				//int nNetTimeout=5000;//设置接收超时5秒
//				nNetTimeout = intTimeOut * 1000;//设置接收超时
//				setsockopt(sockConn1, SOL_SOCKET, SO_RCVTIMEO, (char *)&nNetTimeout, sizeof(int));
//				memset(recvBuf, 0, sizeof(recvBuf));
//				strRecvMeg.Format(_T(""));
//				Sleep(100);
//				len = recv(sockConn1, recvBuf, RECVLEN, 0);//暂定阻塞接收客户端的回传测试数据
//				if (len > 0)
//				{
//					strRecvMeg.Format(_T("%s"), recvBuf);
//					bo_Result = tDlg->StringAnalysis1(strRecvMeg, 1);//解析回传数据
//					strShowMessage.Format(_T("接收回传的测试数据%s,通道测试结果%d"), strRecvMeg, bo_Result);
//					tDlg->WriteLogMessage14(14, strShowMessage);
//					if (1)//(!(tDlg->m_strReTest.IsEmpty()))
//					{
//						//					strSendMeg.Format(_T("(KEYTEST:OK)"));//测试按键
//						//				}else
//						//				{
//						strSendMeg.Format(_T("(KEYTEST:NG)"));//不测试按键
//					}
//					//Sleep(100);
//					//发送是否测试按键的协议 send
//					dataFileLen = strSendMeg.GetLength() + 1;
//					date = new char[dataFileLen];
//					memset(date, 0, dataFileLen);
//					sprintf(date, "%s", strSendMeg);
//					len = send(sockConn1, date, dataFileLen - 1, 0);
//					if (len > 0)
//					{
//						//tDlg->m_strSNData1.Empty();
//						//tDlg->m_strMACData1.Empty();
//						//tDlg->m_strDEVKEYData1.Empty();
//						strShowMessage.Format(strSendMeg);
//						strShowMessage.Format(_T("发送测试按键的命令成功%s"), strSendMeg);
//						tDlg->WriteLogMessage14(15, strShowMessage);
//					}
//					if (date != NULL)
//					{
//						delete[]date;
//						date = NULL;
//					}
//					tDlg->GetDlgItem(IDC_EDT_BAN2)->ShowWindow(SW_SHOW);
//					if (bo_Result)//若无测试失败项则发送OK并断开socket连接
//					{
//						//retestNum = 1;
//						color = GREEN;
//						tDlg->m_ban2 = _T("KEY传输OK");
//						tDlg->ShowResult1(GREEN, tDlg->m_ban2, 0);
//						tDlg->WriteResultMES(LotSN2, "PASS", "PASS", 2);
//						strShowMessage.Format(_T("PASS"));
//						tDlg->WriteLogMessage14(16, strShowMessage);
//						strSendlastMeg.Format(_T("(OK)(JUMP:%s)"), strCheckMeg);
//						tDlg->ShowMessage1(GREEN, _T("延时等待\r\nTV处理文件中..."), 0);
//						int deley2 = deley * 1000;
//						Sleep(deley2);
//						tDlg->ShowPass(2);
//						tDlg->ShowMessage1(GREEN, _T("烧录成功"), 0);
//						Burnresult1 = true;
//						boolScanDataOK1 = false;
//						boolTestOK1 = FALSE;
//					}
//					else
//					{
//						//retestNum = 1;
//						//tDlg->//StopSend2();
//						color = RED;
//						tDlg->m_ban2 += _T("BURN:NG\r\n");
//						tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
//						tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
//						strShowMessage.Format(_T("NG"));
//						tDlg->WriteLogMessage14(16, strShowMessage);
//						strSendlastMeg.Format(_T("(NG)(JUMP:%s)"), strCheckMeg);
//						tDlg->ShowMessage1(RED, _T("烧录有NG项"), 0);
//						Burnresult1 = false;
//						boolScanDataOK1 = false;
//						boolTestOK1 = FALSE;
//						break;
//					}
//					Sleep(100);
//					dataFileLen = strSendlastMeg.GetLength() + 1;
//					date = new char[dataFileLen];
//					memset(date, 0, dataFileLen);
//					sprintf(date, "%s", strSendlastMeg);
//					len = send(sockConn1, date, dataFileLen - 1, 0);
//					if (len > 0)
//					{
//						strShowMessage.Format(strSendlastMeg);
//						strShowMessage.Format(_T("最后发送测试的结果%s"), strSendlastMeg);
//						tDlg->WriteLogMessage14(17, strShowMessage);
//					}
//
//					Sleep(500);
//					if (date != NULL)
//					{
//						delete[]date;
//						date = NULL;
//					}
//				}
//				else
//				{
//					//tDlg->//StopSend2();					
//					tDlg->ShowMessage1(RED, _T("接收TV烧录结果超时！"), 0);
//					strShowMessage.Format(_T("接收TV烧录结果超时！"));
//					tDlg->WriteLogMessage14(14, strShowMessage);
//					strShowMessage.Format(_T("最后发送测试的结果%s"), strSendlastMeg);
//					tDlg->WriteLogMessage14(15, strShowMessage);
//					//				tDlg->ShowResult(RED,_T("NG"),0);
//					tDlg->m_ban2 += _T("BURN:NG\r\n");
//					tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
//					tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
//					boolScanDataOK1 = false;
//					Burnresult1 = FALSE;
//					boolTestOK1 = FALSE;
//					break;
//				}
//
//				int Exitcount = 1;
//				if (Burnresult1)
//				{
//
//					if (tDlg->IsResultOK(Burnresult1, 2))
//					{
//						Burnresult1 = false;
//						tDlg->ShowMessage1(GREEN, _T("气缸抬起"), 0);
//
//					}
//					else
//					{
//						if (showwait1)
//						{
//							tDlg->ShowMessage1(GREEN, _T("等待右板..."), 0);
//							showwait1 = 0;
//						}
//						//Sleep(1000);
//						//Exitcount++;
//						//if (Exitcount>deley)
//						//{
//						//	tDlg->ShowMessage1(GREEN, _T("等待右板超时"), 0);
//						//	break;
//						//}
//					}
//
//				}				
//			}
//            sockConn1 = -1;
//			IsSendkeyOK1 = TRUE;
//			closesocket(sockConn1);
//		}
//
//	WSACleanup();
//    return NULL;
//}


void CCOMMDlg::OnStartThread(CString parameter1,CString parameter2,CString parameter3, CString parameter4)
{
	strBurnFilePath=parameter1;
//	AfxMessageBox(strBurnFilePath);
//	m_FileData.Empty();
	IscomTest = parameter2;
	if (IscomTest == "Y")
	{
		TestData = ReadTestFileData(strBurnFilePath);//读取测试脚步文件数据
	}
//	AfxMessageBox(strWriteMeg);
//    KEYOrder=parameter3;
	IsStopburnkey = parameter4;
	if (IsStopburnkey == "N")
	{
		ReadKeyFileData(parameter3);
	}
	
}

CString CCOMMDlg::ReadTestFileData(CString sFileName)
{
	CString strTestItem, strTemp;
	long Filelen;
	UCHAR* a_pData;
	FILE* fp;
	errno_t err;
//	strConfigFilePath = sFileName;
	char *pBuff = sFileName.GetBuffer(0);
	if ((err = fopen_s(&fp, pBuff, "rb")) == 0)//(fp=fopen_s(pBuff,"rb"))       //str是我的.bin 文件路径
	{
		fseek(fp, 0, SEEK_END);
		Filelen = ftell(fp);
		//m_lFilelen = Filelen;
		//分配内存
		a_pData = (UCHAR*)malloc(Filelen);
		//u_newData = (UCHAR*)malloc(Filelen);
		//读取文件到分配的内存
		fseek(fp, 0, SEEK_SET);
		fread(a_pData, 1, Filelen, fp);
		fclose(fp);
		CString s, sResult;
		int n = 0;
		sMacAddr_config = "";
		strLastSource = "";
		sVersion_config = "";
		for (int j = 0; j < 20; j++)
		{
			SourceConfig[j].index = 0;
			SourceConfig[j].source = "";
			SourceConfig[j].btime = 0;
			SourceConfig[j].bhaveSignal = FALSE;
		}

		for (int i = 0; i < (Filelen - 8); i++)//m_lFilelen
		{
			//u_newData[i] = a_pData[i];
			if (a_pData[i] == '.')
			{
				char tmp[2];
				tmp[0] = a_pData[i - 2];
				tmp[1] = a_pData[i - 1];
				int index;
				index = atoi(tmp);
				SourceConfig[n].index = index;
				if (a_pData[i + 3] == '=')
				{
					tmp[0] = a_pData[i + 1];
					tmp[1] = a_pData[i + 2];
					s.Format("%c", tmp[0]);
					SourceConfig[n].source = s;
					s.Format("%c", tmp[1]);
					SourceConfig[n].source += s;
				}
				else if (a_pData[i + 4] == '=')
				{
					char tmp3[3];
					tmp3[0] = a_pData[i + 1];
					tmp3[1] = a_pData[i + 2];
					tmp3[2] = a_pData[i + 3];
					s.Format("%c", tmp3[0]);
					SourceConfig[n].source = s;
					s.Format("%c", tmp3[1]);
					SourceConfig[n].source += s;
					s.Format("%c", tmp3[2]);
					SourceConfig[n].source += s;
				}
				else if (a_pData[i + 5] == '=')
				{
					char tmp4[4];
					tmp4[0] = a_pData[i + 1];
					tmp4[1] = a_pData[i + 2];
					tmp4[2] = a_pData[i + 3];
					tmp4[3] = a_pData[i + 4];
					s.Format("%c", tmp4[0]);
					SourceConfig[n].source = s;
					s.Format("%c", tmp4[1]);
					SourceConfig[n].source += s;
					s.Format("%c", tmp4[2]);
					SourceConfig[n].source += s;
					s.Format("%c", tmp4[3]);
					SourceConfig[n].source += s;
				}
				else if (a_pData[i + 6] == '=')
				{
					char tmp5[5];
					tmp5[0] = a_pData[i + 1];
					tmp5[1] = a_pData[i + 2];
					tmp5[2] = a_pData[i + 3];
					tmp5[3] = a_pData[i + 4];
					tmp5[4] = a_pData[i + 5];
					s.Format("%c", tmp5[0]);
					SourceConfig[n].source = s;
					s.Format("%c", tmp5[1]);
					SourceConfig[n].source += s;
					s.Format("%c", tmp5[2]);
					SourceConfig[n].source += s;
					s.Format("%c", tmp5[3]);
					SourceConfig[n].source += s;
					s.Format("%c", tmp5[4]);
					SourceConfig[n].source += s;
				}

			}
			if (a_pData[i] == '=')
			{
				if (a_pData[i + 2] == 'S')
				{
					char tmp[2];
					tmp[0] = a_pData[i + 1];
					tmp[1] = a_pData[i + 2];
					SourceConfig[n].btime = atoi(tmp);
				}
				else if (a_pData[i + 3] == 'S')
				{
					char tmp[2];
					tmp[0] = a_pData[i + 1];
					tmp[1] = a_pData[i + 2];
					SourceConfig[n].btime = atoi(tmp);
				}
				else if (a_pData[i + 4] == 'S')
				{
					char tmp[3];
					tmp[0] = a_pData[i + 1];
					tmp[1] = a_pData[i + 2];
					tmp[2] = a_pData[i + 3];
					SourceConfig[n].btime = atoi(tmp);
				}
				else if (a_pData[i + 5] == 'S')
				{
					char tmp[4];
					tmp[0] = a_pData[i + 1];
					tmp[1] = a_pData[i + 2];
					tmp[2] = a_pData[i + 3];
					tmp[3] = a_pData[i + 4];
					SourceConfig[n].btime = atoi(tmp);
				}
				n++;
			}
			if ((a_pData[i] == 'E') && (a_pData[i + 1] == 'N') && (a_pData[i + 2] == 'D') && (a_pData[i + 3] == ':'))
			{
				break;
			}
			if ((a_pData[i] == 'L') && (a_pData[i + 1] == 'A') && (a_pData[i + 2] == 'S') && (a_pData[i + 3] == 'T'))
			{
				int j = i + 12;
				int k = 0;
				char tmp[10];
				strLastSource = "";
				for (j = (i + 12); j <= (i + 21); j++)
				{
					if (a_pData[j] == '\r')
						break;
					tmp[k] = a_pData[j];
					s.Format("%c", tmp[k]);
					strLastSource += s;
				}
			}
			//if ((a_pData[i] == 'K') && (a_pData[i + 1] == 'e') && (a_pData[i + 2] == 'y') && (a_pData[i + 3] == 'p') && (a_pData[i + 4] == 'a') && (a_pData[i + 5] == 'd'))
			//{
			//	if (a_pData[i + 7] == '5')
			//		bisSevenkey = FALSE;
			//	else
			//		bisSevenkey = TRUE;
			//}
			if ((a_pData[i] == 'V') && (a_pData[i + 1] == 'E') && (a_pData[i + 2] == 'R'))
			{
				int j = 0;
				char tmp[50];
				sVersion_config = "";
				while (j < 48)
				{
					tmp[j] = a_pData[i + j + 3];
					s.Format("%c", tmp[j]);
					sVersion_config += s;
					if (tmp[j] == ')')
					{
						//tmp[j+1] = '\r';
						//tmp[j+2] = '\n';
						break;
					}
					j++;
				}
				//s.Format("%c", tmp);
				//sVersion_config = s;
			}
			if ((a_pData[i] == 'M') && (a_pData[i + 1] == 'A') && (a_pData[i + 2] == 'C') && (a_pData[i + 3] == '('))
			{
				int j = 0;
				char tmp[13];
				sMacAddr_config = "";
				while (j < 13)
				{
					if (a_pData[i + j] == ')')
					{
						break;
					}
					tmp[j] = a_pData[i + j];
					s.Format("%c", tmp[j]);
					sMacAddr_config += s;
					j++;
				}
				//s.Format("%c", tmp);
				//sVersion_config = s;
			}
			//s.Format("%c", a_pData[i]);//后面加个空格，把每个字节分开，可以看得清楚些 
			//sResult += s; //sResult就是要的16进制字符串了
			//m_file += a_pData[i];
			//if (((i>16) && ((i + 1) % 16 == 0)) || (i == 15))
			//sResult += "\r\n";
			//n++;
			if (n >= 20)
				break;
		}

			configFileLoadOk = TRUE;
			//GetDlgItem(IDC_BUTTON3)->EnableWindow(TRUE);
			strTestItem = "测试项目如下:\r\n";
			strTestItem += "===========================\r\n";
// 			strTestItem += "配置版本号：\r\n";
// 			strTestItem += sVersion_config;
// 			strTestItem += "\r\n";
// 			strTestItem += "-----------------------------------\r\n";
		
			if (sMacAddr_config.Find("MAC") != -1)
			{
				strTestItem += "配置MAC：\r\n";
				strTestItem += sMacAddr_config + ')';
				strTestItem += "\r\n";
				strTestItem += "-----------------------------------\r\n";
			}
			//if (bisSevenkey)
			//	strTestItem += "测试7键";
			//else
			//	strTestItem += "测试5键";
			//strTestItem += "\r\n";
			//strTestItem += "-----------------------------------\r\n";
			for (int j = 0; j < 20; j++)
			{
				if (SourceConfig[j].index == 0)
					break;
				strTestItem += SourceConfig[j].source;
				strTemp.Format("等待%d S", SourceConfig[j].btime);
				strTestItem += strTemp;
				strTestItem += "\r\n";
				//pApp->app_strSource = strTestItem;
			}
			strTestItem += "-----------------------------------\r\n";
	// 		strTestItem += "测试完成后跳转：";
	// 		strTestItem += strLastSource;
	// 		strTestItem += "\r\n";
	//		GetDlgItem(IDC_EDIT_RECEIVE2)->SetWindowText(strTestItem);

			MessageBox(strTestItem);
		}
	
	return strTestItem;
}


void CCOMMDlg::OnBnClickedButtonInto()
{
#ifdef DEBUG_BURNKEY
	boolScanDataOK = true;
	boolScanDataOK1 = true;
	Getkeysignalresult = true;
	Getkeyresult = true;
#endif
	IsBurnresult = false;
	IsBurnresult1 = false;
	if (BST_CHECKED != IsDlgButtonChecked(IDC_CHECK_BOARD2))
	{
		if (Getkeysignalresult)
		{

			boolTestOK = TRUE;//获取key完成且板卡功能测试OK
					
		}
		else
		{
			boolTestOK = FALSE;
			ShowMessage(RED, _T("请先获取key！"), 0);
		}		

	}
	else
	{
		if (Getkeyresult)
		{
			boolTestOK = TRUE;
			boolTestOK1 = TRUE;
		}
		else
		{
			boolTestOK = FALSE;
			boolTestOK1 = FALSE;
			ShowMessage(RED, _T("请先获取key！"), 0);
		}
			
	}
}

//void CCOMMDlg::StartBurn()
//{
//	IsBurnresult=false;
////	closesocket(sockSrv);
//	myThread = AfxBeginThread(SocketServerinit, (LPVOID*)(this));
////	Burnresult = false;
//}
//void CCOMMDlg::StartBurn1()
//{
//	IsBurnresult1 = false;
////	closesocket(sockSrv1);
//	pThread = AfxBeginThread(SocketServerinit1, (LPVOID*)(this));
////	Burnresult1 = false;
//}

void CCOMMDlg::OnBnClickedButtonReset()             //左板复位
{
	boolScanDataOK1 = false;
	boolSNRev1 = false;
    boolMACRev1 = false;
	boolCusSNRev1 =false;
	boolTestOK1 = FALSE;
	m_strSNData1.Empty();
	m_strMACData1.Empty();
	m_strDEVKEYData1.Empty();
	OnStopTimer();
	ClearEdit();
//	closesocket(sockConn1);//关闭套接字
//	closesocket(sockSrv1);
//	TerminateThread(pThread->m_hThread,0);
	g_bExtiThread1 = FALSE;
//	WaitForSingleObject(GetkeyThread->m_hThread, INFINITE);
	
	ShowMessage1(BLUE,_T("请重新扫描"),0);
	TerminateThread(pThread->m_hThread, 0);
	pThread = AfxBeginThread(Thread_BurnKeyLeft, (LPVOID*)(this));
}


void CCOMMDlg::OnBnClickedButtonStop()              //右板复位
{
	boolScanDataOK = false;
	boolTestOK = FALSE;
	boolSNRev = false;
    boolMACRev = false;
	boolCusSNRev =false;
	m_strSNData.Empty();
	m_strMACData.Empty();
	m_strDEVKEYData.Empty();
	OnStopTimer();
	ClearEdit();
//	closesocket(sockConn);//关闭套接字
//	closesocket(sockSrv);
	
	g_bExtiThread = FALSE;
	ShowMessage(BLUE,_T("请重新扫描"),0);
	TerminateThread(myThread->m_hThread, 0);
	myThread = AfxBeginThread(Thread_BurnKeyRight, (LPVOID*)(this));

//	CString IP;
//	GetHostAddress(IP);
	//GetLocalHostIPName(m_strLocalName,m_strLocalIP,m_strLocalIP1);//调用函数获得IP和计算机名称
	//MessageBox(m_strLocalIP);
	//MessageBox(m_strLocalIP1);
}
void CCOMMDlg::WriteGetkey(CString keymsg, CString strGetkey)
{
	//创建获取key的文件，用于mes读取key的种类
	//CString strGetkey("getkey.txt");
	getkey = fopen((LPSTR)(LPCTSTR)strGetkey, "wt+");
	if (getkey != NULL)
	{
		fprintf(getkey, "%s", keymsg);
		fclose(getkey);
	}
}
void CCOMMDlg::WriteGetkey1(CString keymsg, CString strGetkey)
{
	//创建获取key的文件，用于mes读取key的种类
	//CString strGetkey("getkey.txt");
	getkey = fopen((LPSTR)(LPCTSTR)strGetkey, "wt+");
	if (getkey != NULL)
	{
		fprintf(getkey, "%s", keymsg);
		fclose(getkey);
	}
}
FILE *CCOMMDlg::OpenKeyFile(CString FilePath)
{
	fpkey=fopen((LPSTR)(LPCTSTR)FilePath,"rb");
	if(fpkey==NULL)
	{
		CString msglog;
		msglog.Format(_T("KEY文件打开失败！"));
		MessageBox(msglog);
		//	   fclose(fpkey);
		fpkey = NULL; /* 需要指向空，否则会指向原打开文件地址 */
		return fpkey;
	}
	else
	{
		return fpkey;
		CString keylog=_T("KEY文件log:打开文件成功");
		//	    WriteLogMessage(03,keylog);

	}

}

#ifdef GET_MESKEY
BOOL CCOMMDlg::ADCGetKeyA(CString sendSN,CString strgetkey,CString strpid)
{
	
	try
	{
		bool getkeyresult;
		GetDIPBinKeyA::DIPBinKeyA^key = gcnew GetDIPBinKeyA::DIPBinKeyA();  

		std::string str;
		str = sendSN.GetBuffer(0);                                          //clr调用方式	
		String^ str1 = gcnew String(str.c_str()); 
		Console::WriteLine(str1); 
		std::string strget;
		strget = strgetkey.GetBuffer(0);                                          //clr调用方式	
		String^ str2 = gcnew String(strget.c_str()); 
		Console::WriteLine(str2); 

		std::string strget1;
		strget1 = strpid.GetBuffer(0);                                          //clr调用方式	
		String^ str3 = gcnew String(strget1.c_str());
		Console::WriteLine(str2);

		key->name=str1;//传送SN
		key->getkey=str2;//传送getkey内容
		key->pid = str3;//传送Netflixkey的标志PID内容
		getkeyresult=key->GetDIPBinKeyAFile();
		if (getkeyresult)
		{
			return true;
		}
		else
		{
			return false;
		}
}
catch (...)
{
	CString strShowMessage;
	strShowMessage.Format(_T("数据库报错，详情参见文件MES_Log%s"), sendSN);
	ShowMessage(RED, strShowMessage, 0);
	AfxMessageBox(strShowMessage);
}

}
BOOL CCOMMDlg::ADCGetKeyB(CString sendSN, CString strgetkey, CString strpid)
{
	
	try
	{
		bool getkeyresult;
		GetDIPBinKeyB::DIPBinKeyB^key = gcnew GetDIPBinKeyB::DIPBinKeyB();

		std::string str;
		str = sendSN.GetBuffer(0);                                          //clr调用方式	
		String^ str1 = gcnew String(str.c_str());
		Console::WriteLine(str1);
		std::string strget;
		strget = strgetkey.GetBuffer(0);                                          //clr调用方式	
		String^ str2 = gcnew String(strget.c_str());
		Console::WriteLine(str2);

		std::string strget1;
		strget1 = strpid.GetBuffer(0);                                          //clr调用方式	
		String^ str3 = gcnew String(strget1.c_str());
		Console::WriteLine(str2);

		key->name = str1;//传送SN
		key->getkey = str2;//传送getkey内容
		key->pid = str3;//传送Netflixkey的标志PID内容
		getkeyresult = key->GetDIPBinKeyBFile();
		if (getkeyresult)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	catch (...)
	{
		CString strShowMessage;
		strShowMessage.Format(_T("数据库报错，详情参见文件MES_Log%s"), sendSN);
		ShowMessage1(RED, strShowMessage, 0);
		AfxMessageBox(strShowMessage);
	}
	
}

#endif

int CCOMMDlg::GetLocalHostIPName(CString &sLocalName,CString &sIpAddress,CString &sIpAddress1)
{
	char szLocalName[256];//定义
	WSADATA wsaData;//定义套接字存储变量
	if (WSAStartup(MAKEWORD(2, 0), &wsaData) == 0)//<span class="con">windows初始化socket网络库，申请2，0的版本，windows socket编程必<img class="selectsearch-hide" id="selectsearch-icon" alt="搜索" src="http://img.baidu.com/img/iknow/qb/select-search.png" />须先初始化。如果出错,则返回0</span>
	{
		if (gethostname(szLocalName, sizeof(szLocalName)) != 0)//产生错误
		{
			sLocalName = _T("没有取得");
			WSACleanup();
			return GetLastError();
		}
		else
		{
			sLocalName = szLocalName;//用sLocalName变量存储获得的计算机名称
			struct hostent FAR * lpHostEnt = gethostbyname(sLocalName);
			if (lpHostEnt == NULL)//错误
			{
				sIpAddress = _T("");
				WSACleanup();
				return GetLastError();
			}
			LPSTR lpAddr = lpHostEnt->h_addr_list[0];//获取IP地址
			LPSTR lpAddr1 = lpHostEnt->h_addr_list[1];//获取IP地址
			if (lpAddr)
			{
				struct in_addr inAddr;
				memmove(&inAddr, lpAddr, 4);
				sIpAddress = inet_ntoa(inAddr);//转换为标准格式
				struct in_addr inAddr1;
				memmove(&inAddr1, lpAddr1, 4);
				sIpAddress1 = inet_ntoa(inAddr1);//转换为标准格式
				if (sIpAddress.IsEmpty())
				{
					sIpAddress = _T("没有取得");
					WSACleanup();
					return 1;
				}
			}
		}
	}
	WSACleanup();//清空套接字初始化变量
	return 0;
}

void CCOMMDlg::myDeleteDirectory(CString directory_path)   //删除一个文件夹下的所有内容
{   
	CFileFind finder;
	CString path;
	path.Format("%s/*.*",directory_path);
	BOOL bWorking = finder.FindFile(path);
	while(bWorking){
		bWorking = finder.FindNextFile();
		if(finder.IsDirectory() && !finder.IsDots()){//处理文件夹
			myDeleteDirectory(finder.GetFilePath()); //递归删除文件夹
			RemoveDirectory(finder.GetFilePath());
		}
		else{//处理文件
			DeleteFile(finder.GetFilePath());
		}
	}
}

BOOL CCOMMDlg::IsResultOK(bool result,int i)
{
	if (i==1)
	{
		IsBurnresult = result;
//		AfxMessageBox("右板结果储存");
	}
	if (i==2)
	{
		IsBurnresult1 = result;
//		AfxMessageBox("左板结果储存");
	}
	//打印
	//if (IsBurnresult)
	//{
	//	AfxMessageBox("IsBurnresult=true");
	//}
	//else
	//{
	//	AfxMessageBox("IsBurnresult=false");
	//}

	//if (IsBurnresult1)
	//{
	//	AfxMessageBox("IsBurnresult1=true");
	//}
	//else
	//{
	//	AfxMessageBox("IsBurnresult1=false");
	//}
	if (IsBurnresult && IsBurnresult1)
	{
		if (!QGcontrol)
		{
			//StopSend();
			////////StopSend2();
			//ShowMessage(GREEN, _T("气缸抬起"), 0);
			//ShowMessage1(GREEN, _T("气缸抬起"), 0);
		}

		return true;
	}
	else
	{
		return false;
	}
}


void CCOMMDlg::OnBnClickedButtonConfirm()
{
	//TODO: 在此添加控件通知处理程序代码
	//ReadFileData(strBurnFilePath);//读取脚步文件数据
	GetDlgItem(IDC_BUTTON_CONFIRM) -> EnableWindow(false);

	if(IscomTest == "Y")
	{
		if (configFileLoadOk == FALSE)
		{
			MessageBox("端子配置文件未加载");
			GetDlgItem(IDC_BUTTON3) -> EnableWindow(TRUE);//IDC_BUTTON3不可视
			return;
		}
	}

	//看以下两个：
	if (BST_CHECKED != IsDlgButtonChecked(IDC_CHECK_BOARD2))
	{
	//	boolScanDataOK = TRUE;
	//	boolTestOK = TRUE;
		myThread = AfxBeginThread(Thread_BurnKeyRight, (LPVOID*)(this));
	}
	else
	{
		myThread = AfxBeginThread(Thread_BurnKeyRight, (LPVOID*)(this));
		pThread = AfxBeginThread(Thread_BurnKeyLeft, (LPVOID*)(this));
	}
	//GetDlgItem(IDC_BUTTON_START_BURN_T)->EnableWindow(false);
}

/////////////////////mes获取key文件test///////////////////////////
//UINT Thread_GetKey(LPVOID lpParam);
//UINT Thread_test2(LPVOID lpParam);

void CCOMMDlg::OnBtnClear2()
{
	m_ban1 = "";
	m_ban2 = "";
	// TODO: Add your control notification handler code here
#ifdef TEST_GETKEY
	//Getkeyresult = false;
	GetDlgItemText(IDC_EDIT_SN1, strGetData1);
	GetDlgItemText(IDC_EDIT_SN2, strGetData2);

	sprintf(LotSN, "%s", strGetData1);
	sprintf(LotSN2, "%s", strGetData2);
	//ADCCheckLotSN("DIPWRITE", LotSN, "LOTSN", "SN", 1);
	//ADCCheckLotSN("DIPWRITE", LotSN2, "LOTSN", "SN", 2);
	char computername[100];
	CString strData;
	memset(computername, 0, 100);
	sprintf(computername, "%s", ADCGetResourceName());
	GetDlgItemText(IDC_EDT_GONGDAN, strData);
	sprintf(OrderID, "%s", strData);
	GetDlgItemText(IDC_EDT_LAXIAN, strData);
	sprintf(WorkcenterName, "%s", strData);
	GetDlgItemText(IDC_EDIT_JNUMBER, strData);
	sprintf(UserName, "%s", strData);
	GetMESData(LotSN, 1);
	GetMESData(LotSN2, 2);

	GetkeyThread = AfxBeginThread(Thread_GetKey, (LPVOID*)(this));

		//if (Getkeyresult)
		//{
		//	m_ban1 = m_ban1 + _T("\r\n") + _T("获取PASS");
		//	m_ban2 = m_ban2 + _T("\r\n") + _T("获取PASS");
		//			
		//}
		//else
		//{
		//	m_ban1 = m_ban1 + _T("\r\n") + _T("获取NG");
		//	m_ban2 = m_ban2 + _T("\r\n") + _T("获取NG");
		//	
		//}
		UpdateData(FALSE);

	//m_ban2 = _T("测试PASS");

#else
	m_strRXData.Empty();
	m_strRXData2.Empty();
	UpdateData(FALSE);

	//debug
// 	OnStartTimer();
// 	m_strCom5Data = "";
// 	m_strCom6Data = "";
// 	OnBnClickedButtonDebugTest();
// 	if (IscomTest == "Y")
// 	{
// 		boolIsComTest = TRUE;
// 	}
// 	else
// 	{
// 		boolIsComTest = FALSE;
// 	}
// 
// 		if (IsStopburnkey == "N")
// 		{
// 			if (IscomTest == "N")
// 			{
// 				m_ban1 = m_ban1 + _T("测试PASS，等待烧录");				
// 				strSubResult = _T("TEST=OK,");
// 			}
// 			UpdateData(FALSE);
// 			m_bLastDate = FALSE;
// 
// 			if (boolScanDataOK)
// 			{
// 				if (Getkeyresult || Getkeysignalresult)
// 				{
// 					boolTestOK = TRUE;//获取key完成且板卡功能测试OK
// 					ShowMessage(BLUE, _T("开始烧录"), 0);
// 				}
// 				else
// 				{
// 					boolTestOK = FALSE;
// 				}
// 			}
// 			else
// 			{
// 				ShowMessage(RED, _T("SN在MES校验失败，请重新扫码或查询数据库"), 0);
// 				//StopSend();
// 				return;
// 			}
// 			//SnReadOkFlag=false;
// 		}
// 		else
// 		{
// 			if (IscomTest == "N")
// 			{
// 				m_ban1 = m_ban1 + _T("测试PASS");
// 				
// 				strSubResult = _T("TEST=OK,");
// 			}	
// 			UpdateData(FALSE);
// 			m_bLastDate = FALSE;
// 			return;
// 		}
	
#endif 
}

#ifdef GET_MESKEY   
UINT Thread_GetKey(LPVOID lpParam)
{
	if (getkey_bExtiThread)
	{
		//Sleep(1000);
		CCOMMDlg *tDlg = (CCOMMDlg*)lpParam;
		bool result1;
		bool result2;
#ifdef GET_MESKEY
		CString str;
		str = _T("正在从MES获取KEY文件...");
		tDlg->ShowMessage(BLUE, str, 0);
		CString stSN;
		CString getkeymsg;
		getkeymsg = DeviceIDData + "," + KEYOrder;
		//getkeymsg = KEYOrder;
		bool getresult;
		stSN = LotSN;

		getresult = tDlg->ADCGetKeyA(stSN, getkeymsg, PIDData);
		if (getresult)
		{
			CString strShow;
			strShow.Format(_T("%s获取KEY成功"), stSN);
			tDlg->ShowMessage(GREEN, strShow, 0);
			tDlg->m_ban1 += _T("\r\n") + strShow;
			result1 = true;
		}
		else
		{
			CString strShow;
			strShow.Format(_T("%s获取KEY失败"), stSN);
			tDlg->ShowMessage(RED, strShow, 0);
			tDlg->m_ban1 += _T("\r\n") + strShow;
			result1 = false;
		}
		tDlg->UpdateData(FALSE);
		Sleep(500);
		CString str1;
		str1 = _T("正在从MES获取KEY文件...");
		tDlg->ShowMessage1(BLUE, str1, 0);
		CString stSN1;
		CString getkeymsg1;
		getkeymsg1 = DeviceIDData + "," + KEYOrder;
		//getkeymsg1 = KEYOrder;
		bool getresult1;
		stSN1 = LotSN2;
		getresult1 = tDlg->ADCGetKeyB(stSN1, getkeymsg1, PIDData);
		if (getresult1)
		{
			CString strShow;
			strShow.Format(_T("%s获取KEY成功\r\n"), stSN1);
			tDlg->ShowMessage1(GREEN, strShow, 0);
			tDlg->m_ban2 += _T("\r\n") + strShow;
			result2 = true;
		}
		else
		{
			CString strShow;
			strShow.Format(_T("%s获取KEY失败\r\n"), stSN1);
			tDlg->ShowMessage1(RED, strShow, 0);
			tDlg->m_ban2 += _T("\r\n") + strShow;
			result2 = false;
		}
		tDlg->UpdateData(FALSE);
		if (result1&&result2)
		{
			Getkeyresult = true;
		}
		else
		{
			if (!QGcontrol)
			{
				//tDlg->StopSend();
				//tDlg->//StopSend2();
			}
			Getkeyresult = false;
		}
#endif		
	}

	return NULL;
}
UINT Thread_SignalGetkey(LPVOID lpParam)
{
	if (signalgetkey_bExtiThread)
	{
		CCOMMDlg *tDlg = (CCOMMDlg*)lpParam;
#ifdef GET_MESKEY
		CString str;
		str = _T("正在从MES获取KEY文件...");
		tDlg->ShowMessage(BLUE, str, 0);
		CString stSN;
		CString getkeymsg;
		getkeymsg = DeviceIDData + "," + KEYOrder;
		//getkeymsg =  KEYOrder;
		bool getresult;
		stSN = LotSN;

		getresult = tDlg->ADCGetKeyA(stSN, getkeymsg, PIDData);
		if (getresult)
		{
			CString strShow;
			strShow.Format(_T("%s获取KEY成功\r\n"), stSN);
			tDlg->ShowMessage(GREEN, strShow, 0);
			tDlg->m_ban1 += _T("\r\n") + strShow;

			Getkeysignalresult = true;
		}
		else
		{
			CString strShow;
			strShow.Format(_T("%s获取KEY失败\r\n"), stSN);
			tDlg->ShowMessage(RED, strShow, 0);
			tDlg->m_ban1 += _T("\r\n") + strShow;
			if (!QGcontrol)
			{
				//tDlg->StopSend();
			}
			Getkeysignalresult = false;
		}
		tDlg->UpdateData(FALSE);
#endif
	}
	return NULL;
}
#endif

void CCOMMDlg::OnBnClickedButtonGetdata()
{
	// TODO: 在此添加控件通知处理程序代码
	m_strRXData = "";
	m_strRXData2 = "";
	m_ban1 = "";
	m_ban2 = "";
	Getkeyresult = false;
	Getkeysignalresult = false;
	QGcontrol = TRUE;
	m_strSNData.Empty();
	m_strMACData.Empty();
	m_strDEVKEYData.Empty();
	m_strSNData1.Empty();
	m_strMACData1.Empty();
	m_strDEVKEYData1.Empty();

	SetDlgItemText(IDC_STATIC_SHOW_MESSAGE, "");
	SetDlgItemText(IDC_STATIC_SHOW_MESSAGE_R, "");
	GetDlgItem(IDC_STATIC_1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_FAILD2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_FAILD1)->ShowWindow(SW_HIDE);

//	ClearEdit();

	UpdateControls();
#ifdef USBSCAN
	GetIntoData();
	GetIntoData1();
#endif
	IsBurnresult = false;
	IsBurnresult1 = false;
//	g_bExtiThread = FALSE;
//	g_bExtiThread1 = FALSE;
//	closesocket(sockSrv);
//	closesocket(sockConn);
//	closesocket(sockSrv1);
//	closesocket(sockConn1);
#ifdef NO_FACTORY_TEST
#else
#ifdef USBSCAN
	m_uTimerGetData = SetTimer(TIMER_GET_DATA, 500, NULL);//设置一个定时器检查订单号的输入
#endif
#endif

	IntoBurn = FALSE;
	IntoBurn1 = FALSE;
	CString strlotsn = _T("");
	CString strlotsn2 = _T("");
	CString strData;
	char computername[100];
	memset(computername, 0, 100);
	sprintf(computername, "%s", ADCGetResourceName());
	GetDlgItemText(IDC_EDT_GONGDAN, strData);
	sprintf(OrderID, "%s", strData);
	GetDlgItemText(IDC_EDT_LAXIAN, strData);
	sprintf(WorkcenterName, "%s", strData);
	GetDlgItemText(IDC_EDIT_JNUMBER, strData);
	sprintf(UserName, "%s", strData);

	GetDlgItemText(IDC_EDIT_SN1, strGetData1);
	GetDlgItemText(IDC_EDIT_SN2, strGetData2);

	strlotsn = strGetData1.Left(29);
	strlotsn2 = strGetData2.Left(29);
	sprintf(LotSN, "%s", strlotsn);
	sprintf(LotSN2, "%s", strlotsn2);
	strLotSN = LotSN;
	strLotSN1 = LotSN2;
	//ADCCheckLotSN("DIPWRITE", LotSN, "LOTSN", "SN", 1);	
	//ADCCheckLotSN("DIPWRITE", LotSN2, "LOTSN", "SN", 2);
	

	OnStartTimer();
	if (BST_CHECKED != IsDlgButtonChecked(IDC_CHECK_BOARD2))
	{
//		GetMESData(LotSN, 1);
		
		bool Rev = ADCCheckLotSN("DIPWRITE", LotSN, "LOTSN", "SN", 1); //提交流水号1到MES
		if (Rev)   //验证是否发送和反馈成功
		{
			CString strShowMessage;
			CString strRev = mesCheckorSubmitMap[_T("ReturnResult")];
			int intRev = _ttoi(strRev);
#ifdef MES_CHECK
			if (0 == intRev)
#else
			if (0)//== intRev)
#endif
			{
				strShowMessage.Format(_T("NG\r\n%s"), mesCheckorSubmitMap[_T("ReturnMessage")]);
				ShowMessage(RED, strShowMessage, NULL);
				boolScanDataOK = FALSE;
				return;
			}
			else
			{
				boolScanDataOK = true;
			}
		}


		m_strSNData = "";
		UpdateData(FALSE);
		if (!boolScanDataOK)
		{
			ShowMessage(RED, _T("SN在MES校验失败，请重新扫码或查询数据库"), 0);
			return;
		}
		Sleep(50);
		signalgetkey_bExtiThread = TRUE;
		SignalGetkeyThread = AfxBeginThread(Thread_SignalGetkey, (LPVOID*)(this));
	}
	else
	{
		//GetMESData(LotSN, 1);
		
		bool Rev = ADCCheckLotSN("DIPWRITE", LotSN, "LOTSN", "SN", 1); //提交流水号1到MES
		if (Rev)   //验证是否发送和反馈成功
		{
			CString strShowMessage;
			CString strRev = mesCheckorSubmitMap[_T("ReturnResult")];
			int intRev = _ttoi(strRev);
#ifdef MES_CHECK
			if (0 == intRev)
#else
			if (0)//== intRev)
#endif
			{
				strShowMessage.Format(_T("NG\r\n%s"), mesCheckorSubmitMap[_T("ReturnMessage")]);
				ShowMessage(RED, strShowMessage, NULL);
				boolScanDataOK = FALSE;
				return;
			}
			else
			{
				boolScanDataOK = true;
			}
		}

		if (!boolScanDataOK)
		{
			ShowMessage(RED, _T("右板SN在MES校验失败，请重新扫码或查询数据库"), 0);
			return;
		}
		Sleep(50);
		//GetMESData(LotSN2, 2);
		
		bool Rev2 = ADCCheckLotSN("DIPWRITE", LotSN2, "LOTSN", "SN", 2); //提交流水号1到MES
		if (Rev2)   //验证是否发送和反馈成功
		{
			CString strShowMessage;
			CString strRev = mesCheckorSubmitMap[_T("ReturnResult")];
			int intRev = _ttoi(strRev);
#ifdef MES_CHECK
			if (0 == intRev)
#else
			if (0)//== intRev)
#endif
			{
				strShowMessage.Format(_T("NG\r\n%s"), mesCheckorSubmitMap[_T("ReturnMessage")]);
				ShowMessage1(RED, strShowMessage, NULL);
				boolScanDataOK1 = FALSE;
				return;
			}
			else
			{
				boolScanDataOK1 = true;
			}
		}

		if (!boolScanDataOK1)
		{
			ShowMessage1(RED, _T("左板SN在MES校验失败，请重新扫码或查询数据库"), 0);
			return;
		}
		Sleep(50);
		m_strSNData = "";
		m_strSNData2 = "";
		UpdateData(FALSE);
		getkey_bExtiThread = TRUE;
		GetkeyThread = AfxBeginThread(Thread_GetKey, (LPVOID*)(this));

	}
}


void CCOMMDlg::OnBnClickedButtonStartBurnT()
{
	// TODO: 在此添加控件通知处理程序代码
	if (BST_CHECKED != IsDlgButtonChecked(IDC_CHECK_BOARD2))
	{
        myThread = AfxBeginThread(Thread_BurnKeyRight, (LPVOID*)(this));
	}
	else
	{
		myThread = AfxBeginThread(Thread_BurnKeyRight, (LPVOID*)(this));
		pThread = AfxBeginThread(Thread_BurnKeyLeft, (LPVOID*)(this));
	}
	GetDlgItem(IDC_BUTTON_START_BURN_T)->EnableWindow(false);
}


void CCOMMDlg::OnBnClickedCloseBurnT()
{
	// TODO: 在此添加控件通知处理程序代码
	if (BST_CHECKED != IsDlgButtonChecked(IDC_CHECK_BOARD2))
	{
		closesocket(sockSrv);
	}
	else
	{
		closesocket(sockSrv);
		closesocket(sockSrv1);
	}
	GetDlgItem(IDC_BUTTON_START_BURN_T)->EnableWindow(true);
}

////////////////////////////////////////////////显示器烧key///////////////////////////////////////////////////
//crc校验
unsigned short CCOMMDlg::GetCrc16(CString strData, unsigned int len)
{
	//Crc16的查询表
	unsigned short Crc16Table[16] = { 0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50A5, 0x60C6, 0x70E7, 0x8108, 0x9129, 0xA14A, 0xB16B, 0xC18C, 0xD1AD, 0xE1CE, 0xF1EF, };
	unsigned int i;
	unsigned short temp;
	unsigned short checksum;
	checksum = 0;
	CString strtemp1 = "";
	CString strtemp2 = "";
	CString strtemp3 = "";
	int itemp1 = 0;
	int itemp2 = 0;
	int itemp3 = 0;
	//开始计算CRC16效验值
	checksum = 0xFFFF;
	for (i = 0; i < len; )
	{
		temp = checksum >> 0x0c;
		checksum = checksum << 4;
		checksum = checksum & 0xFFFF;
		strtemp1 = strData.Mid(i, 1);
		strtemp2 = strData.Mid(i + 1, 1);
		if (strtemp1 >= "A" && strtemp1 <= "F")
		{
			itemp1 = strtol(strtemp1, NULL, 16) << 4;
		}
		else
		{
			itemp1 = atoi(strtemp1) << 4;
		}

		if (strtemp2 >= "A" && strtemp2 <= "F")
		{
			itemp2 = strtol(strtemp2, NULL, 16);
		}
		else
		{
			itemp2 = atoi(strtemp2);
		}
		itemp3 = itemp1 + itemp2;
		checksum ^= Crc16Table[temp ^ (itemp3 >> 0x04)];
		checksum = checksum & 0xFFFF;
		temp = checksum >> 0x0c;
		checksum = checksum << 4;
		int itest3 = temp ^ (itemp3 & 0x0f);
		checksum ^= Crc16Table[itest3];
		checksum = checksum & 0xFFFF;
		i += 2;
	}
	return checksum;
}

//读取key文件，调用crc校验
CString CCOMMDlg::ReadHdcp14Data(CString KeyFilePath_Name, CString board)
{
	CFile file;
	int len;
	int burnredayback;
	unsigned short checksum;
	CString KeyAllPath;
	CString strHex;
	CString strChecksum = _T("");
	CString sDataTemp = _T("");
	CString strShowMessage = _T("");
	KeyAllPath = KeyFilePath_Name;
	//test//
	//GetCurrentDirectory(300, KeyFilePath.GetBuffer(300));  //取得当前运行路径
	//KeyFilePath.ReleaseBuffer();
	//KeyAllPath = KeyFilePath + "\\HDCPTEST\\" + "HDCPKEY507_6DD.bin";//"HDCP_TEST.txt"
	//test//
	if (!PathFileExists(KeyAllPath))
	{
		AfxMessageBox("不存在该key文件");
	}
	else
	{
		char buf[304];
		memset(buf, 0, 304 * sizeof(char)); //初始化内存，防止读出字符末尾出现乱码
		try
		{
			file.Open(KeyAllPath, CFile::modeRead, NULL);
			len = (int)file.GetLength();
			file.Read(buf, sizeof(buf));
			file.Close();
			//MessageBox(_T("读出成功！"));
		}
		catch (CFileException *e)
		{
			CString str;
			str.Format(_T("读取数据失败的原因是:%d"), e->m_cause);
			MessageBox(str);
			file.Abort();
			e->Delete();
		}
		for (int i = 0; i < len; i++)
		{
			strHex.Format(_T("%02X"), (unsigned char)buf[i]);
			//strHex.Format(_T("%C"), (unsigned char)buf[i]);//test HDCP_TEST.txt
			sDataTemp += strHex;
		}
//		AfxMessageBox(sDataTemp);
		int icount = sDataTemp.GetLength();
		checksum = GetCrc16(sDataTemp, icount);
		strChecksum.Format("%02X", checksum);
		int cslen = strChecksum.GetLength();
		if (cslen != 4)
		{
			if (cslen == 1)
			{
				strChecksum = _T("000") + strChecksum;
			}
			else if (cslen == 2)
			{
				strChecksum = _T("00") + strChecksum;
			}
			else if (cslen == 3)
			{
				strChecksum = _T("0") + strChecksum;
			}
		}
//		AfxMessageBox(strChecksum);
		CString strSendKeyCommand;
		strSendKeyCommand = _T("09510044") + strChecksum + _T("013000");
		sDataTemp = _T("09510045") + sDataTemp + _T("00");
		SendComData(strSendKeyCommand, board);



		CString strBackData;
		for (burnredayback=0; burnredayback<10;burnredayback++)
		{
			if (board == _T("right"))
			{
				strBackData = m_strCom5Data;
			}
			else
			{
				strBackData = m_strCom6Data;
			}
			if (-1 != strBackData.Find(_T("ALREADY OK")))
			{
				SendComData(sDataTemp, board);
				break;
			}
			else
			{
				Sleep(100);
			}
			if (burnredayback==9)
			{
				if (board==_T("right"))
				{
					m_ban1 += _T("\r\nKEY烧录NG\r\n");
					ShowResult(RED, m_ban1, 0);
					ShowMessage(RED, _T("等待显示器回传超时\r\n烧录NG"), 0);
					strShowMessage.Format(_T("等待显示器回传超时"));
					WriteLogMessage(3, strShowMessage);
				}
				else
				{
					m_ban2 += _T("\r\nKEY烧录NG\r\n");
					ShowResult1(RED, m_ban1, 0);
					ShowMessage1(RED, _T("等待显示器回传超时\r\n烧录NG"), 0);
					strShowMessage.Format(_T("等待显示器回传超时"));
					WriteLogMessage14(3, strShowMessage);
				}
			}
		}				
	}
	return strChecksum;
}
//add by hjy 
CString CCOMMDlg::ReadHdcp14Data_Local(CString KeyFilePath_Name, CString board)
{
	CFile file;
	int len;
	int burnredayback;
	unsigned short checksum;
	CString KeyAllPath;
	CString strHex;
	CString strChecksum = _T("");
	CString sDataTemp = _T("");
	CString strShowMessage = _T("");
	KeyAllPath = KeyFilePath_Name;
	//test//
	//GetCurrentDirectory(300, KeyFilePath.GetBuffer(300));  //取得当前运行路径
	//KeyFilePath.ReleaseBuffer();
	//KeyAllPath = KeyFilePath + "\\HDCPTEST\\" + "HDCPKEY507_6DD.bin";//"HDCP_TEST.txt"
	//test//
	if (!PathFileExists(KeyAllPath))
	{
		AfxMessageBox("不存在该key文件");
	}
	else
	{
		char buf[304];
		memset(buf, 0, 304 * sizeof(char)); //初始化内存，防止读出字符末尾出现乱码
		try
		{
			file.Open(KeyAllPath, CFile::modeRead, NULL);
			len = (int)file.GetLength();
			file.Read(buf, sizeof(buf));
			file.Close();
			//MessageBox(_T("读出成功！"));
		}
		catch (CFileException *e)
		{
			CString str;
			str.Format(_T("读取数据失败的原因是:%d"), e->m_cause);
			MessageBox(str);
			file.Abort();
			e->Delete();
		}
		for (int i = 0; i < len; i++)
		{
			strHex.Format(_T("%02X"), (unsigned char)buf[i]);
			//strHex.Format(_T("%C"), (unsigned char)buf[i]);//test HDCP_TEST.txt
			sDataTemp += strHex;
		}
		//		AfxMessageBox(sDataTemp);
		int icount = sDataTemp.GetLength();
		checksum = GetCrc16(sDataTemp, icount);
		strChecksum.Format("%02X", checksum);
		int cslen = strChecksum.GetLength();
		if (cslen != 4)
		{
			if (cslen == 1)
			{
				strChecksum = _T("000") + strChecksum;
			}
			else if (cslen == 2)
			{
				strChecksum = _T("00") + strChecksum;
			}
			else if (cslen == 3)
			{
				strChecksum = _T("0") + strChecksum;
			}
		}

		CString strSendKeyCommand;
		strSendKeyCommand = _T("09510044") + strChecksum + _T("013000");
		sDataTemp = _T("09510045") + sDataTemp + _T("00");
		m_strKeyCommand = sDataTemp;
		//		AfxMessageBox(strSendKeyCommand + _T("\r\n") + sDataTemp);
		//		SetDlgItemText(IDC_EDIT_KEY, strSendKeyCommand + _T("\r\n") + sDataTemp);

		SendComData(strSendKeyCommand, board);
	}

	return strChecksum;
}
CString CCOMMDlg::ReadHdcp22Data_Local(CString KeyFilePath_Name, CString board)
{
	BOOL bLeft = TRUE;
	if (board == _T("right"))
	{
		bLeft = FALSE;
	}
	CFile file;
	int len;
	int burnredayback;
	unsigned short checksum;
	CString KeyAllPath;
	CString strHex;
	CString strChecksum = _T("");
	CString sDataTemp = _T("");
	CString strShowMessage = _T("");
	KeyAllPath = KeyFilePath_Name;
	//test//
	//GetCurrentDirectory(300, KeyFilePath.GetBuffer(300));  //取得当前运行路径
	//KeyFilePath.ReleaseBuffer();
	//KeyAllPath = KeyFilePath + "\\HDCPTEST\\" + "HDCPKEY507_6DD.bin";//"HDCP_TEST.txt"
	//test//
	if (!PathFileExists(KeyAllPath))
	{
		AfxMessageBox("不存在该key文件");
	}
	else
	{
		char buf[1044];
		memset(buf, 0, 1044 * sizeof(char)); //初始化内存，防止读出字符末尾出现乱码
		try
		{
			file.Open(KeyAllPath, CFile::modeRead, NULL);//打开key的bin文件
			len = (int)file.GetLength();
		
			file.Read(buf, sizeof(buf));
			file.Close();
			PrintLog("key文件打开并读出成功！", bLeft);
		
		}
		catch (CFileException *e)
		{
			CString str;
			str.Format(_T("读取数据失败的原因是:%d"), e->m_cause);
			PrintLog(str, bLeft);
			MessageBox(str);
			file.Abort();
			e->Delete();
		}
		for (int i = 0; i < len; i++)
		{
			strHex.Format(_T("%02X"), (unsigned char)buf[i]);
			//strHex.Format(_T("%C"), (unsigned char)buf[i]);//test HDCP_TEST.txt
			sDataTemp += strHex;
		}//转16进制

		//dynamic_cast<CCOMMDlg*>(AfxGetMainWnd())->m_ban1 = sDataTemp;
		//AfxMessageBox(sDataTemp);//这
		PrintLog("key文件为：", bLeft);
		PrintLog(sDataTemp, bLeft);

		int icount = sDataTemp.GetLength();
		checksum = GetCrc16(sDataTemp, icount);
		//AfxMessageBox(checksum);//这
		strChecksum.Format("%02X", checksum);
		int cslen = strChecksum.GetLength();
		//AfxMessageBox(strChecksum);//这

		if (cslen != 4)//CRC长度不够直接补全
		{
			if (cslen == 1)
			{
				strChecksum = _T("000") + strChecksum;
			}
			else if (cslen == 2)
			{
				strChecksum = _T("00") + strChecksum;
			}
			else if (cslen == 3)
			{
				strChecksum = _T("0") + strChecksum;
			}
		}
		PrintLog("CRC:", bLeft);
		PrintLog(strChecksum, bLeft);
		//AfxMessageBox(strChecksum);//这

		CString strSendKeyCommand;
		strSendKeyCommand = _T("09510046") + strChecksum + _T("041400");//保存CRC检测码命令
		//strSendKeyCommand = _T("09510046") + strChecksum + _T("00");
		//SendComData(strSendKeyCommand, board);

		sDataTemp = _T("09510047") + sDataTemp + _T("00");//保存真正的key文件
		m_strKeyCommand = sDataTemp;
//		AfxMessageBox(strSendKeyCommand + _T("\r\n") + sDataTemp);
//		SetDlgItemText(IDC_EDIT_KEY, strSendKeyCommand + _T("\r\n") + sDataTemp);
		
		SendComData(strSendKeyCommand, board);
		//m_strKeyCommand = _T("095100467724041400");//烧录hdcp22
		//SendComData(m_strKeyCommand, "right");
		//dynamic_cast<CCOMMDlg*>(AfxGetMainWnd())->m_ban1 = m_strCom5Data;
		//dynamic_cast<CCOMMDlg*>(AfxGetMainWnd())->ShowResult(GREEN, dynamic_cast<CCOMMDlg*>(AfxGetMainWnd())->m_ban1, 0);

		/*CString strBackData;
		for (burnredayback = 0; burnredayback < 10; burnredayback++)
		{
			if (board == _T("right"))
			{
				strBackData = m_strCom5Data;
			}
			else
			{
				strBackData = m_strCom6Data;
			}
			if (-1 != strBackData.Find(_T("ALREADY OK")))
			{
				PrintLog("查收ALREADY OK，延时3秒！", FALSE);
				Sleep(3000);
				PrintLog("快速发送：", FALSE);
				SendComData(sDataTemp, board);
				break;
			}
			else
			{
				Sleep(200);
			}
			if (burnredayback == 9)
			{
				if (board == _T("right"))
				{
					m_ban1 += _T("\r\nKEY烧录NG\r\n");
					ShowResult(RED, m_ban1, 0);
					ShowMessage(RED, _T("等待显示器回传超时\r\n烧录NG"), 0);
					strShowMessage.Format(_T("等待显示器回传超时"));
					WriteLogMessage(3, strShowMessage);
					PrintLog("等待显示器回传超时", FALSE);
				}
				else
				{
					m_ban2 += _T("\r\nKEY烧录NG\r\n");
					ShowResult1(RED, m_ban1, 0);
					ShowMessage1(RED, _T("等待显示器回传超时\r\n烧录NG"), 0);
					strShowMessage.Format(_T("等待显示器回传超时"));
					WriteLogMessage14(3, strShowMessage);
				}
			}
		}*/
	}	
	return strChecksum;
}

CString CCOMMDlg::ReadHdcp22Data(CString KeyFilePath_Name, CString board)
{
	CFile file;
	int len;
	int burnredayback;
	unsigned short checksum;
	CString KeyAllPath;
	CString strHex;
	CString strChecksum = _T("");
	CString sDataTemp = _T("");
	CString strShowMessage = _T("");
	KeyAllPath = KeyFilePath_Name;
	//test//
	//GetCurrentDirectory(300, KeyFilePath.GetBuffer(300));  //取得当前运行路径
	//KeyFilePath.ReleaseBuffer();
	//KeyAllPath = KeyFilePath + "\\HDCPTEST\\" + "HDCPKEY507_6DD.bin";//"HDCP_TEST.txt"
	//test//
	if (!PathFileExists(KeyAllPath))
	{
		AfxMessageBox("不存在该key文件");
	}
	else
	{
		char buf[1044];
		memset(buf, 0, 1044 * sizeof(char)); //初始化内存，防止读出字符末尾出现乱码
		try
		{
			file.Open(KeyAllPath, CFile::modeRead, NULL);
			len = (int)file.GetLength();
			file.Read(buf, sizeof(buf));
			file.Close();
			//MessageBox(_T("读出成功！"));
		}
		catch (CFileException *e)
		{
			CString str;
			str.Format(_T("读取数据失败的原因是:%d"), e->m_cause);
			MessageBox(str);
			file.Abort();
			e->Delete();
		}
		for (int i = 0; i < len; i++)
		{
			strHex.Format(_T("%02X"), (unsigned char)buf[i]);
			//strHex.Format(_T("%C"), (unsigned char)buf[i]);//test HDCP_TEST.txt
			sDataTemp += strHex;
		}
		int icount = sDataTemp.GetLength();
		checksum = GetCrc16(sDataTemp, icount);
		strChecksum.Format("%02X", checksum);
		int cslen = strChecksum.GetLength();
		if (cslen != 4)
		{
			if (cslen == 1)
			{
				strChecksum = _T("000") + strChecksum;
			}
			else if (cslen == 2)
			{
				strChecksum = _T("00") + strChecksum;
			}
			else if (cslen == 3)
			{
				strChecksum = _T("0") + strChecksum;
			}
		}

		CString strSendKeyCommand;
		strSendKeyCommand = _T("09510046") + strChecksum + _T("041400");
		sDataTemp = _T("09510047") + sDataTemp + _T("00");
		SetDlgItemText(IDC_EDIT_KEY, strSendKeyCommand + _T("\r\n") + sDataTemp);

		SendComData(strSendKeyCommand, board);
		CString strBackData;
		for (burnredayback = 0; burnredayback<10;burnredayback++)
		{
			if (board == _T("right"))
			{
				strBackData = m_strCom5Data;
			}
			else
			{
				strBackData = m_strCom6Data;
			}
			if (-1 != strBackData.Find(_T("ALREADY OK")))
			{
				SendComData(sDataTemp, board);
				break;
			}
			else
			{
				Sleep(200);
			}
			if (burnredayback == 9)
			{
				if (board == _T("right"))
				{
					m_ban1 += _T("\r\nKEY烧录NG\r\n");
					ShowResult(RED, m_ban1, 0);
					ShowMessage(RED, _T("等待显示器回传超时\r\n烧录NG"), 0);
					strShowMessage.Format(_T("等待显示器回传超时"));
					WriteLogMessage(3, strShowMessage);
				}
				else
				{
					m_ban2 += _T("\r\nKEY烧录NG\r\n");
					ShowResult1(RED, m_ban1, 0);
					ShowMessage1(RED, _T("等待显示器回传超时\r\n烧录NG"), 0);
					strShowMessage.Format(_T("等待显示器回传超时"));
					WriteLogMessage14(3, strShowMessage);
				}
			}
		}
	}
	return strChecksum;
}

////////////////

void CCOMMDlg::SendComData(CString str,CString board)
{
	PrintLog("串口发送:", FALSE);
	PrintLog(str, FALSE);
	CByteArray hexdata;
    int len = String2Hex(str, hexdata); //此处返回的len可以用于计算发送了多少个十六进制数
	//字符串转换成了字节数组
	//CString LEN;
	//LEN.Format(_T("%d"), len);
	//AfxMessageBox(LEN);
	if (board==_T("right"))
	{
		m_Comm5.SetOutput(COleVariant(hexdata)); //发送十六进制数据
	}
	else
	{
		m_Comm6.SetOutput(COleVariant(hexdata)); //发送十六进制数据
	}
}

UINT Thread_BurnKeyLeft(LPVOID lpParam)
{
	CCOMMDlg *tDlg = (CCOMMDlg*)lpParam;
	CString strShowMessage("");
	CString strCRCChecksum("");
	int showwait1 = 1;
	int burndelay = 0;
	BOOL HDMI_test;//add by hjy
	BOOL VGA_test;
	//*************************************在这里添加烧key的代码**************************************************
	
	while (true)
	{
		
		CString strShowMessage;
		BOOL AllComrTestResult1 = FALSE;
	//	boolIsComTest1 = false;
		if (boolIsComTest1)
		{
		
			if (TotalTime > deley)
			{
				boolIsComTest1 = FALSE;
				if (AllComrTestResult1)
				{					
					strSubResult1 = _T("TEST=NG,");
					tDlg->m_ban2 += _T("通道测试NG");
					tDlg->ShowResult(RED, tDlg->m_ban2, 0);
					tDlg->OnStopTimer();
				}
			}
			
			
			if (TestData.Find(_T("HDMI1")) != -1)
			{
				tDlg->SendComData(_T("07510012000000"), _T("left"));
				int num = TestData.Find(_T("HDMI1等待"));
				num += 9;
				CString cutdata;
				cutdata = TestData.Mid(num, 1);
				int waittime;
				waittime = _tstoi(LPCTSTR(cutdata)) * 1000;
				Sleep(waittime);
				tDlg->SendComData(_T("07510033000000"), _T("left"));
				Sleep(150);
				if (m_strCom6Data.Find("HDMI1 OK") != -1)
				{
					HDMI_test = TRUE;//add by hjy
					strShowMessage.Format(_T("HDMI1测试PASS"));
					tDlg->ShowInfo(strShowMessage, 4);
					AllComrTestResult1 = TRUE;
				}
				else if(m_strCom6Data.Find("HDMI1 OK") != -1)
				{
					HDMI_test = FALSE;//add by hjy
					strShowMessage.Format(_T("HDMI1测试NG"));
					tDlg->ShowInfo(strShowMessage, 4);
					AllComrTestResult1 = FALSE;
				}
				else
				{
					HDMI_test = FALSE;//add by hjy
					strShowMessage.Format(_T("无HDMI信号,HDMI1测试NG"));
					tDlg->ShowInfo(strShowMessage, 4);
					AllComrTestResult1 = FALSE;
				}
			}
			if (TestData.Find(_T("VGA")) != -1)
			{
				tDlg->SendComData(_T("07510010000000"), _T("left"));
				int num = TestData.Find(_T("VGA等待"));
				num += 7;
				CString cutdata;
				cutdata = TestData.Mid(num, 1);
				int waittime;
				waittime = _tstoi(LPCTSTR(cutdata)) * 1000;
				Sleep(waittime);
				tDlg->SendComData(_T("07510033000000"), _T("left"));
				Sleep(150);
				if (m_strCom6Data.Find("PC OK") != -1)
				{
					VGA_test = TRUE;
					strShowMessage.Format(_T("VGA测试PASS"));
					tDlg->ShowInfo(strShowMessage, 4);
					AllComrTestResult1 = TRUE;
				}
				else if (m_strCom6Data.Find("PC NG") != -1)
				{
					VGA_test = FALSE;
					strShowMessage.Format(_T("VGA测试NG"));
					tDlg->ShowInfo(strShowMessage, 4);
					AllComrTestResult1 = FALSE;
				}
				else
				{
					VGA_test = FALSE;
					strShowMessage.Format(_T("无VGA信号,VGA测试NG"));
					tDlg->ShowInfo(strShowMessage, 4);
					AllComrTestResult1 = FALSE;
				}
			}
			if (AllComrTestResult1)
			{
				tDlg->L_HDMIVGA_TEST = TRUE;//add by hjy
				tDlg->m_edtBan2.SetFont(&tDlg->m_ftCtrl);
				boolIsComTest1 = FALSE;
				strSubResult1= _T("TEST=OK,");
				tDlg->m_ban2 = _T("通道测试OK");
				tDlg->ShowResult1(GREEN, tDlg->m_ban2, 0);
			}
			else
			{
				tDlg->m_edtBan2.SetFont(&tDlg->m_ftCtrl);
				tDlg->L_HDMIVGA_TEST = FALSE;//add by hjy
				if (!HDMI_test && !VGA_test)
				{
					tDlg->m_ban2 = _T("通道测试NG");
					tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
				}
				else if (!HDMI_test)
				{
					tDlg->m_ban2 = _T("HDMI测试NG");
					tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
				}
				else
				{
					tDlg->m_ban2 = _T("VGA测试NG");
					tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
				}
			}
		}
		else
		{
			AllComrTestResult1 = true;
		}
#if 0
		if (tDlg->IsRightFirstConnect)
		{
			if (tDlg->boolIsBurnMac1)
			{
				tDlg->ExecuteBurnMac(2);//add by hjy
				tDlg->boolIsBurnMac1 = FALSE;
			}
		}
#endif
		while (boolScanDataOK1&&boolTestOK1&&AllComrTestResult1)
		{
			CString getkeymsg = _T("");
			CString DirectoryName = _T("");
			CString getkeyresult;

			for (int i = 1; i < 6; i++) 
			{
				tDlg->WriteLogMessage14(i, _T(""));
			}

			GetCurrentDirectory(300, KeyFilePath1.GetBuffer(300));  //取得当前运行路径
			KeyFilePath1.ReleaseBuffer();
			DirectoryName = strLotSN1;
			if (DirectoryName.Find("/") != -1)
			{
				DirectoryName.Replace("/", "_");
			}
			KeyFilePath1 = KeyFilePath1 + "\\" + DirectoryName;
		/*	tDlg->WriteLogMessage14(1, _T("本地烧key！"));

			tDlg->ClearEdit();
			m_strCom6Data = "";
			CString strKeyNum;*/
			//CString strCRCChecksum;
			//GetCurrentDirectory(300, KeyFilePath.GetBuffer(300));  //取得当前运行路径
			//KeyFilePath.ReleaseBuffer();
			//DirectoryName = "HDCP2.2_KEY\\9U4 KTC 1000";//路径写死了
			//if (tDlg->iKeyNum <= 999)//选择路径下哪一个bin文件
			//	strKeyNum.Format("%d", tDlg->iKeyNum++);
			//else
			//{
			//	tDlg->iKeyNum = 0;
			//	strKeyNum.Format("%d", tDlg->iKeyNum++);
			//}
			//CString KeyFileName = _T("MST9U4_HDCPKEY_") + strKeyNum + _T(".bin");     //Key name
			//CString KeyFilePath_Name("");     //Key Path+name
			//KeyFilePath_Name = KeyFilePath + "\\" + DirectoryName + "\\" + KeyFileName;
			//tDlg->PrintLog("本地烧key，准备打开key的路径", TRUE);
			//tDlg->PrintLog(KeyFilePath_Name, TRUE);
			//strCRCChecksum = tDlg->ReadHdcp22Data_Local(KeyFilePath_Name, _T("left"));
			//int count = 0;
			//int burnredayback;
			//BOOL IsSendKeyCommand = FALSE;
			//if (!IsSendKeyCommand)//已过
			//{
			//	for (burnredayback = 0; burnredayback < 50; burnredayback++)
			//	{
			//		if (-1 != m_strCom6Data.Find(_T("ALREADY OK")))
			//		{
			//			//AfxMessageBox(tDlg->m_strKeyCommand);
			//			IsSendKeyCommand = true;
			//			tDlg->PrintLog("查收到ALREADY OK，key发送！", TRUE);
			//			//Sleep(3000);
			//			tDlg->PrintLog("主线程发送", TRUE);
			//			tDlg->SendComData(tDlg->m_strKeyCommand, "left");
			//			count++;
			//			CString strBackData;
			//			strBackData.Format("%d", count);
			//			tDlg->SetDlgItemText(IDC_EDIT_KEY, strBackData);
			//			break;
			//		}
			//		else
			//		{
			//			Sleep(100);
			//		}
			//	}
			//}
			//Sleep(100);
			//GetCurrentDirectory(300, KeyFilePath1.GetBuffer(300));  //取得当前运行路径
			//KeyFilePath1.ReleaseBuffer();
			//DirectoryName = strLotSN1;
			//if (DirectoryName.Find("/") != -1)
			//{
			//	DirectoryName.Replace("/", "_");
			//}
			//KeyFilePath1 = KeyFilePath1 + "\\" + DirectoryName;

#ifdef DEBUG_BURNKEY
			CString KeyFileName = _T("HDCPKEY228_2B6.bin");     //Key name
			CString KeyFilePath_Name("");     //Key Path+name
			KeyFilePath_Name = KeyFilePath1 + "\\" + KeyFileName;
			strCRCChecksum = tDlg->ReadHdcp14Data(KeyFilePath_Name, _T("left"));
#else
			//******************此处为从keylog.txt中读取key名字和路径的函数**********************
			m_dwPos = 0;
			CString m_id;
			CString strline;//定义一个变量用于接收读取的一行内容
			CStdioFile file;//定义一个CStdioFile类的对象 file
			CString strKeylogname;//定义一个变量用于接收读取的一行内容
			CString KeyFileName("");     //Key name
			CString KeyFilePath_Name("");     //Key Path+name
			CString m_strKeylog; //Keylog文件


			strKeylogname.Format(_T("%s.txt"), strLotSN1);
			if (strKeylogname.Find("/") != -1)
			{
				strKeylogname.Replace("/", "_");
			}
			m_strKeylog = KeyFilePath1 + "\\" + strKeylogname;///Keylog文件全路径
															 //	m_strKeylog += "\\FUN201005100419150102020.txt";//基板测试修改，写死文件名
															 //	AfxMessageBox(m_strKeylog);

			if (!PathFileExists(m_strKeylog)) {
				////tDlg->StopSend();
				tDlg->ShowMessage1(RED, _T("左板未找到从MES获取的Keylog文件！"), 0);
				tDlg->WriteLogMessage14(1, _T("左板未找到从MES获取的Keylog文件！"));
				tDlg->m_ban2 += _T("MES:NG");
				tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
				tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
				boolTestOK1 = FALSE;
				boolScanDataOK1 = false;
				break;
			}
			Sleep(100);
			BOOL flag = file.Open(m_strKeylog, CFile::modeRead);//open函数需要传两个参数，前一个是文件路径，后一个是文件的打开模式
			if (flag == FALSE)
			{
				////tDlg->StopSend();
				AfxMessageBox("左板从MES获取的Keylog文件打开失败！");
				strShowMessage.Format(_T("左板从MES获取的Keylog文件打开失败！"));
				tDlg->WriteLogMessage14(1, strShowMessage);
				tDlg->m_ban2 += _T("MES:NG");
				tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
				tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
				boolScanDataOK1 = false;
				boolTestOK1 = FALSE;
				break;
			}
			else
			{//测试时加的
				strShowMessage.Format(_T("左板从MES获取的Keylog文件打开成功！"));
				tDlg->WriteLogMessage14(1, strShowMessage);
				file.Seek(m_dwPos, CFile::begin);
				//int N;
				//N = 0;
				while (file.ReadString(strline) != FALSE)
				{
					//CString line;
					//line.Format("strline:%s", strline);
					//AfxMessageBox(line);

					//m_dwPos = file.GetPosition();//获取当前文件指针
					//m_id = strtok(strline.GetBuffer(0), "\n");//分隔文件数据，取不同keyname
					m_id = strline;

					if (-1 != m_id.Find(_T("!")) || -1 != m_id.Find(_T(",")) || -1 != m_id.Find(_T("->")) || -1 != m_id.Find(_T("1,")) || -1 != m_id.Find(_T("0,")))
					{
						//CString mid;
						//mid.Format("m_id:%s", m_id);
						//AfxMessageBox(mid);
						getkeyresult = m_id.Left(1);
						if (getkeyresult != "1")
						{
							////tDlg->StopSend();
							tDlg->ShowMessage1(BLUE, _T("左板从mes接收KEY文件失败，请检查数据库预置情况"), 0);
							strShowMessage.Format(_T("左板从mes接收KEY文件失败，请检查数据库预置情况"));
							AfxMessageBox(_T("左板从mes接收KEY文件失败，请检查数据库预置情况"));
							tDlg->WriteLogMessage14(2, strShowMessage);
							tDlg->m_ban2 += _T("GETKEY:NG");
							tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
							tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
							boolScanDataOK1 = false;
							boolTestOK1 = FALSE;
							//IsSendkeyOK = FALSE;
							break;
						}
						else
						{
							tDlg->ShowMessage1(BLUE, _T("左板从mes接收KEY文件成功,\r\n等待烧录结果..."), 0);
							strShowMessage.Format(_T("左板从mes接收KEY文件成功,等待烧录结果..."));
							tDlg->WriteLogMessage14(2, strShowMessage);
							break;
						}

					}

					char *pStr = m_id.GetBuffer(m_id.GetLength()); //取得str对象的原始字符串
					int nBufferSize = MultiByteToWideChar(CP_UTF8, 0, pStr, -1, NULL, 0); //取得所需缓存的多少
					wchar_t *pBuffer = (wchar_t*)malloc(nBufferSize * sizeof(wchar_t));//申请缓存空间
					MultiByteToWideChar(CP_UTF8, 0, pStr, -1, pBuffer, nBufferSize * sizeof(wchar_t));//转码
					CString KEYNAME("");
					KeyFileName = pStr;
					KeyFilePath_Name = pStr;
					if (-1 != KeyFileName.Find("?"))
					{
						KeyFileName = KeyFileName.Mid(1);
					}
					//	    file.Close();


					//*************************传输key文件************************************
					
					KeyFilePath_Name = KeyFilePath1 + "\\" + KeyFileName;//8.13更改，增加以流水号为名的文件夹放keylog和keyname
					if(KEYOrder.Find("HDCP14")!= -1)
						strCRCChecksum = tDlg->ReadHdcp14Data(KeyFilePath_Name, _T("left"));
					else if(KEYOrder.Find("HDCP22") != -1)
						strCRCChecksum = tDlg->ReadHdcp22Data(KeyFilePath_Name, _T("left"));//add by hjy
					strShowMessage.Format(_T("计算CRC:%s"), strCRCChecksum);
					tDlg->WriteLogMessage14(3, strShowMessage);
					tDlg->ShowInfo(strShowMessage, 4);

				}
				//*********************************************烧key代码结束************************************************************		
			}
#endif
			//分析回发数据
			while (true)
			{
				Sleep(1000);
				if (m_strCom6Data.Find("HDCP14 OK") != -1&&m_strCom6Data.Find(")") != -1)
				{
					int crclen;
					CString strCutCRC;
					crclen = m_strCom6Data.Find("CRC") + 4;
					strCutCRC = m_strCom6Data.Mid(crclen, 4);
					strShowMessage.Format(_T("显示器回传CRC%s"), strCutCRC);
					tDlg->WriteLogMessage14(4, strShowMessage);
					if (strCRCChecksum == strCutCRC)
					{
						tDlg->m_ban2 = _T("KEY烧录成功\r\n");
						tDlg->ShowResult1(GREEN, tDlg->m_ban2, 0);
						strSubResult1 += _T("BURNKEY=OK,");
						tDlg->WriteResultMES(LotSN2, "PASS", "BURN:PASS", 2);
						strShowMessage.Format(_T("烧录成功"));
						tDlg->WriteLogMessage14(5, strShowMessage);
						tDlg->ShowPass(2);
						tDlg->ShowMessage1(GREEN, _T("烧录成功"), 0);
						Burnresult1 = true;
						boolScanDataOK1 = false;
						boolTestOK1 = FALSE;
						burndelay = 0;
						break;
					}
					else
					{
						tDlg->m_ban2 += _T("\r\nKEY烧录NG\r\n");
						tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
						tDlg->ShowMessage1(RED, _T("显示器回传CRC校验失败\r\n烧录NG"), 0);
						strShowMessage.Format(_T("显示器回传CRC校验失败"));
						tDlg->WriteLogMessage14(5, strShowMessage);
						Burnresult1 = false;
						strSubResult1 += _T("BURNKEY=NG,");
						tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
						boolScanDataOK1 = false;
						boolTestOK1 = FALSE;
						burndelay = 0;
						////tDlg->StopSend();
						break;
					}
				}
				else if (m_strCom6Data.Find("HDCP14 NG") != -1)
				{
					tDlg->m_ban2 += _T("\r\nKEY烧录NG\r\n");
					tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
					tDlg->ShowMessage1(RED, _T("显示器回传HDCP14 NG\r\n烧录NG"), 0);
					strShowMessage.Format(_T("显示器回传HDCP14 NG"));
					strSubResult1 += _T("BURNKEY=NG,");
					tDlg->WriteLogMessage14(5, strShowMessage);
					Burnresult1 = false;
					tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
					boolScanDataOK1 = false;
					boolTestOK1 = FALSE;
					burndelay = 0;
					////tDlg->StopSend();
					break;
				}
				//add by hjy
				else if (m_strCom6Data.Find("HDCP22 OK") != -1 && m_strCom6Data.Find(")") != -1)
				{
					int crclen;
					CString strCutCRC;
					crclen = m_strCom6Data.Find("CRC") + 4;
					strCutCRC = m_strCom6Data.Mid(crclen, 4);
					strShowMessage.Format(_T("显示器回传CRC%s"), strCutCRC);
					tDlg->WriteLogMessage14(4, strShowMessage);
					if (strCRCChecksum == strCutCRC)
					{
						tDlg->m_ban2 = _T("KEY烧录成功\r\n");
						tDlg->ShowResult1(GREEN, tDlg->m_ban2, 0);
						strSubResult1 += _T("BURNKEY=OK,");
						tDlg->WriteResultMES(LotSN2, "PASS", "BURN:PASS", 2);
						strShowMessage.Format(_T("烧录成功"));
						tDlg->WriteLogMessage14(5, strShowMessage);
						tDlg->ShowPass(2);
						tDlg->ShowMessage1(GREEN, _T("烧录成功"), 0);
						Burnresult1 = true;
						boolScanDataOK1 = false;
						boolTestOK1 = FALSE;
						burndelay = 0;
						break;
					}
					else
					{
						tDlg->m_ban2 += _T("\r\nKEY烧录NG\r\n");
						tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
						tDlg->ShowMessage1(RED, _T("显示器回传CRC校验失败\r\n烧录NG"), 0);
						strShowMessage.Format(_T("显示器回传CRC校验失败"));
						tDlg->WriteLogMessage14(5, strShowMessage);
						Burnresult1 = false;
						strSubResult1 += _T("BURNKEY=NG,");
						tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
						boolScanDataOK1 = false;
						boolTestOK1 = FALSE;
						burndelay = 0;
						////tDlg->StopSend();
						break;
					}
				}
				else if (m_strCom6Data.Find("HDCP22 NG") != -1)
				{
					tDlg->m_ban2 += _T("\r\nKEY烧录NG\r\n");
					tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
					tDlg->ShowMessage1(RED, _T("显示器回传HDCP22 NG\r\n烧录NG"), 0);
					strShowMessage.Format(_T("显示器回传HDCP22 NG"));
					strSubResult1 += _T("BURNKEY=NG,");
					tDlg->WriteLogMessage14(5, strShowMessage);
					Burnresult1 = false;
					tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
					boolScanDataOK1 = false;
					boolTestOK1 = FALSE;
					burndelay = 0;
					////tDlg->StopSend();
					break;
				}
				//////////////////
				else
				{
					tDlg->ShowMessage1(BLUE, _T("key烧录中..."), 0);
					if (burndelay>5)
					{
						tDlg->m_ban2 += _T("\r\nKEY烧录NG\r\n");
						tDlg->ShowResult1(RED, tDlg->m_ban2, 0);
						tDlg->ShowMessage1(RED, _T("等待显示器回传结果超时\r\n烧录NG"), 0);
						strShowMessage.Format(_T("等待显示器回传结果超时"));
						strSubResult1 += _T("BURNKEY=NG,");
						tDlg->WriteLogMessage14(5, strShowMessage);
						Burnresult1 = false;
						tDlg->WriteResultMES(LotSN2, "FAIL", "BURN:NG\r\n", 2);
						boolScanDataOK1 = false;
						boolTestOK1 = FALSE;
						burndelay = 0;
						////tDlg->StopSend();
						break;
					}
					else
					{
						burndelay++;
					}
				}
			}


			tDlg->selectmode();
			int Exitcount = 1;
			if (Burnresult1)
			{

				if (tDlg->IsResultOK(Burnresult1, 2))
				{
					Burnresult1 = false;
					tDlg->ShowMessage1(GREEN, _T("气缸抬起"), 0);

				}
				else
				{
					if (showwait1)
					{
						tDlg->ShowMessage1(GREEN, _T("等待右板..."), 0);
						showwait1 = 0;
					}
					//Sleep(1000);
					//Exitcount++;
					//if (Exitcount>deley)
					//{
					//	tDlg->ShowMessage1(GREEN, _T("等待右板超时"), 0);
					//	break;
					//}
				}

			}
		}
	}
	return NULL;
}

UINT Thread_BurnKeyRight(LPVOID lpParam)
{
	CCOMMDlg *tDlg = (CCOMMDlg*)lpParam;
	CString strShowMessage("");
	CString strCRCChecksum("");
	int showwait = 1;
	int burndelay = 0;
	BOOL VGA_test;//add by hjy
	BOOL HDMI_test;//add by hjy
	/*
	if (KEYOrder.Find("HDCP14") != -1)
		AfxMessageBox("14");
	else if (KEYOrder.Find("HDCP22") != -1)
		AfxMessageBox("22");
	else
		AfxMessageBox("emp");*/
	//*************************************在这里添加烧key的代码**************************************************

	while (true)
	{
		CString strShowMessage;
		BOOL AllComrTestResult = FALSE;
	//	boolIsComTest = false;

		if (boolIsComTest)
		{
			//tDlg->MessageBox("进入通道测试");
			if (TotalTime > deley)
			{
				boolIsComTest = FALSE;
				if (AllComrTestResult)
				{
					strSubResult = _T("TEST=NG,");
					tDlg->m_ban1 += _T("通道测试NG");
					tDlg->ShowResult(RED, tDlg->m_ban1, 0);
					tDlg->OnStopTimer();
				}
			}		
			if (TestData.Find(_T("HDMI1")) != -1)
			{
				tDlg->SendComData(_T("07510012000000"), _T("right"));
				int num = TestData.Find(_T("HDMI1等待"));
				num += 9;
				CString cutdata;
				cutdata = TestData.Mid(num, 1);
				int waittime;
				waittime = _tstoi(LPCTSTR(cutdata)) * 1000;
				Sleep(waittime);
				tDlg->SendComData(_T("07510033000000"), _T("right"));
				Sleep(150);
				if (m_strCom5Data.Find("HDMI1 OK") != -1)
				{
					HDMI_test = TRUE;
					strShowMessage.Format(_T("HDMI1测试PASS"));
					tDlg->ShowInfo(strShowMessage, 3);
					AllComrTestResult = TRUE;
				}
				else if(m_strCom5Data.Find("HDMI1 NG") != -1)
				{
					HDMI_test = FALSE;
					strShowMessage.Format(_T("HDMI1测试NG"));
					tDlg->ShowInfo(strShowMessage, 3);
					AllComrTestResult = FALSE;
				}
				else
				{
					HDMI_test = FALSE;
					strShowMessage.Format(_T("无HDMI1信号，HDMI1测试NG"));
					tDlg->ShowInfo(strShowMessage, 3);
					AllComrTestResult = FALSE;
				}
			}
			if (TestData.Find(_T("VGA")) != -1)
			{
				tDlg->SendComData(_T("07510010000000"), _T("right"));
				int num = TestData.Find(_T("VGA等待"));
				num += 7;
				CString cutdata;
				cutdata = TestData.Mid(num, 1);
				int waittime;
				waittime = _tstoi(LPCTSTR(cutdata)) * 1000;
				Sleep(waittime);
				tDlg->SendComData(_T("07510033000000"), _T("right"));
				Sleep(150);
				if (m_strCom5Data.Find("PC OK") != -1)
				{
					strShowMessage.Format(_T("VGA测试PASS"));
					VGA_test = TRUE;
					tDlg->ShowInfo(strShowMessage, 3);
					AllComrTestResult = TRUE;
				}
				else if (m_strCom5Data.Find("PC NG") != -1)
				{
					VGA_test = FALSE;
					strShowMessage.Format(_T("VGA测试NG"));
					tDlg->ShowInfo(strShowMessage, 3);
					AllComrTestResult = FALSE;
				}
				else
				{
					VGA_test = FALSE;
					strShowMessage.Format(_T("无VGA信号,VGA测试NG"));
					tDlg->ShowInfo(strShowMessage, 3);
					AllComrTestResult = FALSE;
				}
			}
			if (AllComrTestResult)
			{
				tDlg->m_edtBan1.SetFont(&tDlg->m_ftCtrl);
				
				tDlg->R_HDMIVGA_TEST = TRUE;//add by hjy
				boolIsComTest = FALSE;
				strSubResult = _T("TEST=OK,");
				tDlg->m_ban1 = _T("通道测试OK");
				tDlg->ShowResult(GREEN, tDlg->m_ban1, 0);
			}
			else
			{
				tDlg->m_edtBan1.SetFont(&tDlg->m_ftCtrl);
				tDlg->R_HDMIVGA_TEST = FALSE;//add by hjy
				if (!VGA_test && !HDMI_test)
				{
					tDlg->m_ban1 = _T("通道测试NG");
					tDlg->ShowResult(RED, tDlg->m_ban1, 0);
				}
				else if (!HDMI_test)
				{
					tDlg->m_ban1 = _T("HDMI测试NG");
					tDlg->ShowResult(RED, tDlg->m_ban1, 0);
				}
				else
				{
					tDlg->m_ban1 = _T("VGA测试NG");
					tDlg->ShowResult(RED, tDlg->m_ban1, 0);
				}
			}
				
		}
		else
		{
			AllComrTestResult = TRUE;//add by hjy-2023-6-29!!!
		}
#if 0
		if (tDlg->IsRightFirstConnect)
		{
			if (tDlg->boolIsBurnMac)
			{
		//		tDlg->ExecuteBurnMac(1); //add by hjy
				tDlg->boolIsBurnMac = FALSE;
			}
		}

#endif 
		//tDlg->m_ban1 = _T("直接进行烧key测试");
		//tDlg->ShowResult(GREEN, tDlg->m_ban1, 0);
		//while (AllComrTestResult)
		while (boolScanDataOK&&boolTestOK&&AllComrTestResult)
		{
			CString getkeymsg = _T("");
			CString DirectoryName = _T("");
			CString getkeyresult;

			for (int i = 1; i < 6; i++) 
			{
				tDlg->WriteLogMessage(i, _T(""));
			}
			/*tDlg->WriteLogMessage(1, _T("本地烧key！"));
			tDlg->OnBnClickedButtonExecute();
			strCRCChecksum = CRCCHECKSUM;*/

			GetCurrentDirectory(300, KeyFilePath.GetBuffer(300));  //取得当前运行路径
			KeyFilePath.ReleaseBuffer();

			//strLotSN = "2";
			DirectoryName = strLotSN;
			if (DirectoryName.Find("/") != -1)
			{
				DirectoryName.Replace("/", "_");
			}
			KeyFilePath = KeyFilePath + "\\" + DirectoryName;//进入文件夹

#ifdef DEBUG_BURNKEY
			CString KeyFileName=_T("HDCPKEY155_FF.bin");     //Key name
			CString KeyFilePath_Name("");     //Key Path+name
			KeyFilePath_Name = KeyFilePath + "\\" + KeyFileName;
			strCRCChecksum = tDlg->ReadHdcp14Data(KeyFilePath_Name, _T("right"));
#else
			//******************此处为从keylog.txt中读取key名字和路径的函数**********************
			m_dwPos = 0;
			CString m_id;
			CString strline;//定义一个变量用于接收读取的一行内容
			CStdioFile file;//定义一个CStdioFile类的对象 file
			CString strKeylogname;//定义一个变量用于接收读取的一行内容
			CString KeyFileName("");     //Key name
			CString KeyFilePath_Name("");     //Key Path+name
			CString m_strKeylog; //Keylog文件


			strKeylogname.Format(_T("%s.txt"), strLotSN);
			if (strKeylogname.Find("/") != -1)
			{
				strKeylogname.Replace("/", "_");
			}
			m_strKeylog = KeyFilePath + _T("\\") + strKeylogname;	//Keylog文件全路径  
															 //	m_strKeylog += "\\FUN201005100419150102020.txt";//基板测试修改，写死文件名
															 //	AfxMessageBox(m_strKeylog);

			if (!PathFileExists(m_strKeylog)) {
				////tDlg->StopSend();
				tDlg->ShowMessage(RED, _T("右板未找到从MES获取的Keylog文件！"), 0);
				Sleep(5000);
				tDlg->WriteLogMessage(1, _T("右板未找到从MES获取的Keylog文件！"));
				tDlg->m_ban1 += _T("MES:NG");
				tDlg->ShowResult(RED, tDlg->m_ban1, 0);
				tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
				boolTestOK = FALSE;
				boolScanDataOK = false;
				break;
			}
			/*else
			{
				tDlg->m_ban1 = _T("找到2.txt文件了");
				Sleep(5000);
				tDlg->ShowResult(GREEN, tDlg->m_ban1, 0);
			}*/

			Sleep(100);
			BOOL flag = file.Open(m_strKeylog, CFile::modeRead);//open函数需要传两个参数，前一个是文件路径，后一个是文件的打开模式
			if (flag == FALSE)
			{
				////tDlg->StopSend();
				AfxMessageBox("右板从MES获取的Keylog文件打开失败！");
				strShowMessage.Format(_T("右板从MES获取的Keylog文件打开失败！"));
				tDlg->WriteLogMessage(1, strShowMessage);
				tDlg->m_ban1 += _T("MES:NG");
				tDlg->ShowResult(RED, tDlg->m_ban1, 0);
				tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
				boolScanDataOK = false;
				boolTestOK = FALSE;
				break;
			}
			else
			{//测试时加的
				strShowMessage.Format(_T("右板从MES获取的Keylog文件打开成功！"));
				tDlg->WriteLogMessage(1, strShowMessage);
				file.Seek(m_dwPos, CFile::begin);
				//int N;
				//N = 0;
				while (file.ReadString(strline) != FALSE)
				{
					//CString line;
					//line.Format("strline:%s", strline);
					//AfxMessageBox(line);

					//m_dwPos = file.GetPosition();//获取当前文件指针
					//m_id = strtok(strline.GetBuffer(0), "\n");//分隔文件数据，取不同keyname
					m_id = strline;

					if (-1 != m_id.Find(_T("!")) || -1 != m_id.Find(_T(",")) || -1 != m_id.Find(_T("->")) || -1 != m_id.Find(_T("1,")) || -1 != m_id.Find(_T("0,")))
					{
						//CString mid;
						//mid.Format("m_id:%s", m_id);
						//AfxMessageBox(mid);
						getkeyresult = m_id.Left(1);
						if (getkeyresult != "1")
						{
							////tDlg->StopSend();
							tDlg->ShowMessage(BLUE, _T("右板接收KEY文件失败，请检查数据库预置情况"), 0);
							strShowMessage.Format(_T("右板接收KEY文件失败，请检查数据库预置情况"));
							AfxMessageBox(_T("右板接收KEY文件失败，请检查数据库预置情况"));
							tDlg->WriteLogMessage(2, strShowMessage);
							tDlg->m_ban1 += _T("GETKEY:NG");
							tDlg->ShowResult(RED, tDlg->m_ban1, 0);
							tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
							boolScanDataOK = false;
							boolTestOK = FALSE;
							//IsSendkeyOK = FALSE;
							break;
						}
						else
						{
							tDlg->ShowMessage(BLUE, _T("右板从mes接收KEY文件成功,\r\n等待烧录结果..."), 0);
							Sleep(5000);
							strShowMessage.Format(_T("右板从mes接收KEY文件成功,等待烧录结果..."));
							tDlg->WriteLogMessage(2, strShowMessage);
							break;
						}
					}

					char *pStr = m_id.GetBuffer(m_id.GetLength()); //取得str对象的原始字符串
					int nBufferSize = MultiByteToWideChar(CP_UTF8, 0, pStr, -1, NULL, 0); //取得所需缓存的多少
					wchar_t *pBuffer = (wchar_t*)malloc(nBufferSize * sizeof(wchar_t));//申请缓存空间
					MultiByteToWideChar(CP_UTF8, 0, pStr, -1, pBuffer, nBufferSize * sizeof(wchar_t));//转码
					CString KEYNAME("");
					KeyFileName = pStr;
					KeyFilePath_Name = pStr;
					if (-1 != KeyFileName.Find("?"))
					{
						KeyFileName = KeyFileName.Mid(1);
					}
					//	    file.Close();


					//*************************传输key文件************************************
					KeyFilePath_Name = KeyFilePath + "\\" + KeyFileName;//8.13更改，增加以流水号为名的文件夹放keylog和keyname
					if (KEYOrder.Find("HDCP14") != -1)
					{
						strCRCChecksum = tDlg->ReadHdcp14Data(KeyFilePath_Name, _T("right"));
					}
						
					else if (KEYOrder.Find("HDCP22") != -1)
					{
						strCRCChecksum = tDlg->ReadHdcp22Data(KeyFilePath_Name, _T("right"));//add by hjy
					}

					strShowMessage.Format(_T("计算CRC:%s"), strCRCChecksum);
					tDlg->WriteLogMessage(3, strShowMessage);
					tDlg->ShowInfo(strShowMessage, 3);

				}
				//*********************************************烧key代码结束************************************************************		
			}
#endif
			//分析回发数据
			while (true)
			{
				Sleep(1000);
				if (m_strCom5Data.Find("HDCP14 OK") != -1&& m_strCom5Data.Find(")") != -1)
				{
					int crclen;
					CString strCutCRC;
					crclen = m_strCom5Data.Find("CRC") + 4;
					strCutCRC = m_strCom5Data.Mid(crclen, 4);
					strShowMessage.Format(_T("显示器回传CRC%s"), strCutCRC);
					tDlg->WriteLogMessage(4, strShowMessage);
					if (strCRCChecksum == strCutCRC)
					{
						tDlg->m_ban1 = _T("KEY烧录成功\r\n");
						tDlg->ShowResult(GREEN, tDlg->m_ban1, 0);
						strSubResult += _T("BURNKEY=OK,");
						tDlg->WriteResultMES(LotSN, "PASS", "BURN:PASS", 1);
						strShowMessage.Format(_T("烧录成功"));
						tDlg->WriteLogMessage(5, strShowMessage);
						tDlg->ShowPass(1);
						tDlg->ShowMessage(GREEN, _T("烧录成功"), 0);
						Burnresult = true;
						boolScanDataOK = false;
						boolTestOK = FALSE;
						burndelay = 0;						
						break;
					}
					else
					{
						tDlg->m_ban1 += _T("\r\nKEY烧录NG\r\n");
						tDlg->ShowResult(RED, tDlg->m_ban1, 0);
						tDlg->ShowMessage(RED, _T("显示器回传CRC校验失败\r\n烧录NG"), 0);
						strShowMessage.Format(_T("显示器回传CRC校验失败"));
						tDlg->WriteLogMessage(5, strShowMessage);
						Burnresult = false;
						strSubResult += _T("BURNKEY=NG,");
						tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
						boolScanDataOK = false;
						boolTestOK = FALSE;
						burndelay = 0;	
						////tDlg->StopSend();
						break;
					}
				}
				else if(m_strCom5Data.Find("HDCP14 NG") != -1)
				{
					tDlg->m_ban1 += _T("\r\nKEY烧录NG\r\n");
					tDlg->ShowResult(RED, tDlg->m_ban1, 0);
					tDlg->ShowMessage(RED, _T("显示器回传HDCP14 NG\r\n烧录NG"), 0);
					strShowMessage.Format(_T("显示器回传HDCP14 NG"));
					tDlg->WriteLogMessage(5, strShowMessage);
					Burnresult = false;
					strSubResult += _T("BURNKEY=NG,");
					tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
					boolScanDataOK = false;
					boolTestOK = FALSE;
					burndelay = 0;	
					////tDlg->StopSend();
					break;
				}
				//add by hjy 
				else if (m_strCom5Data.Find("HDCP22 OK") != -1 && m_strCom5Data.Find(")") != -1)
				{
					int crclen;
					CString strCutCRC;
					crclen = m_strCom5Data.Find("CRC") + 4;
					strCutCRC = m_strCom5Data.Mid(crclen, 4);
					strShowMessage.Format(_T("显示器回传CRC%s"), strCutCRC);
					tDlg->WriteLogMessage(4, strShowMessage);
					if (strCRCChecksum == strCutCRC)
					{
						tDlg->m_ban1 = _T("KEY烧录成功\r\n");
						tDlg->ShowResult(GREEN, tDlg->m_ban1, 0);
						strSubResult += _T("BURNKEY=OK,");
						tDlg->WriteResultMES(LotSN, "PASS", "BURN:PASS", 1);
						strShowMessage.Format(_T("烧录成功"));
						tDlg->WriteLogMessage(5, strShowMessage);
						tDlg->ShowPass(1);
						tDlg->ShowMessage(GREEN, _T("烧录成功"), 0);
						Burnresult = true;
						boolScanDataOK = false;
						boolTestOK = FALSE;
						burndelay = 0;
						break;
					}
					else
					{
						tDlg->m_ban1 += _T("\r\nKEY烧录NG\r\n");
						tDlg->ShowResult(RED, tDlg->m_ban1, 0);
						tDlg->ShowMessage(RED, _T("显示器回传CRC校验失败\r\n烧录NG"), 0);
						strShowMessage.Format(_T("显示器回传CRC校验失败"));
						tDlg->WriteLogMessage(5, strShowMessage);
						Burnresult = false;
						strSubResult += _T("BURNKEY=NG,");
						tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
						boolScanDataOK = false;
						boolTestOK = FALSE;
						burndelay = 0;
						////tDlg->StopSend();
						break;
					}
				}
				else if (m_strCom5Data.Find("HDCP22 NG") != -1)
				{
					tDlg->m_ban1 += _T("\r\nKEY烧录NG\r\n");
					tDlg->ShowResult(RED, tDlg->m_ban1, 0);
					tDlg->ShowMessage(RED, _T("显示器回传HDCP22 NG\r\n烧录NG"), 0);
					strShowMessage.Format(_T("显示器回传HDCP22 NG"));
					tDlg->WriteLogMessage(5, strShowMessage);
					Burnresult = false;
					strSubResult += _T("BURNKEY=NG,");
					tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
					boolScanDataOK = false;
					boolTestOK = FALSE;
					burndelay = 0;
					////tDlg->StopSend();
					break;
				}
				////////
				else
				{
					tDlg->ShowMessage(BLUE, _T("key烧录中..."), 0);
					if (burndelay>5)
					{
						tDlg->m_ban1 += _T("\r\nKEY烧录NG\r\n");
						tDlg->ShowResult(RED, tDlg->m_ban1, 0);
						tDlg->ShowMessage(RED, _T("等待显示器回传结果超时\r\n烧录NG"), 0);
						strShowMessage.Format(_T("等待显示器回传结果超时"));
						tDlg->WriteLogMessage(5, strShowMessage);
						Burnresult = false;
						strSubResult += _T("BURNKEY=NG,");
						tDlg->WriteResultMES(LotSN, "FAIL", "BURN:NG\r\n", 1);
						boolScanDataOK = false;
						boolTestOK = FALSE;
						burndelay = 0;
						////tDlg->StopSend();
						break;
					}
					else 
					{
						burndelay++;
					}
				}
			}

			tDlg->selectmode();
			int Exitcount = 1;
			if (Burnresult)
			{
				if (booldanban)
				{
					if (!QGcontrol)
					{
						//tDlg->StopSend();
					}
					tDlg->OnStopTimer();
					Burnresult = false;					

				}
				else
				{
					if (tDlg->IsResultOK(Burnresult, 1))
					{
						Burnresult = false;
						tDlg->ShowMessage(GREEN, _T("气缸抬起"), 0);					
					}
					else
					{
						if (showwait)
						{
							tDlg->ShowMessage(GREEN, _T("等待左板..."), 0);
							showwait = 0;
						}
					}
				}
			}
		}
	}
	return NULL;
}

void CCOMMDlg::OnBnClickedButtonOpen5()
{
	// TODO: 在此添加控件通知处理程序代码
	CString csCaption;

	GetDlgItemText(IDC_BUTTON_OPEN5, csCaption);
	if (csCaption.Compare("打开串口") == 0)  //执行打开动作
	{
		if (InitComm5())
		{
			//ConnectSignTwo = true;
			GetDlgItem(IDC_COMBO_PORT5)->EnableWindow(FALSE);
			GetDlgItem(IDC_COMBO_BAUD5)->EnableWindow(FALSE);
			SetDlgItemText(IDC_BUTTON_OPEN5, "关闭串口");

			UpdateData();
			::WritePrivateProfileString("COMM5", "port", m_port5, m_strConfigFile);
			::WritePrivateProfileString("COMM5", "baudRate", m_baud5, m_strConfigFile);
		}
	}
	else //执行关闭动作
	{
		m_Comm5.SetPortOpen(FALSE);
		GetDlgItem(IDC_COMBO_PORT5)->EnableWindow();
		GetDlgItem(IDC_COMBO_BAUD5)->EnableWindow();
		SetDlgItemText(IDC_BUTTON_OPEN5, "打开串口");
		//m_bRcvSucc = false;

	}
}

void CCOMMDlg::OnBnClickedButtonOpen6()
{
	// TODO: 在此添加控件通知处理程序代码
	CString csCaption;

	GetDlgItemText(IDC_BUTTON_OPEN6, csCaption);
	if (csCaption.Compare("打开串口") == 0)  //执行打开动作
	{
		if (InitComm6())
		{
			//ConnectSignTwo = true;
			GetDlgItem(IDC_COMBO_PORT6)->EnableWindow(FALSE);
			GetDlgItem(IDC_COMBO_BAUD6)->EnableWindow(FALSE);
			SetDlgItemText(IDC_BUTTON_OPEN6, "关闭串口");

			UpdateData();
			::WritePrivateProfileString("COMM6", "port", m_port6, m_strConfigFile);
			::WritePrivateProfileString("COMM6", "baudRate", m_baud6, m_strConfigFile);
		}
	}
	else //执行关闭动作
	{
		m_Comm6.SetPortOpen(FALSE);
		GetDlgItem(IDC_COMBO_PORT6)->EnableWindow();
		GetDlgItem(IDC_COMBO_BAUD6)->EnableWindow();
		SetDlgItemText(IDC_BUTTON_OPEN6, "打开串口");
		//m_bRcvSucc = false;

	}
}


void CCOMMDlg::OnBnClickedButtonDebugTest()
{
	SendBoard();
	
	
	/*
	if (IscomTest == "Y")
	{
		boolIsComTest1 = TRUE;
	}
	else
	{
		boolIsComTest1 = FALSE;
	}

	if (IsStopburnkey == "N")
	{
		if (IscomTest == "N")
		{
			m_ban2 = m_ban2 + _T("测试PASS，等待烧录");
			strSubResult1 = _T("TEST=OK,");
		}
		UpdateData(FALSE);
		m_bLastDate2 = FALSE;

		if (boolScanDataOK1)
		{
			if (Getkeyresult)
			{
				boolTestOK1 = TRUE;//获取key完成且板卡功能测试OK
				ShowMessage1(BLUE, _T("开始烧录"), 0);
			}
			else
			{
				boolTestOK1 = FALSE;
			}
		}
		else
		{
			ShowMessage1(RED, _T("SN在MES校验失败，请重新扫码或查询数据库"), 0);
			//StopSend2();
			return;
		}
		//SnReadOkFlag=false;
	}
	else
	{
		if (IscomTest == "N")
		{
			m_ban2 = m_ban2 + _T("测试PASS");
			strSubResult1 = _T("TEST=OK,");
		}
		UpdateData(FALSE);
		m_bLastDate2 = FALSE;
		return;
	}
	*/
}
//add by hjy

CString CCOMMDlg::ExecuteCmd(CString str)
{
	SECURITY_ATTRIBUTES sa;
	HANDLE hRead, hWrite;
	sa.nLength = sizeof(SECURITY_ATTRIBUTES);
	sa.lpSecurityDescriptor = NULL;
	sa.bInheritHandle = TRUE;
	if (!CreatePipe(&hRead, &hWrite, &sa, 0))
	{
		MessageBox("Error on CreatePipe()!");
		return "";
	}
	STARTUPINFO si = { sizeof(si) };
	PROCESS_INFORMATION pi;
	si.hStdError = hWrite;
	si.hStdOutput = hWrite;
	si.wShowWindow = SW_HIDE;
	si.dwFlags = STARTF_USESHOWWINDOW | STARTF_USESTDHANDLES;
	TCHAR* cmdline = StringToChar(str);
	if (!CreateProcess(NULL, cmdline, NULL, NULL, TRUE, NULL, NULL, NULL, &si, &pi))
	{
		MessageBox("Error on CreateProcess()!");
		return "";
	}
	CloseHandle(hWrite);

	char buffer[4096];
	memset(buffer, 0, 4096);
	CString output;
	DWORD byteRead;
	while (true)
	{
		if (ReadFile(hRead, buffer, 4095, &byteRead, NULL) == NULL)
		{
			break;
		}
		output += buffer;
	}
	return output;
}
//这个函数的作用是讲CString格式的命令转化为TCHAR格式
TCHAR* CCOMMDlg::StringToChar(CString& str)
{

	int len = str.GetLength();

	TCHAR* tr = str.GetBuffer(len);

	str.ReleaseBuffer();

	return tr;
}

void CCOMMDlg::OnBnClickedButtonExecute()
{
	// TODO: 在此添加控件通知处理程序代码
	//OnBtnClear();
	ClearEdit();
	m_strCom5Data = "";
	CString strKeyNum;
	
	CString DirectoryName = _T("");
	CString strCRCChecksum;
	GetCurrentDirectory(300, KeyFilePath.GetBuffer(300));  //取得当前运行路径
	KeyFilePath.ReleaseBuffer();
	DirectoryName = "HDCP2.2_KEY\\9U4 KTC 1000";//路径写死了
//	GetDlgItemText(IDC_EDIT_KEYNUM, strKeyNum);
//	if (strKeyNum == "")
//		iKeyNum = 0;
//	else
//		iKeyNum = _ttoi(strKeyNum);

	iKeyMax = ::GetPrivateProfileInt(CONFIGMEG, _T("iKeyMax"), 999, m_strConfigFile);
	iKeyNum = ::GetPrivateProfileInt(CONFIGMEG, _T("iKeyNum"), 0, m_strConfigFile);
	if (iKeyNum <= iKeyMax)//选择路径下哪一个bin文件
		strKeyNum.Format("%d", iKeyNum);
	else
	{
		iKeyNum = 0;
		strKeyNum.Format("%d", iKeyNum);
	}

	CString KeyFileName = _T("MST9U4_HDCPKEY_") + strKeyNum + _T(".bin");     //Key name
	CString KeyFilePath_Name("");     //Key Path+name
	KeyFilePath_Name = KeyFilePath + "\\" + DirectoryName + "\\" + KeyFileName;
	PrintLog("本地烧key，准备打开key的路径", FALSE);
	PrintLog(KeyFilePath_Name, FALSE);


	strCRCChecksum = ReadHdcp22Data_Local(KeyFilePath_Name, _T("right"));
	CRCCHECKSUM = strCRCChecksum;
	bBurnKEY_LOCAL = true;
	testThread = AfxBeginThread(Thread_LocalBurnKey, (LPVOID*)(this));		
}

UINT Thread_LocalBurnKey(LPVOID lpParam)
{
	CCOMMDlg *tDlg = (CCOMMDlg*)lpParam;
	CString strShowMessage;
	BOOL IsSendKeyCommand = FALSE;
	strShowMessage.Format(_T("计算CRC:%s"), CRCCHECKSUM);
	tDlg->ShowInfo(strShowMessage, 3);
	//AfxMessageBox("运行到这");
	while(tDlg->m_Comm5.GetPortOpen()&& tDlg->bBurnKEY_LOCAL)
	{

		int count = 0;
		
		int burnredayback;
		if (!IsSendKeyCommand)
		{
			for (burnredayback = 0; burnredayback < 50;burnredayback++)
			{
				if (-1 != m_strCom5Data.Find(_T("ALREADY OK")))
				{
					//AfxMessageBox(tDlg->m_strKeyCommand);
					IsSendKeyCommand = true;
					tDlg->PrintLog("查收到ALREADY OK，key发送！",FALSE);
					//Sleep(3000);
					tDlg->PrintLog("主线程发送", FALSE);
					tDlg->SendComData(tDlg->m_strKeyCommand,"right");
					count++;
					CString strBackData;
					strBackData.Format("%d", count);
					tDlg->SetDlgItemText(IDC_EDIT_KEY, strBackData);
					break;
				}
				else
				{
					Sleep(100);
				}
#if 0
				if (burnredayback == 9)
				{
					tDlg->m_ban1 += _T("\r\nKEY烧录NG\r\n");
					tDlg->ShowResult(RED, tDlg->m_ban1, 0);
					tDlg->ShowMessage(RED, _T("等待显示器回传超时\r\n烧录NG"), 0);
				}
#endif
			}
		}

		Sleep(100);
		CString str;
		str = m_strCom5Data;
		str.Replace("\r\n", ",");
		tDlg->SetDlgItemText(IDC_EDIT3, str);

		if (m_strCom5Data.Find("HDCP22 OK") != -1)
		{
			int crclen;
			CString strCutCRC;
			crclen = m_strCom5Data.Find("CRC") + 4;
			strCutCRC = m_strCom5Data.Mid(crclen);
			strCutCRC = strCutCRC.Left(strCutCRC.Find(")"));
			if (strCutCRC.GetLength() < 4)
			{
				strCutCRC = "0" + strCutCRC;//最高位为0时，CRC为3位，此处应补零
			}
			strShowMessage.Format(_T("显示器回传CRC%s"), strCutCRC);
			
			if (CRCCHECKSUM.Find(strCutCRC) != -1 )
			{
				tDlg->m_ban1 = _T("KEY烧录成功\r\n");
				tDlg->ShowResult(GREEN, tDlg -> m_ban1, 0);
				strShowMessage.Format(_T("烧录成功"));
				tDlg->ShowPass(1);
				tDlg->ShowMessage(GREEN, _T("烧录成功"), 0);
				tDlg->PrintLog("烧录成功：", FALSE);

				tDlg->iKeyNum = tDlg->iKeyNum + 1; 
				CString strValue;
				strValue.Format(_T("%d"), tDlg->iKeyNum);
				::WritePrivateProfileString(CONFIGMEG, _T("iKeyNum"), strValue, tDlg->m_strConfigFile);

			}
			else
			{
				tDlg->m_ban1 += _T("\r\nKEY烧录NG\r\n");
				tDlg->ShowResult(RED, tDlg->m_ban1, 0);
				tDlg->ShowMessage(RED, _T("显示器回传CRC校验失败\r\n烧录NG"), 0);
				strShowMessage.Format(_T("显示器回传CRC校验失败"));
			}
			tDlg->bBurnKEY_LOCAL = FALSE;
			tDlg->ScrollEditText(IDC_EDIT_RECEIVE);
			return NULL;
		}
		else if (m_strCom5Data.Find("HDCP22 NG") != -1)
		{
			//AfxMessageBox("运行到这2");
			tDlg->m_ban1 += _T("\r\nKEY烧录NG\r\n");
			tDlg->ShowResult(RED, tDlg->m_ban1, 0);
			tDlg->ShowMessage(RED, _T("显示器回传HDCP22 NG\r\n烧录NG"), 0);
			
			
			Burnresult = false;
			strSubResult += _T("BURNKEY=NG,");
			tDlg->bBurnKEY_LOCAL = FALSE;
			tDlg->ScrollEditText(IDC_EDIT_RECEIVE);
			return NULL;
		}
		else if (m_strCom5Data.Find("HDCP14 OK") != -1)
		{
			//AfxMessageBox("运行到这3");
			int crclen;
			CString strCutCRC;
			crclen = m_strCom5Data.Find("CRC") + 4;
			strCutCRC = m_strCom5Data.Mid(crclen);
			strCutCRC = strCutCRC.Left(strCutCRC.Find(")"));
			if (strCutCRC.GetLength() < 4)
			{
				strCutCRC = "0" + strCutCRC;//最高位为0时，CRC为3位，此处应补零
			}
			strShowMessage.Format(_T("显示器回传CRC%s"), strCutCRC);

			if (CRCCHECKSUM.Find(strCutCRC) != -1)
			{
				tDlg->m_ban1 = _T("KEY烧录成功\r\n");
				tDlg->ShowResult(GREEN, tDlg->m_ban1, 0);

				strShowMessage.Format(_T("烧录成功"));
				tDlg->ShowPass(1);
				tDlg->ShowMessage(GREEN, _T("烧录成功"), 0);
			}
			else
			{
				tDlg->m_ban1 += _T("\r\nKEY烧录NG\r\n");
				tDlg->ShowResult(RED, tDlg->m_ban1, 0);
				tDlg->ShowMessage(RED, _T("显示器回传CRC校验失败\r\n烧录NG"), 0);
				strShowMessage.Format(_T("显示器回传CRC校验失败"));
			}
			tDlg->bBurnKEY_LOCAL = FALSE;
			tDlg->ScrollEditText(IDC_EDIT_RECEIVE);
			return NULL;
		}
		else if (m_strCom5Data.Find("HDCP14 NG") != -1)
		{
			//AfxMessageBox("运行到这4");
			tDlg->m_ban1 += _T("\r\nKEY烧录NG\r\n");
			tDlg->ShowResult(RED, tDlg->m_ban1, 0);
			tDlg->ShowMessage(RED, _T("显示器回传HDCP14 NG\r\n烧录NG"), 0);

			Burnresult = false;
			strSubResult += _T("BURNKEY=NG,");
			tDlg->bBurnKEY_LOCAL = FALSE;
			tDlg->ScrollEditText(IDC_EDIT_RECEIVE);
			return NULL;
		}
		else
		{
			tDlg->PrintLog("打印整个接收区：", FALSE);
			tDlg->PrintLog(tDlg->m_strRXData, FALSE);
		}
	}
	if (!tDlg->m_Comm5.GetPortOpen())
	{
		AfxMessageBox("串口打开失败");
	}

	return NULL;
	Sleep(100);
}


BOOL CCOMMDlg::CheckMonitorAdapter()
{

	CString FilePath;
	GetCurrentDirectory(MAX_PATH, FilePath.GetBuffer(MAX_PATH));
	FilePath.ReleaseBuffer();
	BOOL bres = FALSE;
	int iNum1;
	int iNum2;
	CString strNum;
	CString FindSharp;
	CString strTemp;
	CString strTemp2;
	CString strFirst;
	CString strSecond;
	Command_ReadAdapter = FilePath + _T("\\tools\\devcon.exe listclass Net");
	CString strGetResult = ExecuteCmd(Command_ReadAdapter);

	CString strMark;


	if (strGetResult.Find(_T("ASIX AX88179A")) != -1)
	{
		strMark = strGetResult.Left(strGetResult.Find(_T(": ASIX")));
		strMark = strMark.Mid(strMark.ReverseFind(':'));
		strMark = strMark.Mid(strMark.Find("\r\n")+2);
		strMark = strMark.Left(strMark.Find(_T(" ")));
	
		strTemp = strGetResult.Mid(strGetResult.Find(_T("ASIX AX88179A")));//AfxMessageBox(strTemp);
		strFirst = strTemp.Left(strTemp.Find(_T("\r\n")));	
		if (strFirst.Find(_T("#"))!=-1)
		{
			strNum2 = strFirst.Mid(strFirst.Find(_T("#"))+1, 1);
			strNum = strNum2;
			iNum2 = _ttoi(strNum2);
		}
		else
		{
			strNum = _T("1");
			strNum2 = _T("1");
		}
	}
	//右板
	strTemp = strGetResult.Mid(strGetResult.Find(_T("ASIX AX88179A")));
	strTemp2 = strTemp.Mid(strTemp.Find(_T("\r\n")));
	if (strTemp2.Find(_T("ASIX AX88179A")) != -1)
	{
		strSecond = strTemp.Right(strTemp.Find(_T("\r\n")));
		if (strSecond.Find(_T("#")) != -1)
		{
			strNum1 = strSecond.Mid(strSecond.Find(_T("#")) + 1, 1);
			
		}
		else
		{
			strNum1 = _T("1");
		}
		int num1 = _ttoi(strNum1);
		int num = _ttoi(strNum);
		if (num1 == num)
		{
			bres = TRUE;
		}
		else
			bres = FALSE;
	}
//	AfxMessageBox(strFirst);
//	AfxMessageBox(strSecond);
	if (strFirst == "")
	{
		CString strMessage = _T("请检查typeC连接");
		ShowMessage(RED, strMessage, 0);
		CString strMessage1 = _T("请检查typeC连接");
		ShowMessage1(RED, strMessage1, 0);
	}
	else if (strSecond == "")
	{
		strMarker = strMark;
	//	AfxMessageBox(strMarker);
		CString strMessage = _T("TypeC连接成功");
		ShowMessage(GREEN, strMessage, 0);
		CString strMessage1 = _T("请检查typeC连接");
		ShowMessage1(RED, strMessage1, 0);
	}
	else
	{
		SetDlgItemText(IDC_EDIT_SN1,strMarker);
		CString strMessage = _T("TypeC连接成功");
		ShowMessage(GREEN, strMessage, 0);
		ShowMessage1(GREEN, strMessage, 0);
	//	KillTimer(TIMER_READ_ADAPTER);
		bres = TRUE;
	}
	
	return bres;
}


BOOL CCOMMDlg::ExecuteBurnMac(int board_no)
{
	CString FilePath;
	CString strMac;
	CString strMesMac;
	BOOL BurnResult;
	BOOL SubResult;
	GetCurrentDirectory(MAX_PATH, FilePath.GetBuffer(MAX_PATH));
	FilePath.ReleaseBuffer();

	//一旦出现左板号小于右板号的情况，切换为左板先烧录


	Command_rm = FilePath + "//tools//AX88179A_772D_Console.exe -rm";
	if (board_no == 1)
	{
		SubResult = ADCGetInterfaceParameter("DIPWRITE", LotSN, "LOTSN", board_no);
		CString strRev("");
		strRev = mesDataMap[_T("ReturnResult")];
		if (SubResult)
		{
			int intRev = _ttoi(strRev);
			if (0 == intRev)
			{
				ShowMessage(RED, _T("右板从Mes读取MAC地址错误"), 0);
				BurnResult = FALSE;
			}
			else
			{
				strMac = mesDataMap[_T("MAC")];
				strMesMac = RemoveBar(strMac);
				strLotSN.Format("%s", LotSN);
				//此处需要添加SN的处理函数，烧录的SN为14位
				Command_burnMac_eFuse = FilePath + _T("//tools//AX88179A_772D_Console.exe eFuse -m ") + strMesMac + _T(" -p 0");
				CString strBurn = ExecuteCmd(Command_burnMac_eFuse);
				Sleep(2000);
				if (strBurn.Find(_T("Program eFuse Success")) != -1)
				{
					CString strCheck = ExecuteCmd(Command_rm);
					CString strReadMac = strCheck.Mid(strCheck.Find(_T(":")) + 2, 17);
					if (strMac == strReadMac)
					{
						ShowMessage(GREEN, _T("右板烧录MAC成功"), 0);
						BurnResult = TRUE;
					}
				}
			}
		}
		else
		{
			ShowMessage(RED, _T("右板访问mes错误"), 0);
			BurnResult = FALSE;
		}
	}
	else
	{
		SubResult = ADCGetInterfaceParameter("DIPWRITE", LotSN, "LOTSN", board_no);
		CString strRev("");
		strRev = mesDataMap[_T("ReturnResult")];
		if (SubResult)
		{
			int intRev = _ttoi(strRev);
			if (0 == intRev)
			{
				ShowMessage1(RED, _T("左板从Mes读取MAC地址错误"), 0);
				BurnResult = FALSE;
			}
			else
			{
				strMac = mesDataMap[_T("MAC")];
				strMesMac = RemoveBar(strMac);
				strLotSN.Format("%s", LotSN);
				//此处需要添加SN的处理函数，烧录的SN为14位
				//添加屏蔽右板接口
				Command_RemoveAdapter = FilePath + _T("\\tools\\devcon.exe remove \"@") + strMarker + _T("\"");//strMarker需要做特殊处理->双斜杠
				Command_Rescan = FilePath + _T("\\tools\\devcon.exe rescan");
				CString RemoveResult = ExecuteCmd(Command_RemoveAdapter);

				if (RemoveResult.Find(_T("1 device(s) were removed.")) != -1)
				{
					Command_burnMac_eFuse = FilePath + _T("//tools//AX88179A_772D_Console.exe eFuse -m ") + strMesMac + _T(" -p 0");
					CString strBurn = ExecuteCmd(Command_burnMac_eFuse);
					Sleep(2300);
					if (strBurn.Find(_T("Program eFuse Success")) != -1)
					{
						CString strCheck = ExecuteCmd(Command_rm);
						CString strReadMac = strCheck.Mid(strCheck.Find(_T(":")) + 2, 17);
						if (strMesMac == strReadMac)
						{
							ShowMessage1(GREEN, _T("左板烧录MAC成功"), 0);
							BurnResult = TRUE;
					//		CString Result = ExecuteCmd(Command_Rescan);
					//		Sleep(2300);//扫描等待
						}
					}
				}
				else
				{
					ShowMessage1(RED, _T("左板烧录MAC失败！"), 0);
					BurnResult = FALSE;
				}

				
			}
		}
		else
		{
			ShowMessage1(RED, _T("左板访问mes错误"), 0);
			BurnResult = FALSE;
		}
	}
	
	return BurnResult;
}

BOOL CCOMMDlg::ExecuteCheckMac(int board_no)
{
	
	CString strMesMac;
	CString Temp1;
	CString FindMac;
	BOOL CheckResult;
#if 0
	BOOL SubResult = ADCGetInterfaceParameter("DIPWRITE", LotSN, "LOTSN", board_no);
	strMesMac = mesDataMap[_T("MAC")];
	CString strRev("");
	strRev = mesDataMap[_T("ReturnResult")];
	if (SubResult)
	{
		int intRev = _ttoi(strRev);
		if (0 == intRev)
		{
			if (board_no == 1)
				ShowMessage(RED, _T("右板从Mes读取MAC地址错误"), 0);
			else
				ShowMessage1(RED, _T("左板从Mes读取MAC地址错误"), 0);
			return FALSE;
		}
		else
		{

		}
	}
	else 
	{
		if (board_no == 1)
			ShowMessage(RED, _T("右板访问Mes错误,请检查网络连接"), 0);
		else
			ShowMessage1(RED, _T("左板访问Mes错误,请检查网络连接"), 0);
		return FALSE;
	}
#endif
	strMesMac = "00:0E:C6:81:79:51";
	CString result = ExecuteCmd(_T("ipconfig -all"));

	int Flag = result.Find(_T("ASIX AX88179"));
	if (Flag != -1)
	{
		result = result.Mid(Flag);
		Temp1 = result.Mid(result.Find("物理地址"));
		FindMac = Temp1.Mid(Temp1.Find(":") + 2, 17);//从主机读取mac
		FindMac = ReplaceBar(FindMac);
		if (FindMac == strMesMac)
		{
			if (board_no == 1)
				ShowMessage(GREEN, _T("右板校验mac成功"), 0);
			else
				ShowMessage1(GREEN, _T("左板校验mac成功"), 0);
			CheckResult = TRUE;
		}
		else
		{
			if (board_no == 1)
				ShowMessage(RED, _T("右板校验MAC失败，未连接到设备！"), 0);
			else
				ShowMessage1(RED, _T("左板校验MAC失败，未连接到设备！"), 0);
			CheckResult = FALSE;
		}
	}
	else
	{
		CheckResult = FALSE;
	}
	result = "";
	return CheckResult;
}

CString CCOMMDlg::RemoveBar(CString CmdLogMac)
{
	CString MAC;CString LMAC = CmdLogMac;
	for (int i = 0;i < 5;i++)
	{
		if (LMAC.Find("-") != -1)
		{
			MAC += LMAC.Left(LMAC.Find("-"));
			LMAC = LMAC.Mid(LMAC.Find("-") + 1);
			if (LMAC.Find("-") == -1)
			{
				if (LMAC != "")
					MAC += LMAC;
			}
		}
		if (LMAC.Find(":") != -1)
		{
			MAC += LMAC.Left(LMAC.Find(":"));
			LMAC = LMAC.Mid(LMAC.Find(":") + 1);
			if (LMAC.Find(":") == -1)
			{
				if (LMAC != "")
					MAC += LMAC;
			}
		}

	}
	return MAC;
}
CString CCOMMDlg::ReplaceBar(CString CmdLogMac)
{
	CString MAC;CString LMAC = CmdLogMac;
	for (int i = 0;i < 5;i++)
	{
		MAC += LMAC.Left(LMAC.Find("-")) + _T(":");
		LMAC = LMAC.Mid(LMAC.Find("-") + 1);
		if (LMAC.Find("-") == -1)
		{
			if (LMAC != "")
				MAC += LMAC;
		}

	}
	return MAC;
}

void CCOMMDlg::OnBnClickedButton7()
{
	// TODO: 在此添加控件通知处理程序代码
	CString strShowMessage;
	if (bTest)
	{
		bTest = FALSE;
		SendComData(_T("07510010000000"), _T("right"));

		int waittime;
		waittime = 4 * 1000;
		Sleep(waittime);
		SendComData(_T("07510033000000"), _T("right"));
		Sleep(150);
		if (m_strCom5Data.Find("PC OK") != -1)
		{
			strShowMessage.Format(_T("R VGA测试PASS"));
			ShowInfo(strShowMessage, 3);
			ShowMessage(GREEN, strShowMessage, 0);
		}
		else
		{
			strShowMessage.Format(_T("R VGA测试NG"));
			ShowInfo(strShowMessage, 3);
			ShowMessage(RED, strShowMessage, 0);
		}

		AfxMessageBox(_T("R HDMI TEST"));

		SendComData(_T("07510012000000"), _T("right"));

		int waittime2;
		waittime2 = 4 * 1000;
		Sleep(waittime2);
		SendComData(_T("07510033000000"), _T("right"));
		Sleep(150);
		if (m_strCom5Data.Find("HDMI1 OK") != -1)
		{
			strShowMessage.Format(_T("R HDMI1测试PASS"));
			ShowInfo(strShowMessage, 3);
			ShowMessage(GREEN, strShowMessage, 0);
		}
		else
		{
			strShowMessage.Format(_T("R HDMI1测试NG"));
			ShowInfo(strShowMessage, 3);
			ShowMessage(RED, strShowMessage, 0);
		}
	}
	else
	{
		bTest = TRUE;
		SendComData(_T("07510010000000"), _T("left"));

		int waittime;
		waittime = 4 * 1000;
		Sleep(waittime);
		SendComData(_T("07510033000000"), _T("left"));
		Sleep(150);
		if (m_strCom6Data.Find("PC OK") != -1)
		{
			strShowMessage.Format(_T("L VGA测试PASS"));
			ShowInfo(strShowMessage, 4);
			ShowMessage1(GREEN, strShowMessage, 0);
		}
		else
		{
			strShowMessage.Format(_T("L VGA测试NG"));
			ShowInfo(strShowMessage, 4);
			ShowMessage1(RED, strShowMessage, 0);
		}

		AfxMessageBox(_T(" L HDMI TEST"));

		SendComData(_T("07510012000000"), _T("left"));

		int waittime2;
		waittime2 = 4 * 1000;
		Sleep(waittime2);
		SendComData(_T("07510033000000"), _T("left"));
		Sleep(150);
		if (m_strCom6Data.Find("HDMI1 OK") != -1)
		{
			strShowMessage.Format(_T("L HDMI1测试PASS"));
			ShowInfo(strShowMessage, 4);
			ShowMessage1(GREEN, strShowMessage, 0);
		}
		else
		{
			strShowMessage.Format(_T("L HDMI1测试NG"));
			ShowInfo(strShowMessage, 4);
			ShowMessage1(RED, strShowMessage, 0);
		}
	}
}


void CCOMMDlg::OnBnClickedButton8()
{
	// TODO: 在此添加控件通知处理程序代码
	CString strShowMessage;
	

	if (iTest == 0)
	{
		iTest++;
		SendComData(_T("07510010000000"), _T("right"));
		int waittime;
		waittime = 4 * 1000;
		Sleep(waittime);
		SendComData(_T("07510033000000"), _T("right"));
		Sleep(150);
		if (m_strCom5Data.Find("PC OK") != -1)
		{
			strShowMessage.Format(_T("R VGA测试PASS"));
			ShowInfo(strShowMessage, 3);
			ShowMessage(GREEN, strShowMessage, 0);
		}
		else
		{
			strShowMessage.Format(_T("R VGA测试NG"));
			ShowInfo(strShowMessage, 3);
			ShowMessage(RED, strShowMessage, 0);
		}
	}
	else if(iTest == 1 )
	{
		iTest++;
		SendComData(_T("07510012000000"), _T("right"));

		int waittime2;
		waittime2 = 4 * 1000;
		Sleep(waittime2);
		SendComData(_T("07510033000000"), _T("right"));
		Sleep(150);
		if (m_strCom5Data.Find("HDMI1 OK") != -1)
		{
			strShowMessage.Format(_T("R HDMI1测试PASS"));
			ShowInfo(strShowMessage, 3);
			ShowMessage(GREEN, strShowMessage, 0);
		}
		else
		{
			strShowMessage.Format(_T("R HDMI1测试NG"));
			ShowInfo(strShowMessage, 3);
			ShowMessage(RED, strShowMessage, 0);
		}
	}
	else if (iTest == 2)
	{
		iTest++;
		SendComData(_T("07510010000000"), _T("left"));

		int waittime;
		waittime = 4 * 1000;
		Sleep(waittime);
		SendComData(_T("07510033000000"), _T("left"));
		Sleep(150);
		if (m_strCom6Data.Find("PC OK") != -1)
		{
			strShowMessage.Format(_T("L VGA测试PASS"));
			ShowInfo(strShowMessage, 4);
			ShowMessage1(GREEN, strShowMessage, 0);
		}
		else
		{
			strShowMessage.Format(_T("L VGA测试NG"));
			ShowInfo(strShowMessage, 4);
			ShowMessage1(RED, strShowMessage, 0);
		}
	}
	else if (iTest == 3)
	{
		iTest = 0;
		SendComData(_T("07510012000000"), _T("left"));

		int waittime2;
		waittime2 = 4 * 1000;
		Sleep(waittime2);
		SendComData(_T("07510033000000"), _T("left"));
		Sleep(150);
		if (m_strCom6Data.Find("HDMI1 OK") != -1)
		{
			strShowMessage.Format(_T("L HDMI1测试PASS"));
			ShowInfo(strShowMessage, 4);
			ShowMessage1(GREEN, strShowMessage, 0);
		}
		else
		{
			strShowMessage.Format(_T("L HDMI1测试NG"));
			ShowInfo(strShowMessage, 4);
			ShowMessage1(RED, strShowMessage, 0);
		}
	}
	
}


void CCOMMDlg::OnBnClickedButton6()
{
	// TODO: 在此添加控件通知处理程序代码
	CString FilePath;
	CString strShowMessage;

	GetCurrentDirectory(MAX_PATH, FilePath.GetBuffer(MAX_PATH));
	FilePath.ReleaseBuffer();
	
//	strMarker = _T("USB\\VID_0B95&PID_1790\\0075C730");
	/*
	if (CheckMonitorAdapter())
	{
		Command_RemoveAdapter = FilePath + _T("\\tools\\devcon.exe remove \"@") + strMarker + _T("\"");
		Command_Rescan = FilePath + _T("\\tools\\devcon.exe rescan");
		CString RemoveResult = ExecuteCmd(Command_RemoveAdapter);
		AfxMessageBox(RemoveResult);
		Sleep(1500);
		CString ScanResult = ExecuteCmd(Command_Rescan);
		AfxMessageBox(ScanResult);
	}
	*/
	CheckMonitorAdapter();
//	AfxMessageBox(Command_RemoveAdapter);
//	Sleep(5000);
//	CString rescan = ExecuteCmd(Command_Rescan);
//	AfxMessageBox(rescan);
	
}

BOOL CCOMMDlg::CheckMonitorAdapterSingle()
{
	CString FilePath;
	CString strMac;
	CString strMesMac;
	BOOL BurnResult;
	BOOL SubResult;
	GetCurrentDirectory(MAX_PATH, FilePath.GetBuffer(MAX_PATH));
	FilePath.ReleaseBuffer();

	//一旦出现左板号小于右板号的情况，切换为左板先烧录


	Command_rm = FilePath + "//tools//AX88179A_772D_Console.exe -rm";

		SubResult = ADCGetInterfaceParameter("DIPWRITE", LotSN, "LOTSN", 1);
		CString strRev("");
		strRev = mesDataMap[_T("ReturnResult")];
		if (SubResult)
		{
			int intRev = _ttoi(strRev);
			if (0 == intRev)
			{
				ShowMessage(RED, _T("右板从Mes读取MAC地址错误"), 0);
				BurnResult = FALSE;
			}
			else
			{
				strMac = mesDataMap[_T("MAC")];
				strMac = _T("F8:E4:3B:75:C7:39");
				strMesMac = RemoveBar(strMac);
				strLotSN.Format("%s", LotSN);
				//此处需要添加SN的处理函数，烧录的SN为14位
				Command_burnMac_eFuse = FilePath + _T("//tools//AX88179A_772D_Console.exe eFuse -m ") + strMesMac + _T(" -p 0");
				CString strBurn = ExecuteCmd(Command_burnMac_eFuse);
			//	Sleep(1000);
				if (strBurn.Find(_T("Program eFuse Success")) != -1)
				{
			//		CString strCheck = ExecuteCmd(Command_rm);
			//		CString strReadMac = strCheck.Mid(strCheck.Find(_T(":")) + 2, 17);
			//		if (strMac == strReadMac)
					{
						ShowMessage(GREEN, _T("右板烧录MAC成功"), 0);
						BurnResult = TRUE;
					}
				}
			}
		}
		else
		{
			ShowMessage(RED, _T("右板访问mes错误"), 0);
			BurnResult = FALSE;
		}
		return BurnResult;
}


void CCOMMDlg::OnBnClickedCheckBurnmac()
{
	// TODO: 在此添加控件通知处理程序代码
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_BURNMAC))
	{
//		SetTimer(TIMER_READ_ADAPTER, 100, NULL); //add by hjy
//		IsBurnMac = TRUE;
//		IsBurnMac1 = TRUE;
	}
	else
	{
//		IsBurnMac = FALSE;
//		IsBurnMac1 = FALSE;
//		KillTimer(TIMER_READ_ADAPTER);
	}
}


void CCOMMDlg::OnBnClickedCheckSingleBurn()
{
	// TODO: 在此添加控件通知处理程序代码
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_SINGLE_BURN))
	{
		IsSingleBurn = TRUE;
		SetTimer(TIMER_READ_ADAPTER1, 2000, NULL); //add by hjy
		
	}
	else
	{
		IsSingleBurn = FALSE;
		KillTimer(TIMER_READ_ADAPTER1);
	}
}


void CCOMMDlg::OnBnClickedButtonBurnkey()
{
	// TODO: 在此添加控件通知处理程序代码
	//bBurnKEY_LOCAL = TRUE;
	/*boolScanDataOK = true;
	boolTestOK = true;
	boolScanDataOK1 = true;
	boolTestOK1 = true;
	GetDlgItemText(IDC_EDIT_SN1, strLotSN);
	GetDlgItemText(IDC_EDIT_SN2, strLotSN1);*/
	SendBoard();
//	myThread = AfxBeginThread(Thread_BurnKeyRight, (LPVOID*)(this));
//	pThread = AfxBeginThread(Thread_BurnKeyLeft, (LPVOID*)(this));
}


void CCOMMDlg::OnBnClickedButtonKeyfile()
{
	// TODO: 在此添加控件通知处理程序代码

	static char BASED_CODE szFilter[] = "二进制文件(*.bin)|*.bin|所有文件(*.*)|*.*||";

	CFileDialog FileDlg(TRUE, NULL, NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		szFilter);

	CString strCRCChecksum;
	if (FileDlg.DoModal() == IDOK)
	{
		OnBtnClear();
		CString strFileName = FileDlg.GetFileName();
		//CString strFileExt = FileDlg.GetFileExt( );
		CString lpstrName = FileDlg.GetPathName();
		//MessageBox(lpstrName);
		SetDlgItemText(IDC_STATIC_FILE, lpstrName); 

	//	AfxMessageBox(lpstrName);
		if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_KEYTYPE))
		{
			strCRCChecksum = ReadHdcp22Data_Local(lpstrName, _T("right"));
			CRCCHECKSUM = strCRCChecksum;
		}
		else
		{
			strCRCChecksum = ReadHdcp14Data_Local(lpstrName, _T("right"));
			CRCCHECKSUM = strCRCChecksum;
		}
		bBurnKEY_LOCAL = true;
		testThread = AfxBeginThread(Thread_LocalBurnKey, (LPVOID*)(this));
	}
}


void CCOMMDlg::OnBnClickedCheckKeytype()
{
	// TODO: 在此添加控件通知处理程序代码
	CString strCaption;
	GetDlgItemText(IDC_CHECK_KEYTYPE, strCaption);
	if (BST_CHECKED == IsDlgButtonChecked(IDC_CHECK_KEYTYPE))
	{
		
	}
}

//void CCOMMDlg::PrintLog(CString cstrMessage, BOOL bLeft)
//{
//	CFileFind fileFind;
//	CString strDateFilePath;
//	CString strLogFilePath;
//	CString cstrTestData;
//	cstrTestData.Format("%s", cstrMessage);
//	CTime ctime = CTime::GetCurrentTime(); //获取当前时间日期
//	GetCurrentDirectory(2000, strLogFilePath.GetBuffer(2000));
//	strLogFilePath.ReleaseBuffer();
//	if (bLeft)
//	{
//		strLogFilePath.AppendFormat("\\printlog_L.txt");
//	}
//	else
//	{
//		strLogFilePath.AppendFormat("\\printlog_R.txt");
//	}
//
//	char* cFileName = strLogFilePath.GetBuffer();
//	FILE* fp;
//	cstrTestData.Remove('\r');
//	cstrTestData.Remove('\n');
//	fp = fopen(cFileName, "a+");
//	if (fp != NULL)
//	{
//		SYSTEMTIME st;
//		GetLocalTime(&st);
//		fprintf(fp, "[%.4d-%.2d-%.2d %.2d:%.2d:%.2d.%.3d] %s \r", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, cstrTestData);
//		fclose(fp);
//	}
//}
void CCOMMDlg::PrintLog(CString cstrMessage, BOOL bLeft)
{
	CFileFind fileFind;
	CString strDateFilePath;
	CString strLogFilePath;
	CString cstrTestData;
	cstrTestData.Format("%s", cstrMessage);
	CTime ctime = CTime::GetCurrentTime(); //获取当前时间日期

	// 获取当前日期字符串，格式为YYYYMMDD
	CString strDate;
	strDate.Format(_T("_%04d%02d%02d"), ctime.GetYear(), ctime.GetMonth(), ctime.GetDay());

	GetCurrentDirectory(2000, strLogFilePath.GetBuffer(2000));
	strLogFilePath.ReleaseBuffer();

	if (bLeft)
	{
		strLogFilePath.AppendFormat("\\printlog_L%s.txt", strDate); // 在文件名中加入日期
	}
	else
	{
		strLogFilePath.AppendFormat("\\printlog_R%s.txt", strDate); // 在文件名中加入日期
	}

	char* cFileName = strLogFilePath.GetBuffer();
	FILE* fp;
	cstrTestData.Remove('\r');
	cstrTestData.Remove('\n');
	fp = fopen(cFileName, "a+");
	if (fp != NULL)
	{
		SYSTEMTIME st;
		GetLocalTime(&st);
		fprintf(fp, "[%.4d-%.2d-%.2d %.2d:%.2d:%.2d.%.3d] %s \r", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, cstrTestData);
		fclose(fp);
	}
}

