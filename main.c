#define RAM_DEFINE
/************************************************************************
*	ファイル名	:	main.c												*
*---------------:-------------------------------------------------------*
*	機能		:	メイン処理ソースファイル							*
************************************************************************/
#include "allinc.h"


//#include "typedefine.h"
#ifdef __cplusplus
//#include <ios>                        // Remove the comment when you use ios
//_SINT ios_base::Init::init_cnt;       // Remove the comment when you use ios
#endif

//const unsigned char	tVersion[4] = {cSG_A,cSG_1,cSG_0,cSG_0};	/* [A1.00] */
//const unsigned char	tVersion[4] = {cSG_A,cSG_1,cSG_0,cSG_1};	/* [A1.01] */	/* A101_01 */
//const unsigned char	tVersion[4] = {cSG_A,cSG_1,cSG_0,cSG_2};	/* [A1.02] */	/* A102_01 */
//const unsigned char	tVersion[4] = {cSG_A,cSG_2,cSG_0,cSG_0};	/* [A2.00] */	/* A200_01 */
//const unsigned char	tVersion[4] = {cSG_A,cSG_2,cSG_0,cSG_1};	/* [A2.01] */	/* A201_01 */
//const unsigned char	tVersion[4] = {cSG_A,cSG_2,cSG_0,cSG_2};	/* [A2.02] */	/* A202_01 */
//const unsigned char	tVersion[4] = {cSG_A,cSG_2,cSG_0,cSG_3};	/* [A2.03] */	/* A203_01 */
//const unsigned char	tVersion[4] = {cSG_G,cSG_A,cSG_0,cSG_1};	/* [gA.01] */	/* gA01_01 */
//const unsigned char	tVersion[4] = {cSG_A,cSG_2,cSG_0,cSG_4};	/* [A2.04] */	/* A204_01 */
const unsigned char	tVersion[4] = {cSG_A,cSG_2,cSG_0,cSG_5};	/* [A2.05] */	/* A205_01 */

#ifdef __cplusplus
extern "C" {
void abort(void);
}
#endif


/************************************************************************
*	関数名		:	main()												*
*---------------:-------------------------------------------------------*
*	機能		:	メイン処理											*
************************************************************************/
void main( void )
{
	clrpsw_i();		/* 割り込み禁止 */
	port_init();	/* ポート設定 */
	clock_init();	/* クロック設定 */
	setpsw_i();		/* 割り込み許可 */
	
	CMT0_init();	/* 2msタイマー設定 */
	SCI5_init();	/* プリンター通信設定 */
	SCI6_init();	/* 外部通信設定 */
	SCI12_init();	/* 紙幣識別機通信設定 */
	RIIC0_init();	/* EEPROM通信設定 */
	
	pEepromInit();		/* EEPROM初期確認処理 */
	pEepromSetting();	/* EEPROM設定読み込み処理 */
	
/* A102_03<S> */
	/* サブクロック,RTC停止中ではないならRTC値確認 */
	if( gfRtcTrbl == 0 )
	{
/* A102_03<E> */
	pRtcRead(&gClockNow);			/* RTC読み込み */
	gSecondMem = gClockNow.Second;	/* 秒カウント値保存 */
	}	/* A102_03 */
	
	gfStandby = 1;					/* 停電検出初期設定 */
	gStandbyChat = 4;				/* 停電検出チャタリングカウント設定 */
	gfBillInhOffReq = 1;			/* 紙幣識別機入金禁止要求 */
	
	gTmMoneyRun = cTM_MONEY_RUN;	/* 入金待機タイマー設定 */
	gTmSwitch = cTM_SWITCH;			/* 点滅表示タイマー設定 */
	gTm10ms = cTM_10MS;				/* 10msタイマー設定 */
	
	/* バージョン表示 */
	gLD1 = tVersion[0];
	gLD2 = tVersion[1] | cSG_DOT;
	gLD3 = tVersion[2];
	gLD4 = tVersion[3];
	
	gTmVer = cTM_VER;
	while( gTmVer )
	{
		/* バージョン表示中に停電,入力,時計確認 */
		mStandby();		/* ディープソフトウェアスタンバイメイン処理 */
		mInput();		/* 入力メイン処理 */
	}
	
/* A102_03<S> */
	/* サブクロック,RTC停止中ではないならRTC値確認 */
	if( gfRtcTrbl == 0 )
	{
/* A102_03<E> */
	/* RTC確認 */
	pRtcRead(&gClockNow);	/* RTC読み込み */
	if( gSecondMem == gClockNow.Second )
	{
		gfRtcTrbl = 1;	/* 時計エラー(RTC未更新) */
	}
	}	/* A102_03 */
	
	/* SW2スイッチ,SW3スイッチONでハードテスト */
	if( gfFKeySW2 == 1 && gfFKeySW3 == 1 )
	{
		gfMode = 1;
		gMode = cHMD_TOP;
		gfDKeySW2 = 1;
		gfDKeySW3 = 1;
	}
	/* SW2スイッチONでメンテナンスモード */
	else if( gfFKeySW2 == 1 )
	{
		gfMode = 1;
		gMode = cMD_TOP;
		gfDKeySW2 =1;
	}
	
	while( 1 )
	{
		mStandby();		/* ディープソフトウェアスタンバイメイン処理 */
		mEeprom();		/* EEPROMメイン処理 */
		mTimer();		/* タイマーメイン処理 */
		mInput();		/* 入力メイン処理 */
		mDisplay();		/* 表示メイン処理 */
		mMode();		/* 動作メイン処理 */
		mAction();		/* 動作開始メイン処理 */
		mError();		/* エラーメイン処理 */
		mBill();		/* 紙幣識別機メイン処理 */
		mCoin();		/* 硬貨選別機メイン処理 */
		mHopper();		/* 硬貨払い出し機メイン処理 */
		mPrinter();		/* プリンターメイン処理 */
		mPulse();		/* 外部パルスメイン処理 */
		mItem();		/* 商品送り出し機メイン処理 */
		mPc();			/* 外部通信メイン処理 */
	}
}


/************************************************************************
*	関数名		:	port_init()											*
*---------------:-------------------------------------------------------*
*	機能		:	ポート設定処理										*
************************************************************************/
void port_init( void )
{
	/* P03,P05,P07 */
	PORT0.PDR.BYTE = 0x00;
	PORT0.PODR.BYTE = 0x00;
	PORT0.PIDR.BYTE = 0x00;
	
	/* P12～P17 */
/* A102_04<S> */
//	PORT1.PDR.BYTE = 0xd0;		/* P14,P16,P17 出力 */
	PORT1.PDR.BYTE = 0xf0;		/* P14,P15,P16,P17 出力 */
/* A102_04<E> */
	PORT1.PODR.BYTE = 0x10;		/* P14 High */
	PORT1.PIDR.BYTE = 0x00;
	
	/* P20～P27 */
	PORT2.PDR.BYTE = 0x07;		/* P20,P21,P22 出力 */
	PORT2.PODR.BYTE = 0x00;
	PORT2.PIDR.BYTE = 0x00;
	
	/* P30～P37(P35は入力専用) */
/* A102_04<S> */
//	PORT3.PDR.BYTE = 0x03;		/* P30,P31 出力 */
	PORT3.PDR.BYTE = 0x02;		/* P31 出力 */
/* A102_04<E> */
	PORT3.PODR.BYTE = 0x00;
	PORT3.PIDR.BYTE = 0x00;
	
	/* P40～P47 */
	PORT4.PDR.BYTE = 0x20;		/* P45 出力 */
	PORT4.PODR.BYTE = 0x00;
	PORT4.PIDR.BYTE = 0x00;
	
	/* P50～P55 */
	PORT5.PDR.BYTE = 0x0d;		/* P50,P52,P53 出力 */
	PORT5.PODR.BYTE = 0x00;
	PORT5.PIDR.BYTE = 0x00;
	
	/* PA0～PA7 */
	PORTA.PDR.BYTE = 0xe0;		/* PA5,PA6,PA7 出力 */
	PORTA.PODR.BYTE = 0xa0;		/* PA5,PA7 High */
	PORTA.PIDR.BYTE = 0x00;
	
	/* PB0～PB7 */
	PORTB.PDR.BYTE = 0x54;		/* PB2,PB4,PB6 出力 */
	PORTB.PODR.BYTE = 0x10;		/* PB4 High */
	PORTB.PIDR.BYTE = 0x00;
	
	/* PC0～PC7 */
	PORTC.PDR.BYTE = 0x78;		/* PC3,PC4,PC5,PC6 出力 */
	PORTC.PODR.BYTE = 0x10;		/* PC4 High */
	PORTC.PIDR.BYTE = 0x00;
	
	/* PD0～PD7 */
	PORTD.PDR.BYTE = 0x00;
	PORTD.PODR.BYTE = 0x00;
	PORTD.PIDR.BYTE = 0x00;
	
	/* PE0～PE7 */
	PORTE.PDR.BYTE = 0x00;
	PORTE.PODR.BYTE = 0x00;
	PORTE.PIDR.BYTE = 0x00;
	
	/* PH0～PH3 */
	PORTH.PDR.BYTE = 0x00;
	PORTH.PODR.BYTE = 0x00;
	PORTH.PIDR.BYTE = 0x00;
	
	/* PJ1,PJ3 */
	PORTJ.PDR.BYTE = 0x00;
	PORTJ.PODR.BYTE = 0x00;
	PORTJ.PIDR.BYTE = 0x00;
}


/************************************************************************
*	関数名		:	clock_init()										*
*---------------:-------------------------------------------------------*
*	機能		:	クロック設定処理									*
************************************************************************/
void clock_init( void )
{
	unsigned char	i;
	
	SYSTEM.PRCR.WORD = 0xA507;	/* レジスタ書き込み許可 */
	
    SYSTEM.VRCR = 0x00;			/* 電圧レギュレータ設定 */
	SYSTEM.PLLPCR.BYTE = 0x01;	/* PLL停止 */
	
	/* サブクロック(RTCとして使用)停止中ならエラー */
	if( RTC.RCR3.BIT.RTCEN == 0 )
	{
		gfRtcTrbl = 1;		/* 時計エラー(RTC未設定) */
	}
	
	SYSTEM.SOSCCR.BYTE = 0x01;	/* サブクロック停止(システムクロックとして使用しない) */
	while( 0x01 != SYSTEM.SOSCCR.BYTE )
	{
		nop();	/* Confirm that the written value can be read correctly. */
	}
	
	SYSTEM.HOCOCR2.BYTE = 0x03;		/* HOCO 50MHz設定 */
	SYSTEM.HOCOWTCR2.BYTE = 0x03;	/* HOCO発振待機時間 9216サイクル */
	SYSTEM.HOCOCR.BYTE = 0x00;		/* HOCO動作 */
	
	/* HOCOクロック発振安定待機時間(350us)待ち (実測値約372us) */
	for( i=0; i<11; i++ )
	{
		nop();
	}
	
	SYSTEM.OPCCR.BYTE = 0x00;	/* 高速動作モード */
	while( 0 != SYSTEM.OPCCR.BIT.OPCMTSF )
	{
		nop();	/* Confirm that the operation power control mode transition completed. */
	}
	
	SYSTEM.SCKCR.LONG = 0x10811110;		/* 周辺モジュールクロックD 1分周,周辺モジュールクロックB 2分周,外部バスクロック 2分周,BCLK出力停止,システムクロック 1分周,FlashIFクロック 2分周 */
	while( 0x10811110 != SYSTEM.SCKCR.LONG )
	{
		nop();	/* Confirm that the written value can be read correctly. */
	}
	
	SYSTEM.BCKCR.BYTE = 0x01;	/* BCLK端子出力 BCLKの2分周(外部バスは無効なので出力されない) */
	while( 0x01 != SYSTEM.BCKCR.BYTE )
	{
		nop();	/* Confirm that the written value can be read correctly. */
	}
	
	SYSTEM.SCKCR3.WORD = 0x0100;	/* システムクロック HOCO選択 */
	while( 0x0100 != SYSTEM.SCKCR3.WORD )
	{
		nop();	/* Confirm that the written value can be read correctly. */
	}
	
	SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
	
	/* RTC停止中ならエラー */
	if( RTC.RCR2.BIT.START == 0 )
	{
		gfRtcTrbl = 1;		/* 時計エラー(RTC未設定) */
	}
}


/************************************************************************
*	関数名		:	CMT0_init()											*
*---------------:-------------------------------------------------------*
*	機能		:	2msタイマー設定処理									*
************************************************************************/
void CMT0_init( void )
{
	SYSTEM.PRCR.WORD = 0xA502;	/* レジスタ書き込み許可 */
	
	MSTP(CMT0) = 0;				/* モジュール停止解除 */
	CMT.CMSTR0.BIT.STR0 = 0;	/* カウント停止 */
	
	CMT0.CMCR.WORD = 0x00C1;	/* コンペアマッチ許可,PCLK(50MHzの2分周)/32 */
	
	CMT0.CMCNT = 0x0000;		/* カウントクリア */
	CMT0.CMCOR = 1562-1;		/* コンペアカウント設定(2ms/1.28us=1,562.5) */
	
	/* 割り込み要求クリア */
	while( 1 == IR(CMT0,CMI0) )
	{
		IR(CMT0,CMI0) = 0;
	}
	
	/* 割り込み優先度設定 */
	IPR(CMT0, CMI0) = 1;
	IEN(CMT0, CMI0) = 1;
	
	CMT.CMSTR0.BIT.STR0 = 1;	/* カウント開始 */
	
	SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
}


/************************************************************************
*	関数名		:	SCI5_init()											*
*---------------:-------------------------------------------------------*
*	機能		:	プリンター通信設定処理								*
************************************************************************/
void SCI5_init( void )
{
	/* 割り込み要求禁止 */
	IEN(SCI5, ERI5) = 0;
	IEN(SCI5, RXI5) = 0;
	IEN(SCI5, TXI5) = 0;
	IEN(SCI5, TEI5) = 0;
	
	SYSTEM.PRCR.WORD = 0xA502;	/* レジスタ書き込み許可 */
	MSTP(SCI5) = 0;				/* モジュール停止解除 */
	SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
	
	/* 送受信禁止 */
	SCI5.SCR.BYTE = 0x00;
	while( 0x00 != (SCI5.SCR.BYTE & 0xF0) )
    {
    	nop();	/* Confirm that bit is actually 0 */
    }
	
	/* ポート設定 */
	goPRIN_TXD = 1;
	PORTA.PDR.BIT.B4 = 1;
	PORTA.PDR.BIT.B3 = 0;
	PORTA.PMR.BIT.B4 = 0;
	PORTA.PMR.BIT.B3 = 0;
	
	MPC.PWPR.BIT.B0WI = 0;		/* レジスタ書き込み許可 */
	MPC.PWPR.BIT.PFSWE = 1;
	
	MPC.PA4PFS.BYTE = 0x0A;
	MPC.PA3PFS.BYTE = 0x0A;
	
	MPC.PWPR.BIT.PFSWE = 0;		/* レジスタ書き込み禁止 */
    MPC.PWPR.BIT.B0WI = 1;
	
	PORTA.PMR.BIT.B3 = 1;
	
	SCI5.SCR.BIT.CKE = 0;
	SCI5.SMR.BYTE = 0x00;		/* 1ストップビット,パリティなし,データ長8ビット */
	SCI5.SCMR.BYTE = 0xF2;
	SCI5.SEMR.BYTE = 0x00;
	SCI5.BRR = 80;				/* 9600bps((25MHz/(64*2^(-1)*9600bps))-1=80.38) */
	
	IPR(SCI5, ) = 2;			/* 割り込み優先度設定 */
	
	IR(SCI5, RXI5) = 0;			/* 割り込み要求クリア */
    IR(SCI5, TXI5) = 0;
	
	/* 常時データ受信待ち */
	SCI5.SCR.BIT.RIE = 1;	/* 受信割り込み許可 */
	SCI5.SCR.BIT.RE = 1;
	IEN(SCI5, ERI5) = 1;
	IEN(SCI5, RXI5) = 1;
}


/************************************************************************
*	関数名		:	SCI6_init()											*
*---------------:-------------------------------------------------------*
*	機能		:	外部通信設定処理									*
************************************************************************/
void SCI6_init( void )
{
	/* 割り込み要求禁止 */
	IEN(SCI6, ERI6) = 0;
	IEN(SCI6, RXI6) = 0;
	IEN(SCI6, TXI6) = 0;
	IEN(SCI6, TEI6) = 0;
	
	SYSTEM.PRCR.WORD = 0xA502;	/* レジスタ書き込み許可 */
	MSTP(SCI6) = 0;				/* モジュール停止解除 */
	SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
	
	/* 送受信禁止 */
	SCI6.SCR.BYTE = 0x00;
	while( 0x00 != (SCI6.SCR.BYTE & 0xF0) )
    {
    	nop();	/* Confirm that bit is actually 0 */
    }
	
	/* ポート設定 */
	goPC_TXD = 1;
	PORTB.PDR.BIT.B1 = 1;
	PORTB.PDR.BIT.B0 = 0;
	PORTB.PMR.BIT.B1 = 0;
	PORTB.PMR.BIT.B0 = 0;
	
	MPC.PWPR.BIT.B0WI = 0;		/* レジスタ書き込み許可 */
	MPC.PWPR.BIT.PFSWE = 1;
	
	MPC.PB1PFS.BYTE = 0x0B;
	MPC.PB0PFS.BYTE = 0x0B;
	
	MPC.PWPR.BIT.PFSWE = 0;		/* レジスタ書き込み禁止 */
    MPC.PWPR.BIT.B0WI = 1;
	
	PORTB.PMR.BIT.B0 = 1;
	
	SCI6.SCR.BIT.CKE = 0;
	SCI6.SMR.BYTE = 0x00;		/* 1ストップビット,パリティなし,データ長8ビット */
	SCI6.SCMR.BYTE = 0xF2;
	SCI6.SEMR.BYTE = 0x00;
	SCI6.BRR = 80;				/* 9600bps((25MHz/(64*2^(-1)*9600bps))-1=80.38) */
	
	IPR(SCI6, ) = 2;			/* 割り込み優先度設定 */
	
	IR(SCI6, RXI6) = 0;		/* 割り込み要求クリア */
    IR(SCI6, TXI6) = 0;
	
	/* 常時データ受信待ち */
	SCI6.SCR.BIT.RIE = 1;	/* 受信割り込み許可 */
	SCI6.SCR.BIT.RE = 1;
	IEN(SCI6, ERI6) = 1;
	IEN(SCI6, RXI6) = 1;
}


/************************************************************************
*	関数名		:	SCI12_init()										*
*---------------:-------------------------------------------------------*
*	機能		:	紙幣識別機通信設定処理								*
************************************************************************/
void SCI12_init( void )
{
	/* 割り込み要求禁止 */
	IEN(SCI12, ERI12) = 0;
	IEN(SCI12, RXI12) = 0;
	IEN(SCI12, TXI12) = 0;
	IEN(SCI12, TEI12) = 0;
	
	SYSTEM.PRCR.WORD = 0xA502;	/* レジスタ書き込み許可 */
	MSTP(SCI12) = 0;			/* モジュール停止解除 */
	SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
	
	/* 送受信禁止 */
	SCI12.SCR.BYTE = 0x00;
	while( 0x00 != (SCI12.SCR.BYTE & 0xF0) )
    {
    	nop();	/* Confirm that bit is actually 0 */
    }
	
	/* ポート設定 */
	goBILL_TXD = 1;
	PORTE.PDR.BIT.B1 = 1;
	PORTE.PDR.BIT.B2 = 0;
	PORTE.PMR.BIT.B1 = 0;
	PORTE.PMR.BIT.B2 = 0;
	
	MPC.PWPR.BIT.B0WI = 0;		/* レジスタ書き込み許可 */
	MPC.PWPR.BIT.PFSWE = 1;
	
	MPC.PE1PFS.BYTE = 0x0C;
	MPC.PE2PFS.BYTE = 0x0C;
	
	MPC.PWPR.BIT.PFSWE = 0;		/* レジスタ書き込み禁止 */
    MPC.PWPR.BIT.B0WI = 1;
	
	PORTE.PMR.BIT.B2 = 1;
	
	SCI12.SCR.BIT.CKE = 0;
	SCI12.SMR.BYTE = 0x20;		/* 1ストップビット,偶数パリティ,パリティビット付加,データ長8ビット */
	SCI12.SCMR.BYTE = 0xF2;
	SCI12.SEMR.BYTE = 0x00;
	SCI12.BRR = 162;			/* 4800bps((25MHz/(64*2^(-1)*4800bps))-1=161.76) */
	
	IPR(SCI12, ) = 2;			/* 割り込み優先度設定 */
	
	IR(SCI12, RXI12) = 0;		/* 割り込み要求クリア */
    IR(SCI12, TXI12) = 0;
	
	/* 常時データ受信待ち */
	SCI12.SCR.BIT.RIE = 1;	/* 受信割り込み許可 */
	SCI12.SCR.BIT.RE = 1;
	IEN(SCI12, ERI12) = 1;
	IEN(SCI12, RXI12) = 1;
}


/************************************************************************
*	関数名		:	RIIC0_init()										*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM通信設定処理									*
************************************************************************/
void RIIC0_init( void )
{
	/* ポート設定 */
	PORT1.PDR.BIT.B2 = 0;
	PORT1.PDR.BIT.B3 = 0;
	PORT1.PMR.BIT.B2 = 0;
	PORT1.PMR.BIT.B3 = 0;
	
	MPC.PWPR.BIT.B0WI = 0;			/* レジスタ書き込み許可 */
	MPC.PWPR.BIT.PFSWE = 1;
	
	MPC.P12PFS.BIT.PSEL = 0x0F;		/* P12 SCL */
	MPC.P13PFS.BIT.PSEL = 0x0F;		/* P13 SDA */
	
	MPC.PWPR.BIT.PFSWE = 0;			/* レジスタ書き込み禁止 */
	MPC.PWPR.BIT.B0WI = 1;
	
	/* 割り込み禁止 */
	IEN(RIIC0, EEI0) = 0;
	IEN(RIIC0, RXI0) = 0;
	IEN(RIIC0, TXI0) = 0;
	IEN(RIIC0, TEI0) = 0;
	
	SYSTEM.PRCR.WORD = 0xA502;	/* レジスタ書き込み許可 */
	MSTP(RIIC0) = 0;			/* モジュール停止解除 */
	SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
	
	RIIC0.ICCR1.BIT.ICE = 0;	/* SCL,SDA端子 非駆動状態 */
    while( 0 != RIIC0.ICCR1.BIT.ICE )
	{
		nop();	/* Confirm that the ICCR1.ICE bit is 0 */
	}
	
	RIIC0.ICCR1.BIT.IICRST = 1;		/* IICリセット */
	
	/* 割り込み禁止 */
	RIIC0.ICIER.BYTE = 0x00;
	while( RIIC0.ICIER.BYTE != 0x00 )
	{
		nop();	/* Confirm that the interrupt request is disabled */
	}
	
	/* 割り込み要求クリア */
	IR(RIIC0, RXI0) = 0;
	IR(RIIC0, TXI0) = 0;
	
	RIIC0.ICCR1.BIT.ICE = 1;	/* 内部リセット */
	
	RIIC0.ICSER.BIT.SAR0E = 0;	/* SARL0,SARU0設定値無効 */
	RIIC0.SARU0.BIT.FS = 0;		/* 7ビットアドレスフォーマット */
	RIIC0.SARL0.BYTE = 0x10;	/* スレーブアドレス設定 */
	
	/* 通信ビットレート設定 100kbps */
	RIIC0.ICMR1.BIT.CKS = 2;	/* 基準クロック PCLK/4 */
	RIIC0.ICBRH.BIT.BRH = 24;	/* SCLクロックのHigh幅 24カウント */
	RIIC0.ICBRL.BIT.BRL = 29;	/* SCLクロックのLow幅 29カウント */
	
	RIIC0.ICMR3.BIT.ACKWP = 1;	/* ACKBTビット書き込み許可 */
	RIIC0.ICFER.BIT.MALE = 1;	/* マスタアービトレーションロスト検出許可 */
	
	/* 割り込み許可 */
	RIIC0.ICIER.BIT.TIE = 1;
	RIIC0.ICIER.BIT.RIE = 1;
	RIIC0.ICIER.BIT.NAKIE = 1;
	RIIC0.ICIER.BIT.SPIE = 1;
	RIIC0.ICIER.BIT.ALIE = 1;
	
	RIIC0.ICCR1.BIT.IICRST = 0;		/* IICリセット解除 */
	
	/* ポート設定 */
	PORT1.PMR.BIT.B2 = 1;
	PORT1.PMR.BIT.B3 = 1;
	
	/* 割り込み優先度設定 */
	IPR(RIIC0, EEI0) = 2;
	IPR(RIIC0, RXI0) = 2;
	IPR(RIIC0, TXI0) = 2;
	IPR(RIIC0, TEI0) = 2;
	
	/* 割り込み要求許可 */
	IEN(RIIC0, EEI0) = 1;
	IEN(RIIC0, RXI0) = 1;
	IEN(RIIC0, TXI0) = 1;
}


#ifdef __cplusplus
void abort(void)
{

}
#endif
