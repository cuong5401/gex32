/************************************************************************
*	ファイル名	:	item.c												*
*---------------:-------------------------------------------------------*
*	機能		:	商品送り出し機処理ソースファイル					*
************************************************************************/
#include "allinc.h"


/************************************************************************
*	関数名		:	mItem()												*
*---------------:-------------------------------------------------------*
*	機能		:	商品送り出し機メイン処理							*
************************************************************************/
void mItem( void )
{
	/* 商品送り出し機の制御ポインタがある場合は実行 */
	if( gItemCtrl != 0 )
	{
		gItemCtrl();
		pItemTimeOut();
	}
	else
	{
		/* 商品1,2売り切れでエラー */
		if( gfITEM1_ON == 1 || gfITEM2_ON == 1 )
		{
			gfItemEmp = 1;
		}
		else
		{
			gfItemEmp = 0;
		}
		
		gItemErrNo = 0;		/* 商品送り出し機エラー処理番号クリア */
	}
}


/************************************************************************
*	関数名	:	pItemCtrl0()											*
*-----------:-----------------------------------------------------------*
*	機能	:	商品送り出し制御0										*
************************************************************************/
void pItemCtrl0( void )
{
	goITEM_OUT = 1;				/* 商品送り出し開始 */
	gTmItem = cTM_ITEM_OUT;		/* 送り出し時間設定 */
	
	/* 在庫検出センサーの値保存 */
	if( goITEM1_SEL == 0 )
	{
		gItemOnMem = gfITEM1_ON;
	}
	else if( goITEM2_SEL == 0 )
	{
		gItemOnMem = gfITEM2_ON;
	}
	
	gItemCtrl = pItemCtrl1;
}


/************************************************************************
*	関数名	:	pItemCtrl1()											*
*-----------:-----------------------------------------------------------*
*	機能	:	商品送り出し制御1										*
************************************************************************/
void pItemCtrl1( void )
{
	/* 在庫検出センサーが変化したなら搬出板移動時間設定 */
	if( (goITEM1_SEL == 0 && gfITEM1_ON != gItemOnMem) ||
		(goITEM2_SEL == 0 && gfITEM2_ON != gItemOnMem) )
	{
		/* 在庫検出センサーの値保存 */
		if( goITEM1_SEL == 0 )
		{
			gItemOnMem = gfITEM1_ON;
		}
		else if( goITEM2_SEL == 0 )
		{
			gItemOnMem = gfITEM2_ON;
		}
		
		gTmItemBoard = cTM_ITEM_BOARD;	/* 搬出板移動時間設定 */
		gItemCtrl = pItemCtrl2;
	}
}


/************************************************************************
*	関数名	:	pItemCtrl2()											*
*-----------:-----------------------------------------------------------*
*	機能	:	商品送り出し制御2										*
************************************************************************/
void pItemCtrl2( void )
{
	/* 在庫検出センサーが変化したなら再度搬出板移動時間設定 */
	if( (goITEM1_SEL == 0 && gfITEM1_ON != gItemOnMem) ||
		(goITEM2_SEL == 0 && gfITEM2_ON != gItemOnMem) )
	{
		/* 在庫検出センサーの値保存 */
		if( goITEM1_SEL == 0 )
		{
			gItemOnMem = gfITEM1_ON;
		}
		else if( goITEM2_SEL == 0 )
		{
			gItemOnMem = gfITEM2_ON;
		}
		
		gTmItemBoard = cTM_ITEM_BOARD;	/* 搬出板移動時間設定 */
	}
	else
	{
		/* 250ms経過後に搬出板停止 */
		if( gTmItemBoard == 0 )
		{
			goITEM_OUT = 0;		/* 商品送り出し停止 */
			gTmItem = 0;		/* 送り出し時間クリア */
			
			/* 通常モードなら販売個数更新 */
			if( gfMode == 0 )
			{
				if( goITEM1_SEL == 0 )
				{
					gItem1OutCounter++;		/* 商品1販売トータル個数更新 */
					/* 9999超えなら10000減算 */
					if( gItem1OutCounter > 9999 )
					{
						gItem1OutCounter -= 10000;
					}
					gfErmItem1Out = 1;		/* 商品1販売トータル個数書き込み要求 */
				}
				else if( goITEM2_SEL == 0 )
				{
					gItem2OutCounter++;		/* 商品2販売トータル個数更新 */
					/* 9999超えなら10000減算 */
					if( gItem2OutCounter > 9999 )
					{
						gItem2OutCounter -= 10000;
					}
					gfErmItem2Out = 1;		/* 商品2販売トータル個数書き込み要求 */
				}
			}
			
			/* 商品送り出し個数残ありなら継続 */
			gItemOut--;
			if( gItemOut > 0 )
			{
				/* 2個目が売り切れだった場合はエラー */
				if( (goITEM1_SEL == 0 && gfITEM1_ON == 1) ||
					(goITEM2_SEL == 0 && gfITEM2_ON == 1) )
				{
/* A200_02<S> */
					/* エラー表示あり(前バージョン同様) */
					if( gErrDisp == 1 )
					{
/* A200_02<E> */
					gItemOut = 0;						/* 商品送り出し個数クリア */
					gfItemTrbl = 1;						/* 商品送り出し機エラー */
					gTmItemErrDisp = cTM_ITEM_ERR_DISP;	/* 商品送り出し機エラー表示タイマー設定 */
					
					gfSaleCmp = 1;						/* 販売動作完了 */
					gfSale = 0;							/* 販売動作クリア */
					gItemCtrl = 0;
/* A200_02<S> */
					}
					/* エラー表示なし(仕様追加分) */
					else if( gErrDisp == 0 )
					{
						gItemOut = 0;					/* 商品送り出し個数クリア */
						gfItemTrbl = 1;					/* 商品送り出し機エラー */
						
						gTmErrDisp = cTM_ERR_DISP;		/* エラー表示タイマー設定 */
						gErrorMem = cERR_ITEM_TRBL;		/* エラー番号記憶値更新 */
						
						gfSaleCmp = 1;					/* 販売動作完了 */
						gfSale = 0;						/* 販売動作クリア */
						gItemCtrl = 0;
					}
/* A200_02<E> */
				}
				else
				{
					/* 商品送り出し継続 */
					gItemCtrl = pItemCtrl0;
				}
			}
			else
			{
				/* 商品送り出し完了 */
				/* 通常モードなら販売回数更新 */
				if( gfMode == 0 )
				{
					/* 入金金額更新 */
					if( goITEM1_SEL == 0 )
					{
						gMoneyIn -= gPrice1;
						
						gSale1Counter++;	/* 商品1販売トータル回数更新 */
						/* 9999超えなら10000減算 */
						if( gSale1Counter > 9999 )
						{
							gSale1Counter -= 10000;
						}
						gfErmSale1 = 1;		/* 商品1販売トータル回数書き込み要求 */
/* A200_04<S> */
						gSaleOut += gPrice1;	/* 売上払い出し枚数更新 */
						/* 9999超えなら10000減算 */
						if( gSaleOut > 9999 )
						{
							gSaleOut -= 10000;
						}
						gfErmSaleOut = 1;		/* 売上払い出し枚数書き込み要求 */
/* A200_04<E> */
					}
					else if( goITEM2_SEL == 0 )
					{
						gMoneyIn -= gPrice2;
						
						gSale2Counter++;	/* 商品2販売トータル回数更新 */
						/* 9999超えなら10000減算 */
						if( gSale2Counter > 9999 )
						{
							gSale2Counter -= 10000;
						}
						gfErmSale2 = 1;		/* 商品2販売トータル回数書き込み要求 */
/* A200_04<S> */
						gSaleOut += gPrice2;	/* 売上払い出し枚数更新 */
						/* 9999超えなら10000減算 */
						if( gSaleOut > 9999 )
						{
							gSaleOut -= 10000;
						}
						gfErmSaleOut = 1;		/* 売上払い出し枚数書き込み要求 */
/* A200_04<E> */
					}
				}
				
				gfSaleCmp = 1;		/* 販売動作完了 */
				gfSale = 0;			/* 販売動作クリア */
				gItemCtrl = 0;
			}
		}
	}
}


/************************************************************************
*	関数名	:	pItemTimeOut()											*
*-----------:-----------------------------------------------------------*
*	機能	:	商品送り出しタイムアウト処理							*
************************************************************************/
void pItemTimeOut( void )
{
	unsigned char	err;
	err = 0;
	
	/* 商品送り出し中なら処理 */
	if( goITEM_OUT == 1 )
	{
		/* 2s経過ならエラー */
		if( gTmItem == 0 )
		{
			err = 1;	/* エラー確定 */
		}
		
		/* 商品送り出し機エラー入力ありなら処理 */
		if( gfITEM_ERR == 1 )
		{
			switch( gItemErrNo )
			{
				case 0:
					gTmItemErr = cTM_ITEM_ERR_WAIT;	/* 商品送り出し機エラー待機時間設定 */
					gItemErrNo = 1;					/* 商品送り出し機エラー処理番号更新 */
					break;
				
				case 1:
					/* 待機時間経過ならエラー計測 */
					if( gTmItemErr == 0 )
					{
						gTmItemErr = cTM_ITEM_ERR;	/* 商品送り出し機エラー確定時間設定 */
						gItemErrNo = 2;				/* 商品送り出し機エラー処理番号更新 */
					}
					break;
				
				case 2:
					/* 確定時間経過ならエラー */
					if( gTmItemErr == 0 )
					{
						err = 1;			/* エラー確定 */
						gItemErrNo = 0;		/* 商品送り出し機エラー処理番号クリア */
					}
					break;
			}
		}
		
		/* エラー確定なら処理 */
		if( err == 1 )
		{
/* A200_02<S> */
			/* エラー表示あり(前バージョン同様) */
			if( gErrDisp == 1 )
			{
/* A200_02<E> */
			goITEM_OUT = 0;				/* 商品送り出し停止 */
			
			gTmItem = 0;				/* 送り出し時間クリア */
			gItemErrNo = 0;				/* 商品送り出し機エラー処理番号クリア */
			
			gItemOut = 0;						/* 商品送り出し個数クリア */
			gfItemTrbl = 1;						/* 商品送り出し機エラー */
			gTmItemErrDisp = cTM_ITEM_ERR_DISP;	/* 商品送り出し機エラー表示タイマー設定 */
			
			gfSaleCmp = 1;						/* 販売動作完了 */
			gfSale = 0;							/* 販売動作クリア */
			gItemCtrl = 0;
/* A200_02<S> */
			}
			/* エラー表示なし(仕様追加分) */
			else if( gErrDisp == 0 )
			{
				goITEM_OUT = 0;				/* 商品送り出し停止 */
				
				gTmItem = 0;				/* 送り出し時間クリア */
				gItemErrNo = 0;				/* 商品送り出し機エラー処理番号クリア */
				
				gItemOut = 0;				/* 商品送り出し個数クリア */
				gfItemTrbl = 1;				/* 商品送り出し機エラー */
				
				gTmErrDisp = cTM_ERR_DISP;	/* エラー表示タイマー設定 */
				gErrorMem = cERR_ITEM_TRBL;	/* エラー番号記憶値更新 */
				
				gfSaleCmp = 1;				/* 販売動作完了 */
				gfSale = 0;					/* 販売動作クリア */
				gItemCtrl = 0;
			}
/* A200_02<E> */
		}
	}
}
