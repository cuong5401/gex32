/************************************************************************
*	ファイル名	:	standby.c											*
*---------------:-------------------------------------------------------*
*	機能		:	ディープソフトウェアスタンバイ処理ソースファイル	*
************************************************************************/
#include "allinc.h"


/************************************************************************
*	関数名		:	mStandby()											*
*---------------:-------------------------------------------------------*
*	機能		:	ディープソフトウェアスタンバイ処理					*
************************************************************************/
void mStandby( void )
{
	unsigned char	dummy;
	
	/* 停電検出,処理中ではないならディープソフトウェアスタンバイ実行 */
	if( gfStandby == 0 && gfStandbyMode == 0 )
	{
		gfStandbyMode = 1;
		
		/* ディープソフトウェアスタンバイ解除によるリセットなしなら実行 */
		if( SYSTEM.RSTSR0.BIT.DPSRSTF == 0 )
		{
			/* 入金禁止 */
			goCOIN_100_BLK = 0;		/* 100円入金禁止 */
			goCOIN_500_BLK = 0;		/* 500円入金禁止 */
			
			/* 紙幣識別機通信送信中なら完了までループ */
			while( gBillCom.TX_idle != 0 )
			{
				nop();
			}
			
			/* 紙幣識別機SYN信号停止 */
			SYSTEM.PRCR.WORD = 0xA502;	/* レジスタ書き込み許可 */
			MSTP(CMT1) = 0;				/* モジュール停止 */
			CMT.CMSTR0.BIT.STR1 = 0;	/* カウント停止 */
			SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
			
			/* プリンター割り込み要求禁止 */
			IEN(SCI5, ERI5) = 0;
			IEN(SCI5, RXI5) = 0;
			IEN(SCI5, TXI5) = 0;
			IEN(SCI5, TEI5) = 0;
			
			/* 外部通信割り込み要求禁止 */
			IEN(SCI6, ERI6) = 0;
			IEN(SCI6, RXI6) = 0;
			IEN(SCI6, TXI6) = 0;
			IEN(SCI6, TEI6) = 0;
			
			/* 紙幣識別機割り込み要求禁止 */
			IEN(SCI12, ERI12) = 0;
			IEN(SCI12, RXI12) = 0;
			IEN(SCI12, TXI12) = 0;
			IEN(SCI12, TEI12) = 0;
			
			/* 商品送り出し中なら停止 */
			if( gItemCtrl != 0 )
			{
				goITEM_OUT = 0;		/* 商品送り出し停止 */
				gItemCtrl = 0;
			}
			
			/* 硬貨払い出し中なら停止 */
			if( gHopperCtrl != 0 )
			{
				gfCoinStop = 1;	/* 硬貨払い出し停止 */
				
				/* 払い出し停止までループ */
				while( gHopperCtrl != 0 )
				{
					mHopper();		/* 硬貨払い出し機メイン処理 */
				}
			}
			
			/* メインループでEEPROM書き込み処理中なら停止 */
			while( gEepromCtrl != 0 )
			{
				mEeprom();		/* EEPROMメイン処理 */
			}
			
			/* 実払い出し枚数ありなら払い出し枚数更新 */
			if( gCoinOutRam > 0 )
			{
				/* 払い出し枚数更新 */
				gCoin100OutCounter += gCoinOutRam;	/* 100円払い出しトータル枚数更新 */
				/* 9999超えなら10000減算 */
				if( gCoin100OutCounter > 9999 )
				{
					gCoin100OutCounter -= 10000;
				}
				gfErm100Out = 1;		/* 100円払い出しトータル枚数書き込み要求 */
				
				gCoinOutRam = 0;	/* 実払い出し枚数クリア */
			}
			
			/* 1000円エスクロ中なら入金枚数更新 */
			if( gfReserve == 1 )
			{
				gfReserve = 0;	/* エスクロ状態クリア */
				
				gBill1000Counter++;	/* 1000円入金トータル枚数更新 */
				/* 9999超えなら10000減算 */
				if( gBill1000Counter > 9999 )
				{
					gBill1000Counter -= 10000;
				}
				gfErm1000In = 1;	/* 1000円入金トータル枚数書き込み要求 */
			}
			
			/* EEPROM書き込み要求があれば書き込み */
/* A200_02,A200_04<S> */
//			while( gEepromCtrl != 0 || gEepromWriteReq != 0 || gEepromReqNo != cNO_IDLE )
			while( gEepromCtrl != 0 || gEepromWriteReq != 0 || gEepromWriteReq2 != 0 || gEepromReqNo != cNO_IDLE )
/* A200_02,A200_04<E> */
			{
				mEeprom();		/* EEPROMメイン処理 */
			}
			
			/* 2msタイマー停止 */
			SYSTEM.PRCR.WORD = 0xA502;	/* レジスタ書き込み許可 */
			MSTP(CMT0) = 0;				/* モジュール停止解除 */
			CMT.CMSTR0.BIT.STR0 = 0;	/* カウント停止 */
			SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
			
			/* ポート設定 全入力 */
			/* P03,P05,P07 */
			PORT0.PDR.BYTE = 0x00;
			PORT0.PODR.BYTE = 0x00;
			PORT0.PIDR.BYTE = 0x00;
			
			/* P12～P17 */
			PORT1.PDR.BYTE = 0x00;
			PORT1.PODR.BYTE = 0x00;
			PORT1.PIDR.BYTE = 0x00;
			
			/* P20～P27 */
			PORT2.PDR.BYTE = 0x00;
			PORT2.PODR.BYTE = 0x00;
			PORT2.PIDR.BYTE = 0x00;
			
			/* P30～P37(P35は入力専用) */
			PORT3.PDR.BYTE = 0x00;
			PORT3.PODR.BYTE = 0x00;
			PORT3.PIDR.BYTE = 0x00;
			
			/* P40～P47 */
			PORT4.PDR.BYTE = 0x00;
			PORT4.PODR.BYTE = 0x00;
			PORT4.PIDR.BYTE = 0x00;
			
			/* P50～P55 */
			PORT5.PDR.BYTE = 0x00;
			PORT5.PODR.BYTE = 0x00;
			PORT5.PIDR.BYTE = 0x00;
			
			/* PA0～PA7 */
			PORTA.PDR.BYTE = 0x00;
			PORTA.PODR.BYTE = 0x00;
			PORTA.PIDR.BYTE = 0x00;
			
			/* PB0～PB7 */
			PORTB.PDR.BYTE = 0x00;
			PORTB.PODR.BYTE = 0x00;
			PORTB.PIDR.BYTE = 0x00;
			
			/* PC0～PC7 */
			PORTC.PDR.BYTE = 0x00;
			PORTC.PODR.BYTE = 0x00;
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
			
			DMAC.DMAST.BIT.DMST = 0;	/* DMAC停止 */
			DTC.DTCST.BIT.DTCST = 0;	/* DTC停止 */
			
			SYSTEM.PRCR.WORD = 0xA503;		/* レジスタ書き込み許可 */
			
			SYSTEM.OSTDCR.BIT.OSTDE = 0;	/* 発振停止検出機能無効 */
			
			SYSTEM.SBYCR.BIT.SSBY = 1;		/* WAIT命令実行後、ディープソフトウェアスタンバイモード移行 */
			SYSTEM.DPSBYCR.BIT.DPSBY = 1;
			
			SYSTEM.SBYCR.BIT.OPE = 1;			/* アドレスバス、バス制御信号出力状態保持 */
			SYSTEM.DPSBYCR.BIT.DEEPCUT1 = 1;	/* LVD動作停止、POR低消費モード */
			SYSTEM.DPSBYCR.BIT.IOKEEP = 1;		/* ディープソフトウェアスタンバイモード解除後、IOポートの状態保持 */
			
			SYSTEM.DPSIEGR0.BYTE = 0x00;	/* ディープスタンバイ解除要因なし */
			SYSTEM.DPSIEGR2.BYTE = 0x00;
			SYSTEM.DPSIER0.BYTE = 0x00;
			SYSTEM.DPSIER2.BYTE = 0x00;
			
			dummy = SYSTEM.DPSIER0.BYTE;	/* ディープスタンバイ解除フラグクリア */
			dummy = SYSTEM.DPSIFR0.BYTE;
			SYSTEM.DPSIFR0.BYTE = 0x00;
			dummy = SYSTEM.DPSIFR2.BYTE;
			SYSTEM.DPSIFR2.BYTE = 0x00;
			
			SYSTEM.PRCR.WORD = 0xA500;      /* レジスタ書き込み禁止 */
			
			while( 0x0000 != (SYSTEM.PRCR.WORD & 0x000F) )
			{
				nop();	/* Confirm that the written value can be read correctly. */
			}
			
			wait();		/* ディープソフトウェアスタンバイ実行 */
		}
	}
}
