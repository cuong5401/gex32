/************************************************************************
*	ファイル名	:	hopper.c											*
*---------------:-------------------------------------------------------*
*	機能		:	硬貨払い出し機処理ソースファイル					*
************************************************************************/
#include	"allinc.h"


/************************************************************************
*	関数名	:	mHopper()												*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し機メイン処理								*
************************************************************************/
void mHopper( void )
{
	/* 硬貨払い出し機の制御ポインタがある場合は実行 */
	if( gHopperCtrl != 0 )
	{
		gHopperCtrl();
	}
	else
	{
		/* 実払い出し枚数ありなら各カウンタ更新 */
		if( gCoinOutRam > 0 )
		{
			/* 両替動作払い出しなら両替回数更新 */
			if( gfChange == 1 )
			{
				gChangeCounter++;	/* 両替トータル回数更新 */
				/* 9999超えなら10000減算 */
				if( gChangeCounter > 9999 )
				{
					gChangeCounter -= 10000;
				}
				gfErmChange = 1;	/* 両替トータル回数書き込み要求 */
			}
			
			/* 払い出し枚数更新 */
			gCoin100OutCounter += gCoinOutRam;	/* 100円払い出しトータル枚数更新 */
			/* 9999超えなら10000減算 */
			if( gCoin100OutCounter > 9999 )
			{
				gCoin100OutCounter -= 10000;
			}
			gfErm100Out = 1;	/* 100円払い出しトータル枚数書き込み要求 */
			
			gCoinOutRam = 0;	/* 実払い出し枚数クリア */
		}
		
		gfChange = 0;			/* 両替動作クリア */
		
		pHopperStop();			/* 停止 */
		
		gCoinOut = 0;			/* 払い出し枚数クリア */
		gCoinOutRetry = 0;		/* 払い出しリトライ回数クリア */
		gCoinNendRetry = 0;		/* ニアエンドリトライ回数クリア */
		gTmHopper = 0;			/* 硬貨払い出し機タイマークリア */
		gTmHopperOut = 0;		/* 払い出しセンサータイマークリア */
		
		/* ニアエンドセンサーHigh(硬貨あり)なら100円硬貨切れ確定タイマー設定継続 */
		if( gfHOPPER_NEND == 1 )
		{
			gTmHopperNend = cTM_HOPPER_NEND;
			gf100Emp = 0;	/* 100円硬貨切れエラー解除 */
		}
		else
		{
			/* 100円硬貨切れ確定タイマー経過で100円切れエラー */
			if( gTmHopperNend == 0 )
			{
				gf100Emp = 1;
			}
		}
		
		/* 硬貨回収中は100円硬貨切れ,硬貨払い出し機エラー解除 */
		if( gfCoinCol == 1 )
		{
			gf100Emp = 0;		/* 100円硬貨切れエラー解除 */
			gfHopperTrbl = 0;	/* 硬貨払い出し機エラー解除 */
		}
		
/* A200_04<S> */
		/* 売上払い出し実行待ちなら払い出し確認 */
		if( gMode == cMD_SALE_OUT && gModeStep == cMD_STEP01 )
		{
			/* 1枚でも払い出しならEEPROM書き込み */
			if( gSaleOut != gSaleOutMem )
			{
				gSaleOut = gSaleOutMem;		/* 売上払い出し枚数更新 */
				gfErmSaleOut = 1;			/* 売上払い出し枚数書き込み要求 */
			}
		}
/* A200_04<E> */
	}
}


/************************************************************************
*	関数名	:	pHopperCtrl0()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し制御0										*
************************************************************************/
void pHopperCtrl0( void )
{
	/* 2枚目以降なら10ms or リトライ中なら300ms経過後に正転開始 */
	if( gTmHopper == 0 )
	{
		pHopperTurn();	/* 正転開始 */
		gTmHopper = cTM_HOPPER_T1;	/* 正転タイマー設定 */
		gHopperCtrl = pHopperCtrl1;
	}
}


/************************************************************************
*	関数名	:	pHopperCtrl1()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し制御1										*
************************************************************************/
void pHopperCtrl1( void )
{
	/* 3s以内に硬貨が払い出されないとリトライ */
	if( gTmHopper == 0 )
	{
		pHopperStop();	/* 停止 */
		gTmHopper = cTM_HOPPER_T2;	/* 待機タイマー設定 */
		gHopperCtrl = pHopperCtrl4;
	}
	else
	{
		/* 払い出しセンサーに反応があればセンサーチェック */
		if( gTmHopperOut > 0 )
		{
			gHopperCtrl = pHopperCtrl2;
		}
	}
}


/************************************************************************
*	関数名	:	pHopperCtrl2()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し制御2										*
************************************************************************/
void pHopperCtrl2( void )
{
/* gA01_02<S> */
	unsigned char	buf;			/* ホッパー劣化状態バッファ */
/* gA01_02<E> */

	/* 払い出しセンサーがLow(払い出し)なら時間チェック */
	if( giHOPPER_CNT == 0 )
	{
/* gA01_02<S> */
//		/* 遮光時間が10ms～70ms以内ならカウント */
//		if( cTM_HOPPER_T8 <= gTmHopperOut && gTmHopperOut <= cTM_HOPPER_T10 )
		/* 遮光時間が10ms～250ms以内ならカウント */
		if( cTM_HOPPER_T8 <= gTmHopperOut && gTmHopperOut <= cTM_HOPPER_ERR )
/* gA01_02<E> */
		{
/* A205_03<S> */
///* gA01_02<S> */
//			/* HPL*表示 */
//			if( gTmHopperOut >= cTM_HOPPER_HPL1 )
//			{
//				buf = gHopperMente;	/* 前回値を保存 */
//				
//				/* HPL1表示 */
//				if( gTmHopperOut < cTM_HOPPER_HPL2 )
//				{
//					gHopperMente = cHOPPER_HPL1;
//				}
//				/* HPL2表示 */
//				else if( gTmHopperOut < cTM_HOPPER_HPL3 )
//				{
//					gHopperMente = cHOPPER_HPL2;
//					gHopperSwitchCnt = 0;
//					gHopperSwitchCntMax = cTM_LED_HPL2;
//				}
//				/* HPL3表示 */
//				else
//				{
//					gHopperMente = cHOPPER_HPL3;
//					gHopperSwitchCnt = 0;
//					gHopperSwitchCntMax = cTM_LED_HPL3;
//				}
//				/* ホッパー劣化状態が変化していたらEEPROM書き込み */
//				if( gHopperMente != buf )
//				{
//					gfErmHopperMent = 1;	/* ホッパー劣化状態書き込み要求 */
//				}
//			}
///* gA01_02<E> */
			/* HPL*表示 */
			if( gTmHopperOut >= cTM_HOPPER_HPL1 )
			{
				/* HPL1表示 */
				if( gTmHopperOut < cTM_HOPPER_HPL2 )
				{
					buf = cHOPPER_HPL1;
				}
				/* HPL2表示 */
				else if( gTmHopperOut < cTM_HOPPER_HPL3 )
				{
					buf = cHOPPER_HPL2;
				}
				/* HPL3表示 */
				else
				{
					buf = cHOPPER_HPL3;
				}
				/* ホッパー劣化状態が悪化していたらEEPROM書き込み */
				if( gHopperMente < buf )
				{
					gHopperMente = buf;		/* ホッパー劣化状態更新 */
					gfErmHopperMent = 1;	/* ホッパー劣化状態書き込み要求 */
					
					/* ホッパー劣化状態に応じて青LEDの点滅周期をセット */
					/* HPL2 */
					if( gHopperMente == cHOPPER_HPL2 )
					{
						gHopperSwitchCnt = 0;
						gHopperSwitchCntMax = cTM_LED_HPL2;
					}
					/* HPL3 */
					else if( gHopperMente == cHOPPER_HPL3 )
					{
						gHopperSwitchCnt = 0;
						gHopperSwitchCntMax = cTM_LED_HPL3;
					}
				}
			}
/* A205_03<E> */
			
			gTmHopperOut = 0;	/* 払い出しセンサータイマークリア */
			pHopperBrake();		/* ブレーキ */
			gTmHopper = cTM_HOPPER_T6;	/* ブレーキタイマー設定 */
			gHopperCtrl = pHopperCtrl3;
		}
		else
		{
			gfHopperTrbl = 1;	/* 硬貨払い出し機エラー */
			gHopperCtrl = 0;
		}
	}
	else
	{
/* gA01_02<S> */
//		/* 払い出しセンサーがHigh(未放出)で70ms超えならエラー */
//		if( gTmHopperOut > cTM_HOPPER_T10 )
		/* 払い出しセンサーがHigh(未放出)で250ms超えならエラー */
		if( gTmHopperOut > cTM_HOPPER_ERR )
/* gA01_02<E> */
		{
			gfHopperTrbl = 1;	/* 硬貨払い出し機エラー */
			gHopperCtrl = 0;
		}
	}
}


/************************************************************************
*	関数名	:	pHopperCtrl3()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し制御3										*
************************************************************************/
void pHopperCtrl3( void )
{
	/* 30ms経過で払い出し枚数確認 */
	if( gTmHopper == 0 )
	{
		pHopperStop();	/* 停止 */
		
		/* 通常モードなら実払い出し枚数更新 */
		if( gfMode == 0 )
		{
			gCoinOutRam++;		/* 実払い出し枚数更新 */
		}
		/* 硬貨払い出しテスト,硬貨回収なら表示用払い出し枚数加算 */
/* A200_03<S> */
//		else if( gMode == cMD_COINOUT_TEST )
		else if( gMode == cMD_COINOUT_TEST || gMode == cMD_COIN_COL )
/* A200_03<E> */
		{
			/* 9999枚以上で表示クリア */
			gMoneyDisp++;
			if( gMoneyDisp > 9999 )
			{
				gMoneyDisp = 0;	/* 払い出し枚数クリア */
			}
			
			/* 表示枚数が1000枚単位なら停止 */
			if( (gMoneyDisp % 1000) == 0 )
			{
				gfCoinStop = 1;	/* 硬貨払い出し停止 */
			}
		}
/* A200_04<S> */
		/* 売上払い出しなら払い出し枚数減算 */
		else if( gMode == cMD_SALE_OUT )
		{
			gSaleOutMem--;
		}
/* A200_04<E> */
		
		/* 硬貨払い出し停止要求なしなら払い出し枚数更新 */
		if( gfCoinStop == 0 )
		{
			gCoinOut--;
		}
		/* 硬貨払い出し停止要求ありなら払い出し枚数クリア */
		else
		{
			gfCoinStop = 0;
			gCoinOut = 0;
		}
		
/* gA01_03<S> */
		/* ホッパー動作回数更新 */
		gHopperCounter++;
		/* 9999999超えなら10000000減算 */
		if( gHopperCounter > 9999999 )
		{
			gHopperCounter -= 10000000;
		}
		gfErmHopperCnt = 1;	/* ホッパー動作回数書き込み要求 */
/* gA01_03<E> */
		
		/* 更新後に残り枚数があれば払い出し継続 */
		if( gCoinOut > 0 )
		{
			gCoinOutRetry = 0;		/* 払い出しリトライ回数クリア */
			gTmHopper = cTM_HOPPER_WAIT;	/* IFリセット時間設定 */
			gHopperCtrl = pHopperCtrl0;
		}
		else
		{
			/* 停電検出ではない,通常動作中ならニアエンド確認 */
			if( gfStandby == 1 && gfMode == 0 )
			{
				/* 払い出し完了ならニアエンド確認 */
				gTmHopper = cTM_HOPPER_RE_WAIT;	/* 逆転時ニアエンド確認時間設定 */
				gHopperCtrl = pHopperCtrl6;
			}
			else
			{
				gHopperCtrl = 0;	/* 払い出し完了 */
			}
		}
	}
}


/************************************************************************
*	関数名	:	pHopperCtrl4()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し制御4										*
************************************************************************/
void pHopperCtrl4( void )
{
	/* 300ms経過後に逆転開始 */
	if( gTmHopper == 0 )
	{
		gCoinOutRetry++;	/* リトライ回数更新 */
		
		/* リトライ回数が2回超え(正転回数3回)ならエラー */
		if( gCoinOutRetry > 2 )
		{
			gfHopperTrbl = 1;	/* 硬貨払い出し機エラー */
			gHopperCtrl = 0;
		}
		else
		{
			pHopperReturn();	/* 逆転開始 */
			gTmHopper = cTM_HOPPER_T3;	/* 逆転タイマー設定 */
			gHopperCtrl = pHopperCtrl5;
		}
	}
}


/************************************************************************
*	関数名	:	pHopperCtrl5()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し制御5										*
************************************************************************/
void pHopperCtrl5( void )
{
	/* 1s経過後に待機 */
	if( gTmHopper == 0 )
	{
		pHopperStop();	/* 停止 */
		gTmHopper = cTM_HOPPER_T2;	/* 待機タイマー設定 */
		gHopperCtrl = pHopperCtrl0;
	}
}


/************************************************************************
*	関数名	:	pHopperCtrl6()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し制御6										*
************************************************************************/
void pHopperCtrl6( void )
{
	/* 500ms経過後にセンサー確認 */
	if( gTmHopper == 0 )
	{
		/* 払い出し後にニアエンドセンサーLow(硬貨なし)なら逆転 */
		if( gfHOPPER_NEND == 0 )
		{
			pHopperReturn();	/* 逆転開始 */
			gTmHopper = cTM_HOPPER_T5;	/* ニアエンドセンサー反応時逆転タイマー設定 */
			gHopperCtrl = pHopperCtrl7;
		}
		else
		{
			/* 払い出し完了 */
			gHopperCtrl = 0;
		}
	}
}


/************************************************************************
*	関数名	:	pHopperCtrl7()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し制御7										*
************************************************************************/
void pHopperCtrl7( void )
{
	/* 500ms経過後にブレーキ */
	if( gTmHopper == 0 )
	{
		pHopperBrake();		/* ブレーキ */
		gTmHopper = cTM_HOPPER_T6;	/* ブレーキタイマー設定 */
		gHopperCtrl = pHopperCtrl8;
	}
}


/************************************************************************
*	関数名	:	pHopperCtrl8()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し制御8										*
************************************************************************/
void pHopperCtrl8( void )
{
	/* 30ms経過後にニアエンドセンサーチェック */
	if( gTmHopper == 0 )
	{
		pHopperStop();		/* 停止 */
		
		gCoinNendRetry++;	/* リトライ回数更新 */
		
		/* リトライ回数が2回超え(逆転回数3回)ならエラー */
		if( gCoinNendRetry > 2 )
		{
			gf100Emp = 1;		/* 100円硬貨切れエラー */
			gTmHopperNend = 0;	/* 100円硬貨切れ確定タイマークリア */
			gHopperCtrl = 0;
		}
		else
		{
			/* 逆転後ならニアエンド再確認 */
			gTmHopper = cTM_HOPPER_RE_WAIT;	/* 逆転時ニアエンド確認時間設定 */
			gHopperCtrl = pHopperCtrl6;
		}
	}
}


/************************************************************************
*	関数名	:	pHopperTurn()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し機正転処理									*
************************************************************************/
void pHopperTurn( void )
{
	goHOPPER_TURN = 1;
	goHOPPER_RETURN = 0;
}


/************************************************************************
*	関数名	:	pHopperReturn()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し機逆転処理									*
************************************************************************/
void pHopperReturn( void )
{
	goHOPPER_TURN = 0;
	goHOPPER_RETURN = 1;
}


/************************************************************************
*	関数名	:	pHopperStop()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し機停止処理									*
************************************************************************/
void pHopperStop( void )
{
	goHOPPER_TURN = 0;
	goHOPPER_RETURN = 0;
}


/************************************************************************
*	関数名	:	pHopperBrake()											*
*-----------:-----------------------------------------------------------*
*	機能	:	硬貨払い出し機ブレーキ処理								*
************************************************************************/
void pHopperBrake( void )
{
	goHOPPER_TURN = 1;
	goHOPPER_RETURN = 1;
}
