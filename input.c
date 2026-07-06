/************************************************************************
*	ファイル名	:	input.c												*
*---------------:-------------------------------------------------------*
*	機能		:	入力処理ソースファイル								*
************************************************************************/
#include "allinc.h"


/************************************************************************
*	関数名		:	mInput()											*
*---------------:-------------------------------------------------------*
*	機能		:	入力メイン処理										*
************************************************************************/
void mInput( void )
{
	/* 設定スイッチ処理 */
	pKeyIn(cSW2);	/* SW2スイッチ処理 */
	pKeyIn(cSW3);	/* SW3スイッチ処理 */
	pKeyIn(cSW4);	/* SW4スイッチ処理 */
	pKeyIn(cSW5);	/* SW5スイッチ処理 */
	
	/* 10ms毎に入力確認 */
	if( gfScanTimer == 1 )
	{
		gfScanTimer = 0;
		
		pPortIn(giALARM, 0x00);			/* 警報ブザー入力 */
		pPortIn(giCHANGE_SW, 0x01);		/* 両替スイッチ入力 */
		pPortIn(giSALE_SW1, 0x02);		/* 販売スイッチ1入力 */
		pPortIn(giSALE_SW2, 0x03);		/* 販売スイッチ2入力 */
		pPortIn(giRETURN_SW, 0x04);		/* 返却スイッチ入力 */
		pPortIn(giCOIN_100, 0x05);		/* 100円入金入力 */
		pPortIn(giCOIN_500, 0x06);		/* 500円入金入力 */
		pPortIn(giCOIN_ERR, 0x07);		/* 硬貨選別機エラー入力 */
		pPortIn(giCOIN_CON, 0x08);		/* 硬貨選別機コネクタ抜け入力 */
		
		goCOIN_500_FULL = 1;			/* 500円硬貨満タンセンサーチェック開始 */
		gTm500Chk = cTM_500_CHK;
		
		pPortIn(giHOPPER_NEND, 0x0a);	/* 硬貨払い出し機ニアエンドセンサー入力 */
		pPortIn(giPRIN_CTS, 0x0d);		/* プリンターCTS入力 */
		pPortIn(giITEM_ERR, 0x0e);		/* 商品送り出し機エラー入力 */
		
		/* 警報ブザー検知なら扉こじ開けエラー */
		if( gfALARM == 0 )
		{
			gfDoorOpen = 1;
		}
		else
		{
			gfDoorOpen = 0;
		}
		
		/* 500円硬貨満タン */
		if( gfCOIN_500_FULL == 1 )
		{
			gf500Full = 1;
		}
		else
		{
			gf500Full = 0;
		}
		
		/* 入金中で動作中ではない,紙幣識別機待機中か商品送り出しテスト,スイッチテストなら販売スイッチ有効 */
		if( (gMoneyIn > 0 && gfChange == 0 && gfSale == 0 && gfReturn == 0 && (gBillState1 & 0xe0) == 0) ||
			((gMode == cMD_ITEMOUT_TEST || gMode == cMD_SW_TEST) && gModeStep == cMD_STEP01) )
		{
			/* 入力スイッチ判定 */
			/* 前回両替スイッチ入力から変化があれば確認 */
			if( gfLastChangeSW == 1 )
			{
				/* 両替スイッチ入力があれば確定 */
				if( gfCHANGE_SW == 0 )
				{
					gfLastChangeSW = 0;
					gfChangeSW = 1;			/* 両替スイッチ入力確定 */
				}
			}
			else
			{
				/* 両替スイッチ入力なし */
				if( gfCHANGE_SW == 1 )
				{
					gfLastChangeSW = 1;		/* 前回両替スイッチ入力なし */
				}
			}
			
			/* 前回販売スイッチ1入力から変化があれば確認 */
			if( gfLastSaleSW1 == 1 )
			{
				/* 販売スイッチ1入力があれば確定 */
				if( gfSALE_SW1 == 0 )
				{
					gfLastSaleSW1 = 0;
					gfSaleSW1 = 1;		/* 販売スイッチ1入力確定 */
				}
			}
			else
			{
				/* 販売スイッチ1入力なし */
				if( gfSALE_SW1 == 1 )
				{
					gfLastSaleSW1 = 1;	/* 前回販売スイッチ1入力なし */
				}
			}
			
			/* 前回販売スイッチ2入力から変化があれば確認 */
			if( gfLastSaleSW2 == 1 )
			{
				/* 販売スイッチ2入力があれば確定 */
				if( gfSALE_SW2 == 0 )
				{
					gfLastSaleSW2 = 0;
					gfSaleSW2 = 1;		/* 販売スイッチ2入力確定 */
				}
			}
			else
			{
				/* 販売スイッチ2入力なし */
				if( gfSALE_SW2 == 1 )
				{
					gfLastSaleSW2 = 1;	/* 前回販売スイッチ2入力なし */
				}
			}
		}
		
		/* 入金中で動作中ではない,紙幣識別機待機中なら返却スイッチ有効 */
		if( gMoneyIn > 0 && gfChange == 0 && gfSale == 0 && gfReturn == 0 && (gBillState1 & 0xe0) == 0 )
		{
			/* 前回返却スイッチ入力から変化があれば確認 */
			if( gfLastReturnSW == 1 )
			{
				/* 返却スイッチ入力があれば確定 */
				if( gfRETURN_SW == 0 )
				{
					gfLastReturnSW = 0;
					gfReturnSW = 1;		/* 返却スイッチ入力確定 */
				}
			}
			else
			{
				/* 返却スイッチ入力なし */
				if( gfRETURN_SW == 1 )
				{
					gfLastReturnSW = 1;	/* 前回返却スイッチ入力なし */
				}
			}
		}
	}
	
	/* 500円硬貨満タンセンサーONから2ms経過で入力チェック */
	if( goCOIN_500_FULL == 1 && gTm500Chk == 0 )
	{
		pPortIn(giCOIN_500_FULL, 0x09);
		goCOIN_500_FULL = 0;
	}
	
	/* 商品売り切れを商品1,2交互で2ms毎に確認 */
	if( gTmItemChk == 0 )
	{
		gTmItemChk = cTM_ITEM_CHK;
		
		/* 商品送り出し機在庫検出センサー入力 */
		if( goITEM1_SEL == 0 )
		{
			pPortIn(giITEM_ON, 0x0b);
		}
		else if( goITEM2_SEL == 0 )
		{
			pPortIn(giITEM_ON, 0x0c);
		}
		
		/* 商品送り出し処理中でなければ商品送り出し機切り替え */
		if( gItemCtrl == 0 )
		{
			/* 商品送り出し機選択 */
			goITEM1_SEL = ~goITEM1_SEL;
			goITEM2_SEL = ~goITEM1_SEL;
		}
	}
}


/************************************************************************
*	関数名		:	pKeyIn()											*
*---------------:-------------------------------------------------------*
*	機能		:	キー処理											*
************************************************************************/
void pKeyIn( unsigned char mask )
{
	if( (gKeyFix & mask) > 0 )		/* 入力ON? */
	{
		if( (gKeyDisp & mask) > 0 )	/* 処理済ON? */
		{
			gKey &= ~mask;			/* 有効OFF */
		}
		else
		{
			gKey |= mask;			/* 有効ON */
			gKeyDisp |= mask;		/* 処理済ON */
		}
	}
	else
	{
		gKey &= ~mask;				/* 有効OFF */
		gKeyDisp &= ~mask;			/* 処理済OFF */
	}
}


/************************************************************************
*	関数名		:	pPortIn()											*
*---------------:-------------------------------------------------------*
*	機能		:	ポート入力処理										*
************************************************************************/
void pPortIn( unsigned char port, unsigned char no )
{
	unsigned char	data;
	unsigned short	data1;
	unsigned long	imask;
	
	imask = 1 << no;
	data1 = (gInputBuf & imask);		/* 前回値保持 */
	
	data = port;	/* 1回目入力 */
	if( data == port )	/* 2回目入力 */
	{
		if( data == port )	/* 3回目入力 */
		{
			if( data == 0 )	/* データ確定 */
			{
				data1 = 0;
			}
			else
			{
				data1 = imask;
			}
		}
	}
	
	/* 前回値と同じなら値確定 */
	if( data1 == (gInputBuf & imask) )
	{
		if( gInputChat[no] > 0 )		/* チャタリングカウントあり? */
		{
			gInputChat[no]--;			/* チャタリングカウント更新 */
			if( gInputChat[no] == 0 )
			{
				if( data1 == 0 )		/* 確定値更新 */
				{
					gInput &= ~imask;
				}
				else
				{
					gInput |= imask;
				}
			}
		}
	}
	else
	{
		/* 前回値更新 */
		if( data1 > 0 )
		{
			gInputBuf |= imask;
		}
		else
		{
			gInputBuf &= ~imask;
		}
		gInputChat[no] = cCHAT;		/* チャタリングカウント設定 */
	}
}
