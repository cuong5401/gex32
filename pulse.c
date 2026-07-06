/************************************************************************
*	ファイル名	:	pulse.c												*
*---------------:-------------------------------------------------------*
*	機能		:	外部パルス処理ソースファイル						*
************************************************************************/
#include "allinc.h"


/************************************************************************
*	関数名		:	mPulse()											*
*---------------:-------------------------------------------------------*
*	機能		:	外部パルスメイン処理								*
************************************************************************/
void mPulse( void )
{
	/* 外部パルス受付可状態の場合、待機状態で入金中でない or 硬貨払い出しテスト中なら入力チェック */
	if( gTmPulseWait == 0 &&
		(((gfMode == 0 && gModeStep == cMD_STEP00 && gSetClear == 1) && (gMoneyIn == 0 && gfChange == 0 && gfSale == 0 && gfReturn == 0 && gfPcCom == 0)) ||
		(gMode == cMD_COINOUT_TEST && gModeStep == cMD_STEP01)) )
	{
		/* 外部パルス入力完了後、1回でも入力ありなら範囲チェック */
		if( giPULSE_A == 1 && gTmPulseA >= 1 )
		{
			/* 外部パルス入力時間が50ms～500ms以内ならカウント */
			if( cTM_PULSE_MIN <= gTmPulseA && gTmPulseA <= cTM_PULSE_MAX )
			{
				gPulseOut++;	/* 外部パルス払い出し枚数更新 */
			}
			
			gTmPulseA = 0;	/* 外部パルスA接点入力タイマークリア */
			gTmPulseWait = cTM_PULSE_WAIT;		/* 外部パルス禁止時間設定 */
		}
		else if( giPULSE_B == 1 && gTmPulseB >= 1 )
		{
			/* 外部パルス入力時間が50ms～500ms以内ならカウント */
			if( cTM_PULSE_MIN <= gTmPulseB && gTmPulseB <= cTM_PULSE_MAX )
			{
				gPulseOut++;	/* 外部パルス払い出し枚数更新 */
			}
			
			gTmPulseB = 0;	/* 外部パルスB接点入力タイマークリア */
			gTmPulseWait = cTM_PULSE_WAIT;		/* 外部パルス禁止時間設定 */
		}
	}
	else
	{
		gTmPulseA = 0;	/* 外部パルスA接点入力タイマークリア */
		gTmPulseB = 0;	/* 外部パルスB接点入力タイマークリア */
	}
	
	/* 硬貨払い出し機が待機中なら外部パルス枚数確認 */
	if( gHopperCtrl == 0 )
	{
		/* 払い出し後に外部パルス払い出し枚数なしなら外部パルス完了 */
		if( gPulseOut == 0 )
		{
			gfPulse = 0;	/* 外部パルス動作クリア */
		}
		
		/* 設定エラー,硬貨払い出し機関連エラーなしなら払い出しチェック */
		if( gfEepromTrbl == 0 && (gErrStatus & cERR_HOPPER) == 0 )
		{
			/* 外部パルス払い出し枚数があれば払い出し開始 */
			if( gPulseOut > 0 )
			{
				/* 1枚払い出し */
				gCoinOut = 1;
				gHopperCtrl = pHopperCtrl0;
				
				/* 通常モードなら外部パルス回数更新 */
				if( gfMode == 0 )
				{
					gPulseCounter++;	/* 外部パルストータル回数更新 */
					/* 9999超えなら10000減算 */
					if( gPulseCounter > 9999 )
					{
						gPulseCounter -= 10000;
					}
					gfErmPulse = 1;		/* 外部パルストータル回数書き込み要求 */
				}
				
				gPulseOut--;	/* 外部パルス払い出し枚数更新 */
				gfPulse = 1;	/* 外部パルス動作 */
			}
		}
		/* 設定エラー,硬貨払い出し機関連エラーありなら終了 */
		else
		{
			gPulseOut = 0;	/* 外部パルス払い出し枚数クリア */
		}
	}
}
