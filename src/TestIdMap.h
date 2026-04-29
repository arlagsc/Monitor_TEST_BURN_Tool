#ifndef _MYIDMAPBUF___2015_
#define _MYIDMAPBUF___2015_

#include "vector"
using namespace std;

class TestIdMap
{
public:
	CString name;
	BYTE testID;
	CString oldId;//兼容老的testId，并将其替换成新的。
	TestIdMap(CString na="",BYTE id=0x0,CString old=""):name(na),testID(id),oldId(old){}
};

class IdMapBuf
{
public:
	vector<TestIdMap> idmapbuf;
	void AddIdMap(TestIdMap idmap)
	{
		idmapbuf.push_back(idmap);
	}
	IdMapBuf()
	{
		initData();
	}
	CString findName(BYTE id)
	{
		vector<TestIdMap>::iterator iter;
		for(iter = idmapbuf.begin();iter != idmapbuf.end();iter++)
		{
			if(iter->testID == id)
				return iter->name;
		}
		return "";
	}
	CString oldIdToNew(CString old)//compatible old tesd id
	{
		CString newId = "";
		vector<TestIdMap>::iterator iter;

		for(iter = idmapbuf.begin();iter != idmapbuf.end();iter++)
		{
			if(iter->oldId.Find(old) != -1)
			{
				//return new id
				BYTE temid = iter->testID;
				newId.Format("%02x,%s",temid,iter->name);
				break;
			}		    
		}
		if(newId == "")
		{
			if(old >= "60")
			{
				BYTE byteid;
				byteid = ConvertHexChar(old[0]) *16 + ConvertHexChar(old[1]);
				newId = old+","+findName(byteid);
			}
			else
				newId = old;
        }
		return newId;
	}
	
	char ConvertHexChar(char ch)
	{
		if((ch>='0')&&(ch<='9'))
			return ch-0x30;
		 else if((ch>='A')&&(ch<='F'))
			return ch-'A'+10;
		 else if((ch>='a')&&(ch<='f'))
			return ch-'a'+10;
		 else return (-1);
	}
	void initData()
	{	
		AddIdMap(TestIdMap("panel_5v_12v",0x25));
		AddIdMap(TestIdMap("power_5v",0x24));
		AddIdMap(TestIdMap("power_12v",0x23));
		AddIdMap(TestIdMap("audio_left",0x22));
		AddIdMap(TestIdMap("audio_right",0x21));
		AddIdMap(TestIdMap("ear_left",0x20));
		AddIdMap(TestIdMap("ear_right",0x19));
		AddIdMap(TestIdMap("avout_left",0x18));
		AddIdMap(TestIdMap("avout_right",0x17));
		AddIdMap(TestIdMap("spdif_left",0x16));
		AddIdMap(TestIdMap("spdif_right",0x15));

		AddIdMap(TestIdMap("CVBS1",0x4B));
		AddIdMap(TestIdMap("CVBS2",0x59));
		AddIdMap(TestIdMap("DVD",0x55));
		AddIdMap(TestIdMap("SCART_CVBS",0x56));
		AddIdMap(TestIdMap("SCART_RGB",0x57));
		AddIdMap(TestIdMap("VGA",0x4E));
		AddIdMap(TestIdMap("YUV",0x4F));
		AddIdMap(TestIdMap("ATV",0x52));
		AddIdMap(TestIdMap("DTV",0x53));
        AddIdMap(TestIdMap("AV out",0x40));
		AddIdMap(TestIdMap("HDMI1",0x5A));
		AddIdMap(TestIdMap("HDMI2",0x5B));
		AddIdMap(TestIdMap("HDMI3",0x5C));
		AddIdMap(TestIdMap("USB",0x50));
		AddIdMap(TestIdMap("KEYPAD",0x51));
		AddIdMap(TestIdMap("AUDIO_SPEAKER",0x78));
		AddIdMap(TestIdMap("KEYPAD_1",0x26));
		AddIdMap(TestIdMap("KEYPAD_2",0x27));
		AddIdMap(TestIdMap("CI_CARD",0x49));
       /* AddIdMap(TestIdMap("lnb_18v",0x61,"31"));
	    AddIdMap(TestIdMap("lnb_13v",0x62,"29"));
        AddIdMap(TestIdMap("power_12v",0x63,"25"));
        AddIdMap(TestIdMap("power_5v",0x64,"24"));
        AddIdMap(TestIdMap("power_5v_con",0x65));
        AddIdMap(TestIdMap("power_5v_led",0x66));
        AddIdMap(TestIdMap("power_5v_hdmi",0x67));
        AddIdMap(TestIdMap("power_5v_plug",0x68));
        AddIdMap(TestIdMap("power_3_3v",0x69,"22"));
    	AddIdMap(TestIdMap("power_3_3v_button",0x6A));
       	//20
     	AddIdMap(TestIdMap("power_3_3v_con",0x6B));
        AddIdMap(TestIdMap("power_3_3v_tuner",0x6C));
        AddIdMap(TestIdMap("power_2_5v",0x6D));
        AddIdMap(TestIdMap("power_1_8v",0x6E,"21"));
        AddIdMap(TestIdMap("power_1_5v",0x6F));
        AddIdMap(TestIdMap("power_1_2v",0x70,"20"));
        AddIdMap(TestIdMap("power_1_1v",0x71));
		AddIdMap(TestIdMap("power_1v",0x89));
        AddIdMap(TestIdMap("power_1_35v",0x8A));
        AddIdMap(TestIdMap("eth_ledl_on",0x72));
        AddIdMap(TestIdMap("eth_ledl_off",0x73));
        AddIdMap(TestIdMap("eth_ledr_on",0x74));
        //30
        AddIdMap(TestIdMap("eth_ledr_off",0x75));
        AddIdMap(TestIdMap("scart_cvbs",0x76));
        AddIdMap(TestIdMap("scart_rgb",0x77,"26"));
        AddIdMap(TestIdMap("scart_43",0x78,"28"));
        AddIdMap(TestIdMap("scart_169",0x79,"27"));
		CString audioId = "02,04,05,06,07,08,09";//old audio test id
        AddIdMap(TestIdMap("audio_left",0x7A,audioId));
        AddIdMap(TestIdMap("audio_right",0x7B));
        AddIdMap(TestIdMap("eth",0x7C));
		AddIdMap(TestIdMap("wifi",0x7D));
        AddIdMap(TestIdMap("smart_card",0x7E));
        //40
        AddIdMap(TestIdMap("nand_flash",0x7F));
        AddIdMap(TestIdMap("norflash",0x80));
        AddIdMap(TestIdMap("ddr",0x81));
        AddIdMap(TestIdMap("mute",0x82));
        AddIdMap(TestIdMap("maxvol",0x83));
        AddIdMap(TestIdMap("hdmit_out",0x84,"5a"));
        AddIdMap(TestIdMap("cvbs_out",0x85,"47"));
       	AddIdMap(TestIdMap("ypbpr_out",0x86,"55"));
        AddIdMap(TestIdMap("lnb_22khz",0x87));
 		AddIdMap(TestIdMap("lowpowerwakeup",0x88));
		//50
        AddIdMap(TestIdMap("power_5v_tuner",0x8B,"23"));
        AddIdMap(TestIdMap("rgb_out",0x8C,"49"));
#if 1//Add by cy at 2015/5/29
 		AddIdMap(TestIdMap("Test result",0x8D));
#endif*/
	}
};

#endif
