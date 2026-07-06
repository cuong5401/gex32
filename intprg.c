/************************************************************************
*
* Device     : RX/RX200/RX210
*
* File Name  : intprg.c
*
* Abstract   : Interrupt Program.
*
* History    : 0.10  (2010-12-17)  [Hardware Manual Revision : 0.10]
*            : 1.00  (2012-06-12)  [Hardware Manual Revision : 1.00]
*            : 1.10  (2012-12-19)  [Hardware Manual Revision : 1.30]
*            : 1.20  (2013-04-01)  [Hardware Manual Revision : 1.40]
*
* NOTE       : THIS IS A TYPICAL EXAMPLE.
*
* Copyright (C) 2013(2010 - 2012) Renesas Electronics Corporation and
* Renesas Solutions Corp. All rights reserved.
*
************************************************************************/

#include "vect.h"
#include "allinc.h"

#pragma section IntPRG

// Exception(Supervisor Instruction)
void Excep_SuperVisorInst(void){/* brk(){  } */}

// Exception(Undefined Instruction)
void Excep_UndefinedInst(void){/* brk(){  } */}

// NMI
void NonMaskableInterrupt(void){/* brk(){  } */}

// Dummy
void Dummy(void){/* brk(){  } */}

// BRK
void Excep_BRK(void){ wait(); }

// BSC BUSERR
void Excep_BSC_BUSERR(void){ }

// FCU FIFERR
void Excep_FCU_FIFERR(void){ }

// FCU FRDYI
void Excep_FCU_FRDYI(void){ }

// ICU SWINT
void Excep_ICU_SWINT(void){ }

// CMT0 CMI0
void Excep_CMT0_CMI0(void)
{
	/*-------------*/
	/* 2ms割り込み */
	/*-------------*/
	unsigned char	temp;
	unsigned char	i;
	
	/* EEPROMタイマー */
	if( gTmEeprom > 0 )
	{
		gTmEeprom--;
	}
	
	/* EEPROM書き込み待ちタイマー */
	if( gTmEepromWait > 0 )
	{
		gTmEepromWait--;
	}
	
	/* 硬貨払い出し機タイマー */
	if( gTmHopper > 0 )
	{
		gTmHopper--;
	}
	
	/* 硬貨払い出し機払い出しカウント入力(チャタリング対応なし) */
	/* 払い出し処理中に入力があれば更新 */
	if( gHopperCtrl != 0 && giHOPPER_CNT == 1 )
	{
		gTmHopperOut++;
	}
	
	/* 停電検出ではないなら通常割り込み処理 */
	if( gfStandby == 1 )
	{
		/* バージョン表示タイマー */
		if( gTmVer > 0 )
		{
			gTmVer--;
		}
		
		/* 10msタイマー */
		if( gTm10ms > 0 )
		{
			gTm10ms--;
			
			if( gTm10ms == 0 )
			{
				gTm10ms = cTM_10MS;
				
				gfMainTimer = 1;
				gfScanTimer = 1;
			}
		}
		
		/* 紙幣識別機通信タイマー */
		if( gBillCom.Timer > 0 )
		{
			gBillCom.Timer--;
		}
		
		/* プリンター通信テスト遅延タイマー */
		if( gTmPrinWait > 0 )
		{
			gTmPrinWait--;
		}
		
		/* 外部通信テスト遅延タイマー */
		if( gTmPcWait > 0 )
		{
			gTmPcWait--;
		}
		
		/* 商品売り切れチェックタイマー */
		if( gTmItemChk > 0 )
		{
			gTmItemChk--;
		}
		
		/* 500円硬貨満タンセンサーチェックタイマー */
		if( gTm500Chk > 0 )
		{
			gTm500Chk--;
		}
		
		/* 停電検出 */
		temp = gfStandbyBuf;		/* 前回値保持 */
		i = giSTANDBY;				/* 1回目入力 */
		if( i == giSTANDBY )		/* 2回目入力 */
		{
			if( i == giSTANDBY )	/* 3回目入力 */
			{
				temp = i;
			}
		}
		
		if( temp == gfStandbyBuf && gfStandbyBuf == 0 )		/* 変化あり? */
		{
			if( gStandbyChat > 0 )		/* カウントあり? */
			{
				gStandbyChat--;			/* カウント更新 */
				if( gStandbyChat == 0 )	/* カウントなし? */
				{
					gfStandby = gfStandbyBuf;	/* 確定値更新 */
				}
			}
		}
		else
		{
			gfStandbyBuf = temp;	/* 前回値更新 */
			gStandbyChat = 4;	/* チャタリングカウント設定 */
		}
		
		/* 外部パルス入力(チャタリング対応なし) */
		/* A接点 */
		/* A接点接続の場合はB接点入力は常時Low */
		if( giPULSE_A == 0 && giPULSE_B == 0 )
		{
			gTmPulseA++;
			
			/* 最大カウント1s */
			if( gTmPulseA > cTM_PULSE_LIMIT )
			{
				gTmPulseA = 0;
			}
		}
		/* B接点 */
		/* B接点接続の場合はA接点入力は常時High */
		else if( giPULSE_B == 0 && giPULSE_A == 1 )
		{
			gTmPulseB++;
			
			/* 最大カウント1s */
			if( gTmPulseB > cTM_PULSE_LIMIT )
			{
				gTmPulseB = 0;
			}
		}
		
		/* キースキャン */
		temp = giDISP_KEY;			/* 表示KEY入力取り込み */
		temp <<= gSendCnt;			/* 位置変換 */
		gKeyInput |= temp;			/* キー入力バッファ保存 */
		
		/* 転送カウンタ */
		gSendCnt++;					/* 転送カウンタカウント */
		if( gSendCnt >= 8 )
		{
			gSendCnt = 0;
		}
		
		/* LED転送処理 */
		goDISP_ENABLE = 1;			/* 表示ENABLE ON出力 */
		
		temp = gDispData[gSendCnt];	/* 表示データ設定 */
		for( i=0; i<8; i++ )		/* SEG データ転送 */
		{
			goDISP_CLOCK = 0;		/* 表示CLOCK OFF出力 */
			
			if( (temp & 0x80) > 0 )
			{
				goDISP_DATA = 1;	/* 表示DATA ON出力 */
			}
			else
			{
				goDISP_DATA = 0;	/* 表示DATA OFF出力 */
			}
			temp <<= 1;
			
			goDISP_CLOCK = 1;		/* 表示CLOCK ON出力 */
		}
		
		temp = 1;
		temp <<= gSendCnt;
		if( gBlueLED == 1 )
		{
			temp |= 0x80;
		}
		else
		{
			temp &= 0x7f;
		}
		
		for( i=0; i<8; i++ )		/* CLM データ転送 */
		{
			goDISP_CLOCK = 0;		/* 表示CLOCK OFF出力 */
			
			if( (temp & 0x80) > 0 )
			{
				goDISP_DATA = 1;	/* 表示DATA ON出力 */
			}
			else
			{
				goDISP_DATA = 0;	/* 表示DATA OFF出力 */
			}
			temp <<= 1;
			
			goDISP_CLOCK = 1;		/* 表示CLOCK ON出力 */
		}
		
		goDISP_LATCH = 1;		/* 表示LATCH ON出力 */
		goDISP_LATCH = 0;		/* 表示LATCH OFF出力 */
		goDISP_ENABLE = 0;		/* 表示ENABLE OFF出力 */
		goDISP_DATA = 0;		/* 表示DATA OFF出力 */
		
		/* キーチャタリング除去 */
		if( gSendCnt == 0 )		/* 表示KEY取り込み完了 */
		{
			gKeyInput &= 0x0f;
			if( gKeyInput == gKeyBuf )	/* キー入力変化? */
			{
				if( gKeyChat > 0 )
				{
					gKeyChat--;		/* チャタリングカウント更新 */
					if( gKeyChat == 0 )
					{
						gKeyFix = gKeyBuf;	/* キー確定 */
					}
				}
			}
			else
			{
				gKeyChat = cKEY_CHAT;	/* チャタリングカウント設定 */
				gKeyBuf = gKeyInput;	/* 入力キー保存 */
			}
			gKeyInput = 0;		/* キー入力クリア */
		}
	}
}

// CMT1 CMI1
void Excep_CMT1_CMI1(void)
{
	/*-------------------------*/
	/* SYN信号タイマー割り込み */
	/*-------------------------*/
	/* 紙幣識別機通信データ送信待ちならデータ送信 */
	if( gfTXWait == 1 )
	{
		gfTXWait = 0;			/* 紙幣識別機通信データ送信待ちクリア */
		gBillCom.TX_ptr = 0;	/* 送信ポインタクリア */
		
		/* データ送信 */
		SCI12.SCR.BIT.TIE = 1;	/* 送信割り込み許可 */
		SCI12.SCR.BIT.TE = 1;
		PORTE.PMR.BIT.B1 = 1;
		IEN(SCI12, TXI12) = 1;
		
		/* SYN信号タイマー設定 */
		SYSTEM.PRCR.WORD = 0xA502;	/* レジスタ書き込み許可 */
		
		MSTP(CMT1) = 0;				/* モジュール停止 */
		CMT.CMSTR0.BIT.STR1 = 0;	/* カウント停止 */
		
		CMT1.CMCR.WORD = 0x00C0;	/* コンペアマッチ許可,PCLK(50MHzの2分周)/8 */
		
		CMT1.CMCNT = 0x0000;		/* カウントクリア */
		CMT1.CMCOR = 2115-1;		/* コンペアカウント設定(約678us/0.32us=2115) */
		
		/* 割り込み要求クリア */
		while( 1 == IR(CMT1, CMI1) )
		{
			IR(CMT1, CMI1) = 0;
		}
		
		/* 割り込み優先度設定 */
		IPR(CMT1, CMI1) = 2;
		IEN(CMT1, CMI1) = 1;
		
		CMT.CMSTR0.BIT.STR1 = 1;	/* カウント開始 */
		
		SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
		
		gBillCom.Timer = cTM_BILLCOM_TIME;	/* 通信タイマー開始 */
	}
	else
	{
		CMT.CMSTR0.BIT.STR1 = 0;	/* カウント停止 */
		goBILL_SYN = 1;		/* 紙幣識別機 SYN信号 High */
	}
}

// CMT2 CMI2
void Excep_CMT2_CMI2(void){ }

// CMT3 CMI3
void Excep_CMT3_CMI3(void){ }

// CAC FERRF
void Excep_CAC_FERRF(void){ }

// CAC MENDF
void Excep_CAC_MENDF(void){ }

// CAC OVFF
void Excep_CAC_OVFF(void){ }

// RSPI0 SPEI0
void Excep_RSPI0_SPEI0(void){ }

// RSPI0 SPRI0
void Excep_RSPI0_SPRI0(void){ }

// RSPI0 SPTI0
void Excep_RSPI0_SPTI0(void){ }

// RSPI0 SPII0
void Excep_RSPI0_SPII0(void){ }

// DOC DOPCF
void Excep_DOC_DOPCF(void){ }

// CMPB CMPB0
void Excep_CMPB_CMPB0(void){ }

// CMPB CMPB1
void Excep_CMPB_CMPB1(void){ }

// RTC CUP
void Excep_RTC_CUP(void){ }

// ICU IRQ0
void Excep_ICU_IRQ0(void){ }

// ICU IRQ1
void Excep_ICU_IRQ1(void){ }

// ICU IRQ2
void Excep_ICU_IRQ2(void){ }

// ICU IRQ3
void Excep_ICU_IRQ3(void){ }

// ICU IRQ4
void Excep_ICU_IRQ4(void){ }

// ICU IRQ5
void Excep_ICU_IRQ5(void){ }

// ICU IRQ6
void Excep_ICU_IRQ6(void){ }

// ICU IRQ7
void Excep_ICU_IRQ7(void){ }

// LVD LVD1
void Excep_LVD_LVD1(void){ }

// LVD LVD2
void Excep_LVD_LVD2(void){ }

///##############################################
// CMPA CMPA1
//void Excep_CMPA_CMPA1(void){ }

// CMPA CMPA2
//void Excep_CMPA_CMPA2(void){ }
///##############################################

// RTC ALM
void Excep_RTC_ALM(void){ }

// RTC PRD
void Excep_RTC_PRD(void){ }

// S12AD S12ADI0
void Excep_S12AD_S12ADI0(void){ }

// S12AD GBADI
void Excep_S12AD_GBADI(void){ }

// ELC ELSR18I
void Excep_ELC_ELSR18I(void){ }

// ELC ELSR19I
void Excep_ELC_ELSR19I(void){ }

// MTU0 TGIA0
void Excep_MTU0_TGIA0(void){ }

// MTU0 TGIB0
void Excep_MTU0_TGIB0(void){ }

// MTU0 TGIC0
void Excep_MTU0_TGIC0(void){ }

// MTU0 TGID0
void Excep_MTU0_TGID0(void){ }

// MTU0 TCIV0
void Excep_MTU0_TCIV0(void){ }

// MTU0 TGIE0
void Excep_MTU0_TGIE0(void){ }

// MTU0 TGIF0
void Excep_MTU0_TGIF0(void){ }

// MTU1 TGIA1
void Excep_MTU1_TGIA1(void){ }

// MTU1 TGIB1
void Excep_MTU1_TGIB1(void){ }

// MTU1 TCIV1
void Excep_MTU1_TCIV1(void){ }

// MTU1 TCIU1
void Excep_MTU1_TCIU1(void){ }

// MTU2 TGIA2
void Excep_MTU2_TGIA2(void){ }

// MTU2 TGIB2
void Excep_MTU2_TGIB2(void){ }

// MTU2 TCIV2
void Excep_MTU2_TCIV2(void){ }

// MTU2 TCIU2
void Excep_MTU2_TCIU2(void){ }

// MTU3 TGIA3
void Excep_MTU3_TGIA3(void){ }

// MTU3 TGIB3
void Excep_MTU3_TGIB3(void){ }

// MTU3 TGIC3
void Excep_MTU3_TGIC3(void){ }

// MTU3 TGID3
void Excep_MTU3_TGID3(void){ }

// MTU3 TCIV3
void Excep_MTU3_TCIV3(void){ }

// MTU4 TGIA4
void Excep_MTU4_TGIA4(void){ }

// MTU4 TGIB4
void Excep_MTU4_TGIB4(void){ }

// MTU4 TGIC4
void Excep_MTU4_TGIC4(void){ }

// MTU4 TGID4
void Excep_MTU4_TGID4(void){ }

// MTU4 TCIV4
void Excep_MTU4_TCIV4(void){ }

// MTU5 TGIU5
void Excep_MTU5_TGIU5(void){ }

// MTU5 TGIV5
void Excep_MTU5_TGIV5(void){ }

// MTU5 TGIW5
void Excep_MTU5_TGIW5(void){ }

// TPU0 TGI0A
void Excep_TPU0_TGI0A(void){ }

// TPU0 TGI0B
void Excep_TPU0_TGI0B(void){ }

// TPU0 TGI0C
void Excep_TPU0_TGI0C(void){ }

// TPU0 TGI0D
void Excep_TPU0_TGI0D(void){ }

// TPU0 TCI0V
void Excep_TPU0_TCI0V(void){ }

// TPU1 TGI1A
void Excep_TPU1_TGI1A(void){ }

// TPU1 TGI1B
void Excep_TPU1_TGI1B(void){ }

// TPU1 TCI1V
void Excep_TPU1_TCI1V(void){ }

// TPU1 TCI1U
void Excep_TPU1_TCI1U(void){ }

// TPU2 TGI2A
void Excep_TPU2_TGI2A(void){ }

// TPU2 TGI2B
void Excep_TPU2_TGI2B(void){ }

// TPU2 TCI2V
void Excep_TPU2_TCI2V(void){ }

// TPU2 TCI2U
void Excep_TPU2_TCI2U(void){ }

// TPU3 TGI3A
void Excep_TPU3_TGI3A(void){ }

// TPU3 TGI3B
void Excep_TPU3_TGI3B(void){ }

// TPU3 TGI3C
void Excep_TPU3_TGI3C(void){ }

// TPU3 TGI3D
void Excep_TPU3_TGI3D(void){ }

// TPU3 TCI3V
void Excep_TPU3_TCI3V(void){ }

// TPU4 TGI4A
void Excep_TPU4_TGI4A(void){ }

// TPU4 TGI4B
void Excep_TPU4_TGI4B(void){ }

// TPU4 TCI4V
void Excep_TPU4_TCI4V(void){ }

// TPU4 TCI4U
void Excep_TPU4_TCI4U(void){ }

// TPU5 TGI5A
void Excep_TPU5_TGI5A(void){ }

// TPU5 TGI5B
void Excep_TPU5_TGI5B(void){ }

// TPU5 TCI5V
void Excep_TPU5_TCI5V(void){ }

// TPU5 TCI5U
void Excep_TPU5_TCI5U(void){ }

// POE OEI1
void Excep_POE_OEI1(void){ }

// POE OEI2
void Excep_POE_OEI2(void){ }

// TMR0 CMIA0
void Excep_TMR0_CMIA0(void){ }

// TMR0 CMIB0
void Excep_TMR0_CMIB0(void){ }

// TMR0 OVI0
void Excep_TMR0_OVI0(void){ }

// TMR1 CMIA1
void Excep_TMR1_CMIA1(void){ }

// TMR1 CMIB1
void Excep_TMR1_CMIB1(void){ }

// TMR1 OVI1
void Excep_TMR1_OVI1(void){ }

// TMR2 CMIA2
void Excep_TMR2_CMIA2(void){ }

// TMR2 CMIB2
void Excep_TMR2_CMIB2(void){ }

// TMR2 OVI2
void Excep_TMR2_OVI2(void){ }

// TMR3 CMIA3
void Excep_TMR3_CMIA3(void){ }

// TMR3 CMIB3
void Excep_TMR3_CMIB3(void){ }

// TMR3 OVI3
void Excep_TMR3_OVI3(void){ }

// SCI2 ERI2
void Excep_SCI2_ERI2(void){ }

// SCI2 RXI2
void Excep_SCI2_RXI2(void){ }

// SCI2 TXI2
void Excep_SCI2_TXI2(void){ }

// SCI2 TEI2
void Excep_SCI2_TEI2(void){ }

// SCI3 ERI3
void Excep_SCI3_ERI3(void){ }

// SCI3 RXI3
void Excep_SCI3_RXI3(void){ }

// SCI3 TXI3
void Excep_SCI3_TXI3(void){ }

// SCI3 TEI3
void Excep_SCI3_TEI3(void){ }

// SCI4 ERI4
void Excep_SCI4_ERI4(void){ }

// SCI4 RXI4
void Excep_SCI4_RXI4(void){ }

// SCI4 TXI4
void Excep_SCI4_TXI4(void){ }

// SCI4 TEI4
void Excep_SCI4_TEI4(void){ }

// DMAC DMAC0I
void Excep_DMAC_DMAC0I(void){ }

// DMAC DMAC1I
void Excep_DMAC_DMAC1I(void){ }

// DMAC DMAC2I
void Excep_DMAC_DMAC2I(void){ }

// DMAC DMAC3I
void Excep_DMAC_DMAC3I(void){ }

// SCI7 ERI7
void Excep_SCI7_ERI7(void){ }

// SCI7 RXI7
void Excep_SCI7_RXI7(void){ }

// SCI7 TXI7
void Excep_SCI7_TXI7(void){ }

// SCI7 TEI7
void Excep_SCI7_TEI7(void){ }

// SCI10 ERI10
void Excep_SCI10_ERI10(void){ }

// SCI10 RXI10
void Excep_SCI10_RXI10(void){ }

// SCI10 TXI10
void Excep_SCI10_TXI10(void){ }

// SCI10 TEI10
void Excep_SCI10_TEI10(void){ }

// SCI0 ERI0
void Excep_SCI0_ERI0(void){ }

// SCI0 RXI0
void Excep_SCI0_RXI0(void){ }

// SCI0 TXI0
void Excep_SCI0_TXI0(void){ }

// SCI0 TEI0
void Excep_SCI0_TEI0(void){ }

// SCI1 ERI1
void Excep_SCI1_ERI1(void){ }

// SCI1 RXI1
void Excep_SCI1_RXI1(void){ }

// SCI1 TXI1
void Excep_SCI1_TXI1(void){ }

// SCI1 TEI1
void Excep_SCI1_TEI1(void){ }

// SCI5 ERI5
void Excep_SCI5_ERI5(void)
{
	/*----------------------------------*/
	/* プリンター通信受信エラー割り込み */
	/*----------------------------------*/
	unsigned char	dummy;
	
	/* 割り込み要求クリア確認までループ */
	do
	{
		/* オーバーランエラー or フレーミングエラーならエラー値保存 */
		if( 1 == SCI5.SSR.BIT.ORER || 1 == SCI5.SSR.BIT.FER )
		{
			gPrinCom.Error = SCI5.SSR.BYTE;
		}
		
		dummy = SCI5.RDR;	/* 空読み */
		
		/* エラーフラグクリア */
		SCI5.SSR.BYTE = (SCI5.SSR.BYTE & ~0x38) | 0xC0;
		while( 0x00 != (SCI5.SSR.BYTE & 0x38) )
		{
			nop();	/* Confirm that bit is actually 0 */
		}
	}
	while( 0 != IR(SCI5, ERI5) );
}

// SCI5 RXI5
void Excep_SCI5_RXI5(void)
{
	/*----------------------------*/
	/* プリンター通信受信割り込み */
	/*----------------------------*/
	gPrinCom.RX_buf = SCI5.RDR;		/* 受信データ保存 */
	gfRxEnd = 1;
}

// SCI5 TXI5
void Excep_SCI5_TXI5(void)
{
	/*----------------------------*/
	/* プリンター通信送信割り込み */
	/*----------------------------*/
	/* 全データ送信完了なら終了 */
	if( gPrinCom.TX_ptr < gPrinCom.TX_size )
	{
		/* 空読み */
		if( 0 == SCI5.SSR.BIT.TEND )
		{
			nop();	/* Dummy read the SSR register */
		}
		
		/* データ送信 */
		SCI5.TDR = gPrinCom.TX_buf[gPrinCom.TX_ptr];	/* 送信データ設定 */
		gPrinCom.TX_ptr++;
	}
	else
	{
		/* 送信割り込み禁止 */
		IEN(SCI5, TXI5) = 0;
		SCI5.SCR.BIT.TIE = 0;
		while( 0 != SCI5.SCR.BIT.TIE )
		{
			nop();	/* Confirm that bit is actually 0 */
		}
		
		/* 送信完了割り込み許可 */
		IR(SCI5, TXI5) = 0;
		SCI5.SCR.BIT.TEIE = 1;
		IEN(SCI5, TEI5) = 1;
	}
}

// SCI5 TEI5
void Excep_SCI5_TEI5(void)
{
	/*--------------------------------*/
	/* プリンター通信送信完了割り込み */
	/*--------------------------------*/
	/* 割り込み要求クリア確認までループ */
	do
	{
		while( 0 != SCI5.SCR.BIT.TEIE && 0 != SCI5.SSR.BIT.TEND )
		{
			PORTA.PMR.BIT.B4 = 0;
			
			/* 送信完了割り込み禁止 */
			SCI5.SCR.BIT.TE = 0;
			SCI5.SCR.BIT.TIE = 0;
			IEN(SCI5, TEI5) = 0;
			SCI5.SCR.BIT.TEIE = 0;
			while( 0 != SCI5.SCR.BIT.TEIE )
			{
				nop();	/* Confirm that bit is actually 0 */
			}
		}
	}
	while( 0 != IR(SCI5, TEI5) );
}

// SCI6 ERI6
void Excep_SCI6_ERI6(void)
{
	/*----------------------------*/
	/* 外部通信受信エラー割り込み */
	/*----------------------------*/
	unsigned char	dummy;
	
	/* 割り込み要求クリア確認までループ */
	do
	{
		/* オーバーランエラー or フレーミングエラーならエラー値保存(エラー値は未使用) */
		if( 1 == SCI6.SSR.BIT.ORER || 1 == SCI6.SSR.BIT.FER )
		{
			gPcCom.Error = SCI6.SSR.BYTE;
		}
		
		dummy = SCI6.RDR;	/* 空読み */
		
		/* エラーフラグクリア */
		SCI6.SSR.BYTE = (SCI6.SSR.BYTE & ~0x38) | 0xC0;
		while( 0x00 != (SCI6.SSR.BYTE & 0x38) )
		{
			nop();	/* Confirm that bit is actually 0 */
		}
	}
	while( 0 != IR(SCI6, ERI6) );
}

// SCI6 RXI6
void Excep_SCI6_RXI6(void)
{
	/*----------------------*/
	/* 外部通信受信割り込み */
	/*----------------------*/
	unsigned char	i;
	
	i = SCI6.RDR;	/* 受信データ保存 */
	
	if( gfMode == 0 )
	{
		/* 通常モードならコマンド受信 */
		gPcCom.RX_buf[gPcCom.RX_size] = i;	/* 受信データ保存 */
		gPcCom.RX_size++;					/* 受信サイズ更新 */
		
		gPcCom.RX_Timer = cTM_PCCOM_RX_TIME;	/* 受信タイマー開始 */
	}
	else
	{
		/* メンテナンスモード(プリンター通信テスト)ならテストデータ受信 */
		gPcCom.RX_buf[0] = i;	/* 受信データ保存 */
		gfPcRxEnd = 1;
	}
}

// SCI6 TXI6
void Excep_SCI6_TXI6(void)
{
	/*----------------------*/
	/* 外部通信送信割り込み */
	/*----------------------*/
	/* 全データ送信完了なら終了 */
	if( gPcCom.TX_ptr < gPcCom.TX_size )
	{
		/* 空読み */
		if( 0 == SCI6.SSR.BIT.TEND )
		{
			nop();	/* Dummy read the SSR register */
		}
		
		/* データ送信 */
		SCI6.TDR = gPcCom.TX_buf[gPcCom.TX_ptr];	/* 送信データ設定 */
		gPcCom.TX_ptr++;
	}
	else
	{
		/* 送信割り込み禁止 */
		IEN(SCI6, TXI6) = 0;
		SCI6.SCR.BIT.TIE = 0;
		while( 0 != SCI6.SCR.BIT.TIE )
		{
			nop();	/* Confirm that bit is actually 0 */
		}
		
		/* 送信完了割り込み許可 */
		IR(SCI6, TXI6) = 0;
		SCI6.SCR.BIT.TEIE = 1;
		IEN(SCI6, TEI6) = 1;
	}
}

// SCI6 TEI6
void Excep_SCI6_TEI6(void)
{
	/*--------------------------*/
	/* 外部通信送信完了割り込み */
	/*--------------------------*/
	/* 割り込み要求クリア確認までループ */
	do
	{
		while( 0 != SCI6.SCR.BIT.TEIE && 0 != SCI6.SSR.BIT.TEND )
		{
			PORTB.PMR.BIT.B1 = 0;
			
			/* 送信完了割り込み禁止 */
			SCI6.SCR.BIT.TE = 0;
			SCI6.SCR.BIT.TIE = 0;
			IEN(SCI6, TEI6) = 0;
			SCI6.SCR.BIT.TEIE = 0;
			while( 0 != SCI6.SCR.BIT.TEIE )
			{
				nop();	/* Confirm that bit is actually 0 */
			}
		}
	}
	while( 0 != IR(SCI6, TEI6) );
	
	gfPcComIdle = 0;	/* 外部通信待機中 */
}

// SCI8 ERI8
void Excep_SCI8_ERI8(void){ }

// SCI8 RXI8
void Excep_SCI8_RXI8(void){ }

// SCI8 TXI8
void Excep_SCI8_TXI8(void){ }

// SCI8 TEI8
void Excep_SCI8_TEI8(void){ }

// SCI9 ERI9
void Excep_SCI9_ERI9(void){ }

// SCI9 RXI9
void Excep_SCI9_RXI9(void){ }

// SCI9 TXI9
void Excep_SCI9_TXI9(void){ }

// SCI9 TEI9
void Excep_SCI9_TEI9(void){ }

// SCI12 ERI12
void Excep_SCI12_ERI12(void)
{
	/*----------------------------------*/
	/* 紙幣識別機通信受信エラー割り込み */
	/*----------------------------------*/
	unsigned char	dummy;
	
	/* 割り込み要求クリア確認までループ */
	do
	{
		/* オーバーランエラー or フレーミングエラーならエラー値保存(エラー値は未使用) */
		if( 1 == SCI12.SSR.BIT.ORER || 1 == SCI12.SSR.BIT.FER )
		{
			gBillCom.Error = SCI12.SSR.BYTE;
		}
		
		dummy = SCI12.RDR;	/* 空読み込み */
		
		/* エラーフラグクリア */
		SCI12.SSR.BYTE = (SCI12.SSR.BYTE & ~0x38) | 0xC0;
		while( 0x00 != (SCI12.SSR.BYTE & 0x38) )
		{
			nop();	/* Confirm that bit is actually 0 */
		}
	}
	while( 0 != IR(SCI12, ERI12) );
}

// SCI12 RXI12
void Excep_SCI12_RXI12(void)
{
	/*----------------------------*/
	/* 紙幣識別機通信受信割り込み */
	/*----------------------------*/
	unsigned char	i;
	
	i = SCI12.RDR;	/* 受信データ保存 */
	
	/* 初回データ受信なら受信開始 */
	if( gBillCom.RX_size == 0 && gBillCom.CommState != cCS_RX_DATA )
	{
		/* 通信中? */
		if( gBillCom.CommState >= cCS_RX_CMD && gBillCom.CommState <= cCS_TX_STB )
		{
			/* データ受信中なら受信データ格納 */
			if( gBillCom.CommState == cCS_RX_DATA )
			{
				gBillCom.RX_buf[gBillCom.RX_size] = i;
				gBillCom.RX_size++;
			}
			else
			{
				/* ACK4なら通信失敗 */
				if( i == cSC1_ACK4 )
				{
					gBillCom.CommState = cCS_INIT;
				}
				/* ACK5なら通信終了 */
				else if( i == cSC1_ACK5 )
				{
					gBillCom.CommState = cCS_IDLE;
				}
				/* NAKなら異常 */
				else if( i == cSC1_NAK )
				{
					gBillCom.CommState = cCS_FAIL;
				}
				else
				{
					/* スタンバイ要求応答 */
					if( gBillCom.CommState == cCS_TX_STB )
					{
						gBillCom.CommState = cCS_IDLE;
					}
					/* 入力要求応答 */
					else if( gBillCom.CommState == cCS_RX_CMD )
					{
						/* ACK1なら通信終了 */
						gBillCom.AckState = i;
						if( i == cSC1_ACK1 )
						{
							gBillCom.CommState = cCS_IDLE;
						}
						else
						{
							gBillCom.RX_size = 0;
							gBillCom.CommState = cCS_RX_DATA;
						}
					}
					/* 一括入力要求応答 */
					else if( gBillCom.CommState == cCS_ARX_CMD )
					{
						gBillCom.AckState = i;
						gBillCom.RX_size = 0;
						gBillCom.CommState = cCS_RX_DATA;
					}
					/* スタンバイ送信応答 */
					else if( gBillCom.CommState == cCS_TX_CMD )
					{
						gBillCom.TX_ptr = 0;	/* 送信ポインタクリア */
						
						/* データ送信 */
						SCI12.SCR.BIT.TIE = 1;	/* 送信割り込み許可 */
						SCI12.SCR.BIT.TE = 1;
						PORTE.PMR.BIT.B1 = 1;
						IEN(SCI12, TXI12) = 1;
						
						gBillCom.CommState = cCS_TX_DATA;
					}
					/* データ送信応答 */
					else if( gBillCom.CommState == cCS_TX_DATA )
					{
						gBillCom.CommState = cCS_IDLE;
					}
				}
			}
		}
	}
	else
	{
		/* 全データ受信なら通信完了 */
		gBillCom.RX_buf[gBillCom.RX_size] = i;
		gBillCom.RX_size++;
		if( gBillCom.RX_size >= (gBillCom.RX_buf[0] + 2) )
		{
			for( i=0; i<gBillCom.RX_size; i++ )
			{
				gBILLCOM_RX_BUF[i] = gBillCom.RX_buf[i];
			}
			gBILLCOM_RX_SIZE = gBillCom.RX_size;
			gBillCom.RX_size = 0;
			gBillCom.CommState = cCS_IDLE;
		}
	}
	
	gBillCom.Timer = cTM_BILLCOM_TIME;	/* 通信タイマー開始 */
}

// SCI12 TXI12
void Excep_SCI12_TXI12(void)
{
	/*----------------------------*/
	/* 紙幣識別機通信送信割り込み */
	/*----------------------------*/
	unsigned char	txend;
	txend = 0;
	
	if( gBillCom.CommState == cCS_RX_CMD ||
		gBillCom.CommState == cCS_ARX_CMD ||
		gBillCom.CommState == cCS_TX_CMD ||
		gBillCom.CommState == cCS_TX_STB )
	{
		if( gBillCom.Cmd_TX_ptr < 2 )
		{
			/* 空読み込み */
			if( 0 == SCI12.SSR.BIT.TEND )
			{
				/* Dummy read the SSR register */
			}
			
			/* コマンド送信 */
			SCI12.TDR = gBillCom.Cmd_TX_buf[gBillCom.Cmd_TX_ptr];	/* 送信データ設定 */
			gBillCom.Cmd_TX_ptr++;
		}
		else
		{
			/* 送信完了 */
			txend = 1;
		}
	}
	else
	{
		if( gBillCom.TX_ptr < gBillCom.TX_size )
		{
			/* 空読み込み */
			if( 0 == SCI12.SSR.BIT.TEND )
			{
				/* Dummy read the SSR register */
			}
			
			/* データ送信 */
			SCI12.TDR = gBillCom.Data_TX_buf[gBillCom.TX_ptr];
			gBillCom.TX_ptr++;
		}
		else
		{
			/* 送信完了 */
			txend = 1;
		}
	}
	
	/* 送信停止処理 */
	if( txend == 1 )
	{
		IEN(SCI12, TXI12) = 0;	/* 送信割り込み禁止 */
		SCI12.SCR.BIT.TIE = 0;
		while( 0 != SCI12.SCR.BIT.TIE )
		{
			nop();	/* Confirm that bit is actually 0 */
		}
		
		IR(SCI12, TXI12) = 0;	/* 送信完了割り込み許可 */
		SCI12.SCR.BIT.TEIE = 1;
		IEN(SCI12, TEI12) = 1;
	}
	
	gBillCom.Timer = cTM_BILLCOM_TIME;	/* 通信タイマー開始 */
}

// SCI12 TEI12
void Excep_SCI12_TEI12(void)
{
	/*--------------------------------*/
	/* 紙幣識別機通信送信完了割り込み */
	/*--------------------------------*/
	/* 割り込み要求クリア確認までループ */
	do
	{
		while( (0 != SCI12.SCR.BIT.TEIE) && (0 != SCI12.SSR.BIT.TEND) )
		{
			PORTE.PMR.BIT.B1 = 0;
			
			SCI12.SCR.BIT.TE = 0;	/* 送信完了割り込み禁止 */
			SCI12.SCR.BIT.TIE = 0;
			IEN(SCI12, TEI12) = 0;
			SCI12.SCR.BIT.TEIE = 0;
			while( 0 != SCI12.SCR.BIT.TEIE )
			{
				nop();	/* Confirm that bit is actually 0 */
			}
		}
	}
	while( 0 != IR(SCI12, TEI12) );
	
	gBillCom.TX_idle = 0;	/* 送信完了 */
}

// SCI12 SCIX0
void Excep_SCI12_SCIX0(void){ }

// SCI12 SCIX1
void Excep_SCI12_SCIX1(void){ }

// SCI12 SCIX2
void Excep_SCI12_SCIX2(void){ }

// SCI12 SCIX3
void Excep_SCI12_SCIX3(void){ }

// RIIC0 EEI0
void Excep_RIIC0_EEI0(void)
{
	/*-----------------------------------*/
	/* EEPROM受信イベント/エラー割り込み */
	/*-----------------------------------*/
	unsigned char	dummy;
	
	/* 割り込み要求クリア確認までループ */
	do
	{
		/* NACK */
		while( RIIC0.ICIER.BIT.NAKIE != 0 && RIIC0.ICSR2.BIT.NACKF != 0 )
		{
			RIIC0.ICIER.BIT.NAKIE = 0;		/* NACK割り込みクリア */
			
			/* 受信割り込み禁止 */
			IEN(RIIC0, RXI0) = 0;
			RIIC0.ICIER.BIT.RIE = 0;
			while( RIIC0.ICIER.BIT.RIE != 0 )
			{
				nop();
			}
			IR(RIIC0, RXI0) = 0;
			
			/* 送信割り込み禁止 */
			IEN(RIIC0, TXI0) = 0;
			RIIC0.ICIER.BIT.TIE = 0;
			while( RIIC0.ICIER.BIT.TIE != 0 )
			{
				nop();
			}
			IR(RIIC0, TXI0) = 0;
			
			/* 送信完了割り込み禁止 */
			IEN(RIIC0, TEI0) = 0;
			RIIC0.ICIER.BIT.TEIE = 0;
			while( RIIC0.ICIER.BIT.TEIE != 0 )
			{
				nop();
			}
			
			RIIC0.ICSR2.BIT.STOP = 0;	/* ストップコンディション検出クリア */
			RIIC0.ICCR2.BIT.SP = 1;		/* ストップコンディション発行 */
			
			dummy = RIIC0.ICDRR;	/* 空読み */
		}
		
		/* アービトレーションロスト */
		while( RIIC0.ICIER.BIT.ALIE != 0 && RIIC0.ICSR2.BIT.AL != 0 )
		{
			RIIC0.ICSR2.BIT.AL = 0;			/* アービトレーションロスト割り込みクリア */
			
			/* 送信完了割り込み禁止 */
			IEN(RIIC0, TEI0) = 0;
			RIIC0.ICIER.BIT.TEIE = 0;
			while( RIIC0.ICIER.BIT.TEIE != 0 )
			{
				nop();
			}
			
			/* 受信割り込み許可 */
			RIIC0.ICIER.BIT.RIE = 1;
			IEN(RIIC0, RXI0) = 1;
			
			/* 送信割り込み許可 */
			RIIC0.ICIER.BIT.TIE = 1;
			IEN(RIIC0, TXI0) = 1;
		}
		
		/* タイムアウト */
		while( RIIC0.ICIER.BIT.TMOIE != 0 && RIIC0.ICSR2.BIT.TMOF != 0 )
		{
			nop();
		}
		
		/* ストップコンディション */
		while( RIIC0.ICIER.BIT.SPIE != 0 && RIIC0.ICSR2.BIT.STOP != 0 )
		{
			RIIC0.ICMR3.BIT.RDRFS = 0;	/* アクノリッジ送信待ちクリア */
			RIIC0.ICMR3.BIT.ACKBT = 0;	/* NACK送信クリア */
			RIIC0.ICSR2.BIT.NACKF = 0;	/* NACK検出クリア */
			RIIC0.ICSR2.BIT.STOP = 0;	/* ストップコンディション検出クリア */
			
			/* NACK受信割り込み許可 */
			RIIC0.ICIER.BIT.NAKIE = 1;
			
			IEN(RIIC0, TEI0) = 0;
			RIIC0.ICIER.BIT.TEIE = 0;
			while( RIIC0.ICIER.BIT.TEIE != 0 )
			{
				nop();
			}
			
			/* 受信割り込み許可 */
			RIIC0.ICIER.BIT.RIE = 1;
			IEN(RIIC0, RXI0) = 1;
			
			/* 送信割り込み許可 */
			RIIC0.ICIER.BIT.TIE = 1;
			IEN(RIIC0, TXI0) = 1;
			
			gfEepromSP = 1;		/* ストップコンディション完了 */
			gTmEepromWait = cTM_EEPROM_WAIT;	/* EEPROM書き込み待ちタイマー設定 */
		}
	}while( IR(RIIC0, EEI0) != 0 );
}

// RIIC0 RXI0
void Excep_RIIC0_RXI0(void)
{
	/*--------------------*/
	/* EEPROM受信割り込み */
	/*--------------------*/
	unsigned char	dummy;
	
	/* 受信データ読み込み開始 */
	if( gfEepromDummy == 0 )
	{
		gfEepromDummy = 1;
		
		/* 受信データバイト数1バイトなら処理 */
		if( gEepromReadSize == 1 )
		{
			RIIC0.ICMR3.BIT.WAIT = 1;	/* 1バイト受信待ち */
		}
		
		dummy = RIIC0.ICDRR;		/* 空読み */
		
		/* 受信データバイト数1バイトなら処理 */
		if( gEepromReadSize == 1 )
		{
			RIIC0.ICMR3.BIT.RDRFS = 1;	/* アクノリッジ送信待ち */
			RIIC0.ICMR3.BIT.ACKBT = 1;	/* NACK送信 */
		}
	}
	/* 受信データ読み込み */
	else
	{
		/* 受信データバイト数残り3バイトなら処理 */
		if( gEepromReadSize == 3 )
		{
			RIIC0.ICMR3.BIT.WAIT = 1;	/* 1バイト受信待ち */
		}
		
		/* 受信データバイト数残り2バイトなら処理 */
		if( gEepromReadSize == 2 )
		{
			RIIC0.ICMR3.BIT.RDRFS = 1;	/* アクノリッジ送信待ち */
			RIIC0.ICMR3.BIT.ACKBT = 1;	/* NACK送信 */
		}
		
		/* 受信データバイト数残り1バイトなら処理 */
		if( gEepromReadSize == 1 )
		{
			RIIC0.ICSR2.BIT.STOP = 0;	/* ストップコンディション検出クリア */
			RIIC0.ICCR2.BIT.SP = 1;		/* ストップコンディション発行 */
		}
		
		gEepromRxBuf[gEepromRxPtr] = RIIC0.ICDRR;	/* 受信データ読み込み */
		gEepromRxPtr++;
		
		/* 受信データバイト数残り0バイトなら処理 */
		gEepromReadSize--;
		if( gEepromReadSize == 0 )
		{
			RIIC0.ICMR3.BIT.ACKBT = 1;	/* NACK送信 */
			RIIC0.ICMR3.BIT.WAIT = 0;	/* 1バイト受信待ち解除 */
		}
	}
}

// RIIC0 TXI0
void Excep_RIIC0_TXI0(void)
{
	/*--------------------*/
	/* EEPROM送信割り込み */
	/*--------------------*/
	RIIC0.ICDRT = gEepromTxBuf[gEepromTxPtr];		/* データ送信 */
	gEepromTxPtr++;
	
	/* 全データ送信で送信完了割り込み */
	if( gEepromSize == gEepromTxPtr )
	{
		/* 送信完了割り込み許可 */
		RIIC0.ICIER.BIT.TEIE = 1;
		IEN(RIIC0, TEI0) = 1;
		
		/* 送信割り込み禁止 */
		IEN(RIIC0, TXI0) = 0;
		RIIC0.ICIER.BIT.TIE = 0;
		while( RIIC0.ICIER.BIT.TIE != 0 )
		{
			nop();
		}
		IR(RIIC0, TXI0) = 0;
	}
}

// RIIC0 TEI0
void Excep_RIIC0_TEI0(void)
{
	/*------------------------*/
	/* EEPROM送信完了割り込み */
	/*------------------------*/
	/* 割り込み要求クリア確認までループ */
	do
	{
		while( RIIC0.ICIER.BIT.TEIE != 0 && RIIC0.ICSR2.BIT.TEND != 0 )
		{
			RIIC0.ICSR2.BIT.TEND = 0;	/* 送信完了クリア */
			
			/* 送信完了割り込み禁止 */
			IEN(RIIC0, TEI0) = 0;
			RIIC0.ICIER.BIT.TEIE = 0;
			while( RIIC0.ICIER.BIT.TEIE != 0 )
			{
				nop();
			}
			
			gfEepromTx = 1;		/* 送信完了 */
			
			/* WP=0なら書き込み */
			if( goEEPROM_WP == 0 )
			{
				/* 書き込み時はストップコンディション発行 */
				RIIC0.ICSR2.BIT.STOP = 0;   /* ストップコンディション検出クリア */
				RIIC0.ICCR2.BIT.SP = 1;		/* ストップコンディション発行 */
			}
		}
	}while( IR(RIIC0, TEI0) != 0 );
}

// SCI11 ERI11
void Excep_SCI11_ERI11(void){ }

// SCI11 RXI11
void Excep_SCI11_RXI11(void){ }

// SCI11 TXI11
void Excep_SCI11_TXI11(void){ }

// SCI11 TEI11
void Excep_SCI11_TEI11(void){ }
