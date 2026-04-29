/*********************************************************** 
文件名称：Command.h 
作 者： yuzhang
版 本：V1.0
创建日期： 2009.4.15
描述：定义一些通信用的常量

修改记录： 
***********************************************************/

#ifndef _CONST_H_
#define _CONST_H_

#define CMD_IR				0x11	/* follwed 3 bytes */
#define CMD_DLY				0x22	/* follwed 1 byte */
#define CMD_TYPE			0x33	/* follwed 1 byte */
#define CMD_BOARD			0x44	/* No Used */
#define CMD_CURB			0x55	/* Current test board 1,2,3,4 max 4 */
#define CMD_IO				0x66	/* P0 P1 P2 3 bytes */
#define CMD_END				0x77	/* No any other data */
#define CMD_VIDEO			0x63	/* follwed 1 byte */
#define CMD_VOLTAGE			0x64	/* follwed 1 byte */
#define CMD_AUDIO			0x65	/* follwed 1 byte */
#define CMD_BURN			0xAB	/* follwed 2 byte */

#define CMD_IR_TOSHIBA		0x12   //TOSHIBA/* follwed 3 bytes */
#define CMD_IR_PANASONIC	0x13   //PANASONIC/* follwed 3 bytes */
#define NEC_SYS_CODE_HIGH			0xAB   //NEC客户码高字节
#define NEC_SYS_CODE_LOW			0xCD   //NEC客户码低字节
#define RC5_SYS_CODE_HIGH			0x53   //RC5码
#define RC6_SYS_CODE_HIGH			0x54   //RC6码高
#define PIONEER_SYS_CODE_HIGH		0x56   //先锋码
#define CXDTV_CUSTOM_CODE_HIGH		0x57   //慈溪海思方案CXDTV自定义遥控格式码

#define START_READY			0x99	/* Ready to PC start */
#define START_TEST			0xaa	/* Ready to test */
#define UART_ERROR			0xbb	/* UART error, try again or issue stop command */
#define TEST_FAILED			0x07	/* Command failed */
#define TEST_SUCCESSED		0x03	/* Command succesed */
#define TEST_05_FAILED		0x05	
#define START_DOWN			0xee

#define MANUAL_START		0xdd	/* PC Control to Start */
#define STOP_EXED			0xcc	/* Stop command executed, wait for next READY signal */

#define CMD_IR_HEAD			"0411"	/* follwed 3 bytes */
#define CMD_DLY_HEAD		"0222"	/* follwed 1 byte */
#define CMD_TYPE_HEAD		"0233"	/* follwed 1 byte */
#define CMD_BOARD_HEAD		"0244"	/* No Used */
#define CMD_CURB_HEAD		"0255"	/* Current test board 1,2,3,4 max 4 */
#define CMD_IO_HEAD			"0466"	/* P0 P1 P2 3 bytes */
#define CMD_END_HEAD		"0177"	/* No any other data */
#define CMD_RAISE_HEAD		"0178"	/* raise the arm */
#define MANUAL_START_HEAD	"01dd"

#define GET_SN               0xea
#define ACK_SN               0xeb
#endif