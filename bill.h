/************************************************************************
*	ファイル名	:	bill.h												*
*---------------:-------------------------------------------------------*
*	機能		:	紙幣識別機処理ヘッダーファイル						*
************************************************************************/
#ifndef _BILL
#define _BILL

#define	cRETRY_CNT			3		/* 再試行回数 */

#define	cMCS_BILL_IN		0		/* 金銭関連通信処理状態:紙幣識別機入力処理 */
#define	cMCS_BILL_OUT		1		/* 金銭関連通信処理状態:紙幣識別機出力処理 */

#define	cBDS_IDLE			0		/* 紙幣識別機処理状態:アイドル */
#define	cBDS_OUT			1		/* 紙幣識別機処理状態:排出処理 */
#define	cBDS_IN1			2		/* 紙幣識別機処理状態:取込処理 */
#define	cBDS_IN2			3		/* 紙幣識別機処理状態:取込処理(後続あり) */

#define	cSEQ00				0		/* 処理シーケンス00 */
#define	cSEQ01				1		/* 処理シーケンス01 */
#define	cSEQ02				2		/* 処理シーケンス02 */
#define	cSEQ03				3		/* 処理シーケンス03 */

#define	cCS_IDLE			0		/* 通信状態:アイドル(正常終了) */
#define	cCS_FAIL			1		/* 通信状態:通信失敗(要再送) */
#define	cCS_INIT			2		/* 通信状態:通信失敗(スタンバイ要求) */
#define	cCS_RX_CMD			3		/* 通信状態:受信コマンド送信中 */
#define	cCS_ARX_CMD			4		/* 通信状態:全受信コマンド送信中 */
#define	cCS_RX_DATA			5		/* 通信状態:データ受信中 */
#define	cCS_TX_CMD			6		/* 通信状態:送信コマンド送信中 */
#define	cCS_TX_DATA			7		/* 通信状態:データ送信中 */
#define	cCS_TX_STB			8		/* 通信状態:スタンバイコマンド送信中 */

#define	cBC_STB				0x58	/* 紙幣識別機コマンド:スタンバイ */
#define	cBC_ARX				0x59	/* 紙幣識別機コマンド:一括入力要求 */
#define	cBC_RX				0x5A	/* 紙幣識別機コマンド:入力要求 */
#define	cBC_TX				0x5B	/* 紙幣識別機コマンド:出力要求 */
#define	cBC_RRX				0x5C	/* 紙幣識別機コマンド:入力再要求 */
#define	cBC_RTX				0x5D	/* 紙幣識別機コマンド:出力再要求 */

#define	cBDC_CTRL			0x10	/* 紙幣識別機データコントロール */
#define	cBDC_REPAY			0x11	/* 返金金額 */

#define	cBDC_BILL			0x18	/* 挿入紙幣枚数 */
#define	cBDC_REPAY_CAPA		0x19	/* つり札払出可能枚数 */
#define	cBDC_OUT			0x1A	/* 払い出し金額 */
#define	cBDC_STATE			0x1B	/* 紙幣識別機状態 */
#define	cBDC_ERR_STATE		0x1C	/* 紙幣識別機異常 */
#define	cBDC_CODE			0x1D	/* 固定データ */
#define	cBDC_GIFT			0x1E	/* ギフト券 */
#define	cBILL_RCMD_MAX		7		/* 紙幣識別機受信コマンド数 */

#define cBILLCOM_ACK1		0x11	/* 紙幣識別機通信:ACK1 */
#define cBILLCOM_ACK2		0x22	/* 紙幣識別機通信:ACK2 */
#define cBILLCOM_ACK3		0x33	/* 紙幣識別機通信:ACK3 */
#define cBILLCOM_ACK4		0x44	/* 紙幣識別機通信:ACK4 */
#define cBILLCOM_ACK5		0x55	/* 紙幣識別機通信:ACK5 */
#define cBILLCOM_NAK		0xEE	/* 紙幣識別機通信:NAK */

#define cSC1_ACK1			0x11	/* 金銭通信:ACK1 */
#define cSC1_ACK2			0x22	/* 金銭通信:ACK2 */
#define cSC1_ACK3			0x33	/* 金銭通信:ACK3 */
#define cSC1_ACK4			0x44	/* 金銭通信:ACK4 */
#define cSC1_ACK5			0x55	/* 金銭通信:ACK5 */
#define cSC1_NAK			0xEE	/* 金銭通信:NAK */


void mBill( void );
void pSendBillCom( void );
unsigned char pBillDataCheck( unsigned char type );
void pBillDataMake( void );

#endif
