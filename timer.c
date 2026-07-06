/************************************************************************
*	ファイル名	:	timer.c												*
*---------------:-------------------------------------------------------*
*	機能		:	タイマー処理ソースファイル							*
************************************************************************/
#include "allinc.h"


/************************************************************************
*	関数名		:	mTimer()											*
*---------------:-------------------------------------------------------*
*	機能		:	タイマーメイン処理									*
************************************************************************/
void mTimer( void )
{
/* gA01_02<S> */
	unsigned char	flg_500ms = 0;		/* 500ms経過フラグ */
/* gA01_02<E> */
	
	/* メインタイマー */
	if( gfMainTimer == 1 )
	{
		gfMainTimer = 0;
		
		/* 点滅表示タイマー */
		if( gTmSwitch > 0 )
		{
			gTmSwitch--;
			
			/* 500ms毎にgfSwitchを切り替え */
			if( gTmSwitch == 0 )
			{
				gTmSwitch = cTM_SWITCH;
				
				if( gfSwitch == 0 )
				{
					gfSwitch = 1;
				}
				else
				{
					gfSwitch = 0;
				}
				
/* gA01_02<S> */
				flg_500ms = 1;
/* gA01_02<E> */
			}
		}
		
		/* 動作タイマー */
		if( gTmMode > 0 )
		{
			gTmMode--;
		}
		
		/* 100円硬貨切れ確定タイマー */
		if( gTmHopperNend > 0 )
		{
			gTmHopperNend--;
		}
		
		/* 入金待機タイマー */
		if( gTmMoneyRun > 0 )
		{
			gTmMoneyRun--;
			if( gTmMoneyRun == 0 )
			{
				gfBillInReq1 = 1;	/* 紙幣取り込み要求 */
			}
		}
		
		/* 紙幣識別機処理制限タイマー */
		if( gTmBillDisp > 0 )
		{
			gTmBillDisp--;
		}
		
		/* 紙幣識別機コネクタ抜けタイマー */
		if( gTmBillConet > 0 )
		{
			gTmBillConet--;
			if( gTmBillConet == 0 )
			{
				gfBillCon = 1;	/* 紙幣識別機コネクタ抜け確定 */
			}
		}
		
		/* プリンター通信タイマー */
		if( gPrinCom.Timer > 0 )
		{
			gPrinCom.Timer--;
		}
		
		/* 外部通信タイマー */
		if( gPcCom.Timer > 0 )
		{
			gPcCom.Timer--;
		}
		
		/* 外部通信受信タイマー */
		if( gPcCom.RX_Timer > 0 )
		{
			gPcCom.RX_Timer--;
		}
		
		/* 外部パルス禁止タイマー */
		if( gTmPulseWait > 0 )
		{
			gTmPulseWait--;
		}
		
		/* 商品送り出し機タイマー */
		if( gTmItem > 0 )
		{
			gTmItem--;
		}
		
		/* 商品送り出し機搬送板タイマー */
		if( gTmItemBoard > 0 )
		{
			gTmItemBoard--;
		}
		
		/* 商品送り出し機エラータイマー */
		if( gTmItemErr > 0 )
		{
			gTmItemErr--;
		}
		
		/* 商品送り出し機エラー表示タイマー */
		if( gTmItemErrDisp > 0 )
		{
			gTmItemErrDisp--;
		}
		
/* A200_02<S> */
		/* エラー表示タイマー */
		if( gTmErrDisp > 0 )
		{
			gTmErrDisp--;
			
			/* エラー表示時間なしならエラー番号記憶値クリア */
			if( gTmErrDisp == 0 )
			{
				gErrorMem = 0;
			}
		}
/* A200_02<E> */
		
		/* つり銭返却待ちタイマー */
		if( gTmReturn > 0 )
		{
			gTmReturn--;
		}
		
/* gA01_02<S> */
		/* ホッパーメンテナンス状態の営業中ランプ点滅タイマー */
		if( flg_500ms == 1 )
		{
			gHopperSwitchCnt++;
			/* 1周期分終了したら点滅タイマカウント初期化 */
			if( gHopperSwitchCnt >= gHopperSwitchCntMax )
			{
				gHopperSwitchCnt = 0;
			}
			/* 消灯時間：0.5s固定 */
			if( gHopperSwitchCnt == (gHopperSwitchCntMax - 1) )
			{
				gfHopperSwitch = 1;					/* 消灯 */
			}
			else
			{
				gfHopperSwitch = 0;					/* 点灯 */
			}
		}
/* gA01_02<E> */
	}
}
