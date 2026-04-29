// RangSetting.cpp : implementation file
//

#include "stdafx.h"
#include "COMM.h"
#include "RangSetting.h"
#include "COMMDlg.h"
//#include ""
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// RangSetting dialog


RangSetting::RangSetting(CWnd* pParent /*=NULL*/)
	: CDialog(RangSetting::IDD, pParent)
{
	//{{AFX_DATA_INIT(RangSetting)
	m_1_1v_max = _T("");
	m_1_1v_min = _T("");
	m_1_2v_max = _T("");
	m_1_2v_min = _T("");
	m_1_35v_max = _T("");
	m_1_35v_min = _T("");
	m_1_8v_max = _T("");
	m_1_8v_min = _T("");
	m_12v_max = _T("");
	m_12v_min = _T("");
	m_13v_max = _T("");
	m_13v_min = _T("");
	m_18v_max = _T("");
	m_18v_min = _T("");
	m_1v_max = _T("");
	m_1v_min = _T("");
	m_2_5v_max = _T("");
	m_2_5v_min = _T("");
	m_3_3v_max = _T("");
	m_3_3v_min = _T("");
	m_5v_max = _T("");
	m_5v_min = _T("");
	m_scart_169_max = _T("");
	m_scart_169_min = _T("");
	m_scart_43_max = _T("");
	m_scart_43_min = _T("");
	m_scart_cvbs_max = _T("");
	m_scart_cvbs_min = _T("");
	m_scart_rgb_max = _T("");
	m_scart_rgb_min = _T("");
	m_5v_con_max = _T("");
	m_5v_con_min = _T("");
	m_5v_hdmi_max = _T("");
	m_5v_hdmi_min = _T("");
	m_5v_led_max = _T("");
	m_5v_led_min = _T("");
	m_5v_plug_max = _T("");
	m_5v_plug_min = _T("");
	m_5v_tuner_max = _T("");
	m_5v_tuner_min = _T("");
	m_audio_left_max = _T("");
	m_audio_left_min = _T("");
	m_audio_right_max = _T("");
	m_audio_right_min = _T("");
	m_eth_ledl_off_max = _T("");
	m_eth_ledl_off_min = _T("");
	m_eth_ledl_on_max = _T("");
	m_eth_ledl_on_min = _T("");
	m_eth_ledr_off_min = _T("");
	m_eth_ledr_off_max = _T("");
	m_eth_ledr_on_max = _T("");
	m_eth_ledr_on_min = _T("");
	m_3_3v_con_max = _T("");
	m_3_3v_con_min = _T("");
	m_3_3v_tuner_max = _T("");
	m_3_3v_tuner_min = _T("");
	m_3_3v_button_max = _T("");
	m_3_3v_button_min = _T("");
	m_1_5v_max = _T("");
	m_1_5v_min = _T("");
	m_audio_freq_max = _T("");
	m_audio_freq_min = _T("");
	//}}AFX_DATA_INIT
}


void RangSetting::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(RangSetting)
	DDX_Text(pDX, IDC_EDIT_1_1V_MAX, m_1_1v_max);
	DDX_Text(pDX, IDC_EDIT_1_1V_MIN, m_1_1v_min);
	DDX_Text(pDX, IDC_EDIT_1_2V_MAX, m_1_2v_max);
	DDX_Text(pDX, IDC_EDIT_1_2V_MIN, m_1_2v_min);
	DDX_Text(pDX, IDC_EDIT_1_35V_MAX, m_1_35v_max);
	DDX_Text(pDX, IDC_EDIT_1_35V_MIN, m_1_35v_min);
	DDX_Text(pDX, IDC_EDIT_1_8V_MAX, m_1_8v_max);
	DDX_Text(pDX, IDC_EDIT_1_8V_MIN, m_1_8v_min);
	DDX_Text(pDX, IDC_EDIT_12V_MAX, m_12v_max);
	DDX_Text(pDX, IDC_EDIT_12V_MIN, m_12v_min);
	DDX_Text(pDX, IDC_EDIT_13V_MAX, m_13v_max);
	DDX_Text(pDX, IDC_EDIT_13V_MIN, m_13v_min);
	DDX_Text(pDX, IDC_EDIT_18V_MAX, m_18v_max);
	DDX_Text(pDX, IDC_EDIT_18V_MIN, m_18v_min);
	DDX_Text(pDX, IDC_EDIT_1V_MAX, m_1v_max);
	DDX_Text(pDX, IDC_EDIT_1V_MIN, m_1v_min);
	DDX_Text(pDX, IDC_EDIT_2_5V_MAX, m_2_5v_max);
	DDX_Text(pDX, IDC_EDIT_2_5V_MIN, m_2_5v_min);
	DDX_Text(pDX, IDC_EDIT_3_3V_MAX, m_3_3v_max);
	DDX_Text(pDX, IDC_EDIT_3_3V_MIN, m_3_3v_min);
	DDX_Text(pDX, IDC_EDIT_5V_MAX, m_5v_max);
	DDX_Text(pDX, IDC_EDIT_5V_MIN, m_5v_min);
	DDX_Text(pDX, IDC_EDIT_SCART_169_MAX, m_scart_169_max);
	DDX_Text(pDX, IDC_EDIT_SCART_169_MIN, m_scart_169_min);
	DDX_Text(pDX, IDC_EDIT_SCART_43_MAX, m_scart_43_max);
	DDX_Text(pDX, IDC_EDIT_SCART_43_MIN, m_scart_43_min);
	DDX_Text(pDX, IDC_EDIT_SCART_CVBS_MAX, m_scart_cvbs_max);
	DDX_Text(pDX, IDC_EDIT_SCART_CVBS_MIN, m_scart_cvbs_min);
	DDX_Text(pDX, IDC_EDIT_SCART_RGB_MAX, m_scart_rgb_max);
	DDX_Text(pDX, IDC_EDIT_SCART_RGB_MIN, m_scart_rgb_min);
	DDX_Text(pDX, IDC_EDIT_5v_con_max, m_5v_con_max);
	DDX_Text(pDX, IDC_EDIT_5v_con_min, m_5v_con_min);
	DDX_Text(pDX, IDC_EDIT_5v_hdmi_max, m_5v_hdmi_max);
	DDX_Text(pDX, IDC_EDIT_5v_hdmi_min, m_5v_hdmi_min);
	DDX_Text(pDX, IDC_EDIT_5v_led_max, m_5v_led_max);
	DDX_Text(pDX, IDC_EDIT_5v_led_min, m_5v_led_min);
	DDX_Text(pDX, IDC_EDIT_5v_plug_max, m_5v_plug_max);
	DDX_Text(pDX, IDC_EDIT_5v_plug_min, m_5v_plug_min);
	DDX_Text(pDX, IDC_EDIT_5v_tuner_max, m_5v_tuner_max);
	DDX_Text(pDX, IDC_EDIT_5v_tuner_min, m_5v_tuner_min);
	DDX_Text(pDX, IDC_EDIT_audio_left_max, m_audio_left_max);
	DDX_Text(pDX, IDC_EDIT_audio_left_min, m_audio_left_min);
	DDX_Text(pDX, IDC_EDIT_audio_right_max, m_audio_right_max);
	DDX_Text(pDX, IDC_EDIT_audio_right_min, m_audio_right_min);
	DDX_Text(pDX, IDC_EDIT_eth_ledl_off_max, m_eth_ledl_off_max);
	DDX_Text(pDX, IDC_EDIT_eth_ledl_off_min, m_eth_ledl_off_min);
	DDX_Text(pDX, IDC_EDIT_eth_ledl_on_max, m_eth_ledl_on_max);
	DDX_Text(pDX, IDC_EDIT_eth_ledl_on_min, m_eth_ledl_on_min);
	DDX_Text(pDX, IDC_EDIT_eth_ledr_off_min, m_eth_ledr_off_min);
	DDX_Text(pDX, IDC_EDIT_eth_ledr_off_max, m_eth_ledr_off_max);
	DDX_Text(pDX, IDC_EDIT_eth_ledr_on_max, m_eth_ledr_on_max);
	DDX_Text(pDX, IDC_EDIT_eth_ledr_on_min, m_eth_ledr_on_min);
	DDX_Text(pDX, IDC_EDITIDC_EDIT_3_3v_con_max, m_3_3v_con_max);
	DDX_Text(pDX, IDC_EDITIDC_EDIT_3_3v_con_min, m_3_3v_con_min);
	DDX_Text(pDX, IDC_EDITIDC_EDIT_3_3v_tuner_max, m_3_3v_tuner_max);
	DDX_Text(pDX, IDC_EDITIDC_EDIT_3_3v_tuner_min, m_3_3v_tuner_min);
	DDX_Text(pDX, IDC_EDIT_3_3v_button_max, m_3_3v_button_max);
	DDX_Text(pDX, IDC_EDIT_3_3v_button_min, m_3_3v_button_min);
	DDX_Text(pDX, IDC_EDIT_1_5V_MAX, m_1_5v_max);
	DDX_Text(pDX, IDC_EDIT_1_5V_MIN, m_1_5v_min);
	DDX_Text(pDX, IDC_EDIT_audio_freq_max, m_audio_freq_max);
	DDX_Text(pDX, IDC_EDIT_audio_freq_min, m_audio_freq_min);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(RangSetting, CDialog)
	//{{AFX_MSG_MAP(RangSetting)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// RangSetting message handlers
extern BoardItem boardItem1;
void RangSetting::OnOK() 
{
	// TODO: Add extra validation here
	CCOMMDlg *pMainFrame = (CCOMMDlg *)AfxGetApp()->m_pMainWnd;
	updateVoltageData(0);

//	pMainFrame->WriteVoltageSetting("standard");//update standard configuration
   pMainFrame->WriteVoltageSetting();//NB
	
	CDialog::OnOK();
}

void RangSetting::updateVoltageData(int inOrout)//update ui ro save ui data 1:save
{
	if(inOrout == 0)
		UpdateData(TRUE);//——刷新控件的值到对应的变量
	
  	boardItem1.ReadVoltageRangeToBuf("power_12v_max",m_12v_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_12v_min",m_12v_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("lnb_18v_max",m_18v_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("lnb_18v_min",m_18v_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("lnb_13v_max",m_13v_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("lnb_13v_min",m_13v_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_1v_max",m_1v_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_1v_min",m_1v_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_1_1v_max",m_1_1v_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_1_1v_min",m_1_1v_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_1_2v_max",m_1_2v_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_1_2v_min",m_1_2v_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_1_35v_max",m_1_35v_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_1_35v_min",m_1_35v_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_1_5v_max",m_1_5v_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_1_5v_min",m_1_5v_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_1_8v_max",m_1_8v_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_1_8v_min",m_1_8v_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_2_5v_max",m_2_5v_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_2_5v_min",m_2_5v_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_3_3v_max",m_3_3v_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_3_3v_min",m_3_3v_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_5v_max",m_5v_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_5v_min",m_5v_min,inOrout);
	
	boardItem1.ReadVoltageRangeToBuf("scart_cvbs_max",m_scart_cvbs_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("scart_cvbs_min",m_scart_cvbs_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("scart_rgb_max",m_scart_rgb_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("scart_rgb_min",m_scart_rgb_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("scart_43_max",m_scart_43_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("scart_43_min",m_scart_43_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("scart_169_max",m_scart_169_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("scart_169_min",m_scart_169_min,inOrout);

	//14
	boardItem1.ReadVoltageRangeToBuf("power_5v_tuner_max",m_5v_tuner_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_5v_tuner_min",m_5v_tuner_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_5v_con_max",m_5v_con_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_5v_con_min",m_5v_con_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_5v_led_max",m_5v_led_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_5v_led_min",m_5v_led_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_5v_hdmi_max",m_5v_hdmi_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_5v_hdmi_min",m_5v_hdmi_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_5v_plug_max",m_5v_plug_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_5v_plug_min",m_5v_plug_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_3_3v_button_max",m_3_3v_button_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_3_3v_button_min",m_3_3v_button_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_3_3v_con_max",m_3_3v_con_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_3_3v_con_min",m_3_3v_con_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_3_3v_tuner_max",m_3_3v_tuner_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("power_3_3v_tuner_min",m_3_3v_tuner_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("eth_ledl_on_max",m_eth_ledl_on_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("eth_ledl_on_min",m_eth_ledl_on_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("eth_ledl_off_max",m_eth_ledl_off_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("eth_ledl_off_min",m_eth_ledl_off_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("eth_ledr_on_max",m_eth_ledr_on_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("eth_ledr_on_min",m_eth_ledr_on_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("eth_ledr_off_max",m_eth_ledr_off_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("eth_ledr_off_min",m_eth_ledr_off_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("audio_left_max",m_audio_left_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("audio_left_min",m_audio_left_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("audio_right_max",m_audio_right_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("audio_right_min",m_audio_right_min,inOrout);
	boardItem1.ReadVoltageRangeToBuf("audio_freq_max",m_audio_freq_max,inOrout);
	boardItem1.ReadVoltageRangeToBuf("audio_freq_min",m_audio_freq_min,inOrout);
	//周期

	if(inOrout)
		UpdateData(FALSE);
}

int RangSetting::DoModal() 
{
	// TODO: Add your specialized code here and/or call the base class
	return CDialog::DoModal();
}

void RangSetting::OnCancel() 
{
	// TODO: Add extra cleanup here
	CDialog::OnCancel();
}

BOOL RangSetting::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
		updateVoltageData(1);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
