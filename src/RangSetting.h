#if !defined(AFX_RANGSETTING_H__9E83FF54_2F5B_419A_9E8E_601966085B33__INCLUDED_)
#define AFX_RANGSETTING_H__9E83FF54_2F5B_419A_9E8E_601966085B33__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RangSetting.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// RangSetting dialog

class RangSetting : public CDialog
{
// Construction
public:
	void updateVoltageData(int inOrout);
	RangSetting(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(RangSetting)
	enum { IDD = IDD_DIALOG_VOLTAGE_SETTING };
	CString	m_1_1v_max;
	CString	m_1_1v_min;
	CString	m_1_2v_max;
	CString	m_1_2v_min;
	CString	m_1_35v_max;
	CString	m_1_35v_min;
	CString	m_1_8v_max;
	CString	m_1_8v_min;
	CString	m_12v_max;
	CString	m_12v_min;
	CString	m_13v_max;
	CString	m_13v_min;
	CString	m_18v_max;
	CString	m_18v_min;
	CString	m_1v_max;
	CString	m_1v_min;
	CString	m_2_5v_max;
	CString	m_2_5v_min;
	CString	m_3_3v_max;
	CString	m_3_3v_min;
	CString	m_5v_max;
	CString	m_5v_min;
	CString	m_scart_169_max;
	CString	m_scart_169_min;
	CString	m_scart_43_max;
	CString	m_scart_43_min;
	CString	m_scart_cvbs_max;
	CString	m_scart_cvbs_min;
	CString	m_scart_rgb_max;
	CString	m_scart_rgb_min;
	CString	m_5v_con_max;
	CString	m_5v_con_min;
	CString	m_5v_hdmi_max;
	CString	m_5v_hdmi_min;
	CString	m_5v_led_max;
	CString	m_5v_led_min;
	CString	m_5v_plug_max;
	CString	m_5v_plug_min;
	CString	m_5v_tuner_max;
	CString	m_5v_tuner_min;
	CString	m_audio_left_max;
	CString	m_audio_left_min;
	CString	m_audio_right_max;
	CString	m_audio_right_min;
	CString	m_eth_ledl_off_max;
	CString	m_eth_ledl_off_min;
	CString	m_eth_ledl_on_max;
	CString	m_eth_ledl_on_min;
	CString	m_eth_ledr_off_min;
	CString	m_eth_ledr_off_max;
	CString	m_eth_ledr_on_max;
	CString	m_eth_ledr_on_min;
	CString	m_3_3v_con_max;
	CString	m_3_3v_con_min;
	CString	m_3_3v_tuner_max;
	CString	m_3_3v_tuner_min;
	CString	m_3_3v_button_max;
	CString	m_3_3v_button_min;
	CString	m_1_5v_max;
	CString	m_1_5v_min;
	CString	m_audio_freq_max;
	CString	m_audio_freq_min;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(RangSetting)
	public:
	virtual int DoModal();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(RangSetting)
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_RANGSETTING_H__9E83FF54_2F5B_419A_9E8E_601966085B33__INCLUDED_)
