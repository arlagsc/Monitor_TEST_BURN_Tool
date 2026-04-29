#if !defined(AFX_MYLISTCTRL_H__E447404B_F4B5_4276_A0B5_C8FA147899F4__INCLUDED_)
#define AFX_MYLISTCTRL_H__E447404B_F4B5_4276_A0B5_C8FA147899F4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MyListCtrl.h : header file
//

#include "Command.h"

#define TEST_ITEM_ID			1
#define TEST_ITEM_BOARD			2
#define TEST_ITEM_CH			3
#define TEST_ITEM_IR			4
#define TEST_ITEM_DELAY			5
#define TEST_ITEM_CMD			6

#define TEST_VOLTAGE_TOTAL		16
#define TEST_VIDEO_TOTAL		7
#define TEST_AUDIO_TOTAL		8

/////////////////////////////////////////////////////////////////////////////
// CMyListCtrl window
struct TestIdDesc{
	char szTestId[6];
	char szTestDesc[32];
};

//注意16进制必须统一为小写,否则会影响比较语句
static const TestIdDesc aTestIdDesc[] = 
{
	{"01","NULL"},
	{"02","DVD_Audio"},
	{"03","SPDIF_Audio"},
	{"04","USB_Audio"},
	{"05","DVB_Audio"},
	{"06","Line_Audio"},
	{"07","DVB_Audio"},
	{"08","VCR_Audio"},
	{"09","DVB_Audio"},
	{"20","+1.2V"},
	{"21","+1.8V"},
	{"22","+3.3V"},
	{"23","ANT_+5V"},
	{"24","POWER_+5V"},
	{"25","POWER_+12V"},
	{"26","SCART_p16 1V-3V"},
	{"27","SCART_p8 5V-7V"},
	{"28","SCART_p8 9V-12V"},
	{"29","ANT_+13V"},
	{"2a","STANDBY"},
	{"31","ANT_+18V"},
	{"32","充电指示_+2V"},
	{"44","VCR_OUT"},
	{"45","VCR_IN"},
	{"46","VCR_IN"},
	{"47","CVBS_OUT"},
	{"49","RGB_OUT"},
	{"4b","AV1_in"},
	{"4c","S_VIDEO2 in"},
	{"4e","VGA_in"},
	{"4f","YPbPr_in"},
	{"50","USB_CVBS out"},
	{"52","CVBS_OUT"},
	{"53","DTV"},
	{"54","YUV_OUT"},
	{"55","YUV"},
	{"56","SCART_CVBS in"},
	{"57","SCART_GRB in"},
	{"58","S_VIDEO1 in"},
	{"5a","HDMI1"},
	{"ab","烧录Flash"},
};

static const CString aTestBoard[] = 
{
	"01",
	"02",
};

static const TestIdDesc aTestChVoltVideo[TEST_VOLTAGE_TOTAL+TEST_VIDEO_TOTAL] = 
{
	{"6400","电压ADC1"},
	{"6401","电压ADC2"},
	{"6402","电压ADC3"},
	{"6403","电压ADC4"},
	{"6404","电压ADC5"},
	{"6405","电压ADC6"},
	{"6406","电压ADC7"},
	{"6407","电压ADC8"},
	{"6408","电压ADC9"},
	{"6409","电压ADC10"},
	{"640a","电压ADC11"},
	{"640b","电压ADC12"},
	{"640c","电压ADC13"},
	{"640d","电压ADC14"},
	{"640e","电压ADC15"},
	{"640f","电压ADC16"},
	{"6300","视频CVBS1"},
	{"6301","视频CVBS2"},
	{"6302","视频YC"},
	{"6303","视频YPbPr"},
	{"6304","视频RGB"},
	{"6305","视频HDMI1"},
	{"6306","视频HDMI2"},
};

static const TestIdDesc aTestChAudio[TEST_AUDIO_TOTAL] = 
{
	{"6500","声音MCU1"},
	{"6501","声音MCU2"},
	{"6502","声音MCU3"},
	{"6503","声音MCU4"},
	{"6504","声音MCU5"},
	{"6505","声音MCU6"},
	{"6506","声音MCU7"},
	{"6507","声音MCU8"},
};

static const CString aTestIR_NEC[] = 
{
	"abcdf0",
	"abcdf1",
	"abcdf2",
	"abcdf3",
	"abcdf4",
	"abcdf5",
	"abcdf6",
	"abcdf7",
	"abcdf8",
	"abcdf9",
	"abcdfa",
	"abcdfb",
	"abcdfc",
	"abcdfd",
	"abcdfe",
	"abcdff",
	"abcde0",
	"abcde1",
	"abcde2",
	"abcde3",
	"abcde4",
	"abcde5",
	"abcde6",
	"abcde7",
	"abcde8",
	"abcde9",
	"abcdea",
	"abcdeb",
	"abcdec",
	"abcded",
	"abcdee",
	"abcdef",
	"abcdd0",
	"abcdd1",
	"abcdd2",
	"abcdd3",
	"abcdd4",
	"abcdd5",
	"abcdd6",
	"abcdd7",
	"abcdd8",
	"abcdd9",
	"abcdda",
	"abcddb",
	"abcddc",
	"abcddd",
	"abcdde",
	"abcddf",
};

class CMyListCtrl : public CListCtrl
{
// Construction
public:
	CMyListCtrl();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMyListCtrl)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	void set_DropDownSize(CComboBox& box, UINT LinesToDisplay);
	void UpdateCmd(int nRow);
	virtual ~CMyListCtrl();

	// Generated message map functions
	CComboBox m_Combox;
	CString m_Str;
	int m_Row;
	int m_Col;
	UINT m_uTimer;

protected:
	//{{AFX_MSG(CMyListCtrl)
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MYLISTCTRL_H__E447404B_F4B5_4276_A0B5_C8FA147899F4__INCLUDED_)
