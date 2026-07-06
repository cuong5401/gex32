/************************************************************************
*	ファイル名	:	mode.c												*
*---------------:-------------------------------------------------------*
*	機能		:	動作処理ソースファイル								*
************************************************************************/
#include "allinc.h"


/************************************************************************
*	関数名		:	mMode()												*
*---------------:-------------------------------------------------------*
*	機能		:	動作メイン処理										*
************************************************************************/
void mMode( void )
{
	if( gfMode == 0 )
	{
		/* 通常モード処理 */
		pMdNormal();	/* 通常動作処理 */
	}
	else
	{
		/* メンテナンスモード処理 */
		switch( gMode )
		{
			case cMD_CLOCK_SET:		pMdClockSet();		break;	/* 時計設定 */
			case cMD_UNITNO_SET:	pMdUnitNoSet();		break;	/* 機械№設定 */
			case cMD_ITEMPRC_SET:	pMdItemPrcSet();	break;	/* 販売金額設定 */
			case cMD_ITEMCNT_SET:	pMdItemCntSet();	break;	/* 販売個数設定 */
			case cMD_MONEYRTN_SET:	pMdMoneyRtnSet();	break;	/* 残金返却設定 */
			case cMD_MONEY_TEST:	pMdMoneyTest();		break;	/* 入金テスト */
			case cMD_COINOUT_TEST:	pMdCoinOutTest();	break;	/* 硬貨払い出しテスト */
			case cMD_ITEMOUT_TEST:	pMdItemOutTest();	break;	/* 商品送り出しテスト */
			case cMD_CHANGE_CHK:	pMdChangeChk();		break;	/* 両替回数 */
			case cMD_SALE_CHK:		pMdSaleChk();		break;	/* 販売回数 */
			case cMD_ITEMOUT_CHK:	pMdItemOutChk();	break;	/* 販売個数 */
			case cMD_RETURN_CHK:	pMdReturnChk();		break;	/* つり銭返却回数 */
			case cMD_MONEY_CHK:		pMdMoneyChk();		break;	/* 入金枚数 */
			case cMD_COINOUT_CHK:	pMdCoinOutChk();	break;	/* 硬貨払い出し枚数 */
			case cMD_PULSE_CHK:		pMdPulseChk();		break;	/* 外部パルス入力回数 */
			case cMD_ERR_DISP_SET:	pMdErrDispSet();	break;	/* エラー表示設定 */	/* A200_02 */
			case cMD_COIN_COL:		pMdCoinCol();		break;	/* 硬貨回収 */	/* A200_03 */
			case cMD_SALE_OUT:		pMdSaleOut();		break;	/* 売上払い出し */	/* A200_04 */
			case cMD_PRIN_SET:		pMdPrinSet();		break;	/* プリンター設定 */	/* A202_02 */
/* gA01_02<S> */
			case cMD_HOPPER_MENT:	pMdHopperMent();	break;	/* ホッパーメンテナンス */
			case cMD_HOPPER_CHK:	pMdHopperChk();		break;	/* ホッパー動作回数 */
/* gA01_02<E> */
			
			case cMD_LED_TEST:		pMdLedTest();		break;	/* LEDテスト */
			case cMD_SW_TEST:		pMdSwTest();		break;	/* スイッチテスト */
			case cMD_PRIN_TEST:		pMdPrinTest();		break;	/* プリンター通信テスト */
			case cMD_PC_TEST:		pMdPcTest();		break;	/* 外部通信テスト */
			case cMD_EEPROM_TEST:	pMdEepromTest();	break;	/* EEPROMテスト */
			default:									break;
		}
	}
}


/************************************************************************
*	関数名		:	pMdNormal()											*
*---------------:-------------------------------------------------------*
*	機能		:	通常動作処理										*
************************************************************************/
void pMdNormal( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:	/* 待機 */
			/* 設定エラー,時計エラーなし,入金中ではないならスイッチ確認 */
			if( gfEepromTrbl == 0 && gfRtcTrbl == 0 && gMoneyIn == 0 )
			{
				/* SW2スイッチで商品送り出しエラー確認 */
				if( gfKeySW2 == 1 )
				{
/* A200_02<S> */
					/* エラー表示あり(前バージョン同様) */
					if( gErrDisp == 1 )
					{
/* A200_02<E> */
					/* 商品送り出しエラーがある場合はエラー表示 */
					if( gfItemTrbl == 1 )
					{
/* A201_02<S> */
						/* エラー表示で停止中ならカウンター表示 */
						if( gActSts == 0 )
						{
							gTmMode = cTM_CNT_TITLE;	/* 項目表示時間設定 */
							gModeStep = cMD_STEP05;
						}
						/* 商品送り出し機エラー表示中ではないならエラー表示 */
						else
						{
/* A201_02<E> */
						gTmItemErrDisp = cTM_ITEM_ERR_DISP;	/* 商品送り出し機エラー表示タイマー設定 */
/* A201_02<S> */
						}
/* A201_02<E> */
					}
/* A201_02<S> */
					/* 商品送り出しエラーがない場合はカウンター表示 */
					else
					{
						gTmMode = cTM_CNT_TITLE;	/* 項目表示時間設定 */
						gModeStep = cMD_STEP05;
					}
/* A201_02<E> */
/* A200_02<S> */
					}
					/* エラー表示なし(仕様追加分) */
					else if( gErrDisp == 0 )
					{
						/* エラーがある場合は表示(商品売り切れ以外) */
						if( gfItemTrbl == 1 || (gErrStatus & ~cERR_ITEM) > 0 )
						{
/* A201_02<S> */
							/* エラー表示で停止中ならカウンター表示 */
							if( gActSts == 0 )
							{
								gTmMode = cTM_CNT_TITLE;	/* 項目表示時間設定 */
								gModeStep = cMD_STEP05;
							}
							/* エラー表示中ではないならエラー表示 */
							else
							{
/* A201_02<E> */
							gTmErrDisp = cTM_ERR_DISP;	/* エラー表示タイマー設定 */
							
							/* エラーが商品売り切れあり,商品送り出し機エラーのみなら商品送り出し機エラー表示(商品売り切れのエラー表示をしない) */
							if( gErrStatus == cERR_ITEM )
							{
								gErrorMem = cERR_ITEM_TRBL;	/* エラー番号記憶値更新 */
							}
/* A201_02<S> */
							}
/* A201_02<E> */
						}
/* A201_02<S> */
						/* エラーがない場合はカウンター表示 */
						else
						{
							gTmMode = cTM_CNT_TITLE;	/* 項目表示時間設定 */
							gModeStep = cMD_STEP05;
						}
/* A201_02<E> */
					}
/* A200_02<E> */
				}
				/* SW3スイッチで枚数確認印字 */
				else if( gfKeySW3 == 1 )
				{
					/* 出荷状態ではないなら印字可能 */
					if( gSetClear == 1 )
					{
						/* CTSがLow(接続状態)でプリンター通信待機中なら印字開始 */
						if( gfPRIN_CTS == 0 && gPrinterCtrl == 0 )
						{
							gModeStep = cMD_STEP04;
							pRtcRead(&gClockNow);			/* RTC読み込み */
							
							/* 期間カウンター値算出 */
							/* トータルが9999を超えている場合は10000を加算してから算出 */
							/* 期間が999を超えている場合は1000の位削除 */
							/* 両替期間回数 */
							if( gChangeCounter < gChangePrevCounter )
							{
								gChangeKikanCounter = 10000 + gChangeCounter - gChangePrevCounter;
							}
							else
							{
								gChangeKikanCounter = gChangeCounter - gChangePrevCounter;
							}
							
							if( gChangeKikanCounter > 1000 )
							{
								gChangeKikanCounter %= 1000;
							}
							
							/* 商品1販売期間回数 */
							if( gSale1Counter < gSale1PrevCounter )
							{
								gSale1KikanCounter = 10000 + gSale1Counter - gSale1PrevCounter;
							}
							else
							{
								gSale1KikanCounter = gSale1Counter - gSale1PrevCounter;
							}
							
							if( gSale1KikanCounter > 1000 )
							{
								gSale1KikanCounter %= 1000;
							}
							
							/* 商品2販売期間回数 */
							if( gSale2Counter < gSale2PrevCounter )
							{
								gSale2KikanCounter = 10000 + gSale2Counter - gSale2PrevCounter;
							}
							else
							{
								gSale2KikanCounter = gSale2Counter - gSale2PrevCounter;
							}
							
							if( gSale2KikanCounter > 1000 )
							{
								gSale2KikanCounter %= 1000;
							}
							
							/* 商品1販売期間個数 */
							if( gItem1OutCounter < gItem1OutPrevCounter )
							{
								gItem1OutKikanCounter = 10000 + gItem1OutCounter - gItem1OutPrevCounter;
							}
							else
							{
								gItem1OutKikanCounter = gItem1OutCounter - gItem1OutPrevCounter;
							}
							
							if( gItem1OutKikanCounter > 1000 )
							{
								gItem1OutKikanCounter %= 1000;
							}
							
							/* 商品2販売期間個数 */
							if( gItem2OutCounter < gItem2OutPrevCounter )
							{
								gItem2OutKikanCounter = 10000 + gItem2OutCounter - gItem2OutPrevCounter;
							}
							else
							{
								gItem2OutKikanCounter = gItem2OutCounter - gItem2OutPrevCounter;
							}
							
							if( gItem2OutKikanCounter > 1000 )
							{
								gItem2OutKikanCounter %= 1000;
							}
							
							/* つり銭返却期間回数 */
							if( gReturnCounter < gReturnPrevCounter )
							{
								gReturnKikanCounter = 10000 + gReturnCounter - gReturnPrevCounter;
							}
							else
							{
								gReturnKikanCounter = gReturnCounter - gReturnPrevCounter;
							}
							
							if( gReturnKikanCounter > 1000 )
							{
								gReturnKikanCounter %= 1000;
							}
							
							/* 100円入金期間枚数 */
							if( gCoin100Counter < gCoin100PrevCounter )
							{
								gCoin100KikanCounter = 10000 + gCoin100Counter - gCoin100PrevCounter;
							}
							else
							{
								gCoin100KikanCounter = gCoin100Counter - gCoin100PrevCounter;
							}
							
							if( gCoin100KikanCounter > 1000 )
							{
								gCoin100KikanCounter %= 1000;
							}
							
							/* 500円入金期間枚数 */
							if( gCoin500Counter < gCoin500PrevCounter )
							{
								gCoin500KikanCounter = 10000 + gCoin500Counter - gCoin500PrevCounter;
							}
							else
							{
								gCoin500KikanCounter = gCoin500Counter - gCoin500PrevCounter;
							}
							
							if( gCoin500KikanCounter > 1000 )
							{
								gCoin500KikanCounter %= 1000;
							}
							
							/* 1000円入金期間枚数 */
							if( gBill1000Counter < gBill1000PrevCounter )
							{
								gBill1000KikanCounter = 10000 + gBill1000Counter - gBill1000PrevCounter;
							}
							else
							{
								gBill1000KikanCounter = gBill1000Counter - gBill1000PrevCounter;
							}
							
							if( gBill1000KikanCounter > 1000 )
							{
								gBill1000KikanCounter %= 1000;
							}
							
							/* 100円払い出し期間枚数 */
							if( gCoin100OutCounter < gCoin100OutPrevCounter )
							{
								gCoin100OutKikanCounter = 10000 + gCoin100OutCounter - gCoin100OutPrevCounter;
							}
							else
							{
								gCoin100OutKikanCounter = gCoin100OutCounter - gCoin100OutPrevCounter;
							}
							
							if( gCoin100OutKikanCounter > 1000 )
							{
								gCoin100OutKikanCounter %= 1000;
							}
							
							/* 外部パルス期間回数 */
							if( gPulseCounter < gPulsePrevCounter )
							{
								gPulseKikanCounter = 10000 + gPulseCounter - gPulsePrevCounter;
							}
							else
							{
								gPulseKikanCounter = gPulseCounter - gPulsePrevCounter;
							}
							
							if( gPulseKikanCounter > 1000 )
							{
								gPulseKikanCounter %= 1000;
							}
							
							gPrinterCtrl = pPrinterCtrl0;	/* 印字開始 */
						}
					}
				}
				/* SW4スイッチ長押しで更新 */
				else if( gfKeySW4 == 1 )
				{
					gModeStep = cMD_STEP01;
					gTmMode = cTM_UPDATE;		/* 更新移行時間設定 */
				}
			}
			break;
		
		case cMD_STEP01:	/* 更新待ち */
			/* SW4スイッチ解放で戻る */
			if( gfDKeySW4 == 0 )
			{
				gModeStep = cMD_STEP00;
			}
			else
			{
				/* 更新移行時間経過で更新 */
				if( gTmMode == 0 )
				{
					gModeStep = cMD_STEP02;
					gDataWork[0] = 0;	/* 結果表示用クリア */
					
					/* 出荷状態なら解除,EEPROM書き込み */
					if( gSetClear == 0 )
					{
						gSetClear = 1;	/* 出荷状態解除 */
						gfErmCl = 1;	/* 出荷状態書き込み要求 */
					}
					
					/* 両替回数 */
					if( gChangePrevCounter != gChangeCounter )			/* 変化あり? */
					{
						gChangePrevCounter = gChangeCounter;			/* 前回回数更新 */
						gChangeKikanCounter = 0;						/* 期間回数クリア */
						gfErmUpChange = 1;								/* 更新時両替回数書き込み要求 */
					}
					
					/* 商品1販売回数 */
					if( gSale1PrevCounter != gSale1Counter )	/* 変化あり? */
					{
						gSale1PrevCounter = gSale1Counter;		/* 前回回数更新 */
						gSale1KikanCounter = 0;					/* 期間回数クリア */
						gfErmUpSale1 = 1;						/* 更新時商品1販売回数書き込み要求 */
					}
					
					/* 商品2販売回数 */
					if( gSale2PrevCounter != gSale2Counter )	/* 変化あり? */
					{
						gSale2PrevCounter = gSale2Counter;		/* 前回回数更新 */
						gSale2KikanCounter = 0;					/* 期間回数クリア */
						gfErmUpSale2 = 1;						/* 更新時商品2販売回数書き込み要求 */
					}
					
					/* 商品1販売個数 */
					if( gItem1OutPrevCounter != gItem1OutCounter )	/* 変化あり? */
					{
						gItem1OutPrevCounter = gItem1OutCounter;	/* 前回回数更新 */
						gItem1OutKikanCounter = 0;					/* 期間回数クリア */
						gfErmUpItem1Out = 1;						/* 更新時商品1販売回数書き込み要求 */
					}
					
					/* 商品2販売個数 */
					if( gItem2OutPrevCounter != gItem2OutCounter )	/* 変化あり? */
					{
						gItem2OutPrevCounter = gItem2OutCounter;	/* 前回回数更新 */
						gItem2OutKikanCounter = 0;					/* 期間回数クリア */
						gfErmUpItem2Out = 1;						/* 更新時商品2販売回数書き込み要求 */
					}
					
					/* つり銭返却回数 */
					if( gReturnPrevCounter != gReturnCounter )		/* 変化あり? */
					{
						gReturnPrevCounter = gReturnCounter;		/* 前回回数更新 */
						gReturnKikanCounter = 0;					/* 期間回数クリア */
						gfErmUpReturn = 1;							/* 更新時つり銭返却回数書き込み要求 */
					}
					
					/* 100円入金枚数 */
					if( gCoin100PrevCounter != gCoin100Counter )	/* 変化あり? */
					{
						gCoin100PrevCounter = gCoin100Counter;		/* 前回枚数更新 */
						gCoin100KikanCounter = 0;					/* 期間枚数クリア */
						gfErmUp100In = 1;							/* 更新時100円入金枚数書き込み要求 */
					}
					
					/* 500円入金枚数 */
					if( gCoin500PrevCounter != gCoin500Counter )	/* 変化あり? */
					{
						gCoin500PrevCounter = gCoin500Counter;		/* 前回枚数更新 */
						gCoin500KikanCounter = 0;					/* 期間枚数クリア */
						gfErmUp500In = 1;							/* 更新時500円入金枚数書き込み要求 */
					}
					
					/* 1000円入金枚数 */
					if( gBill1000PrevCounter != gBill1000Counter )	/* 変化あり? */
					{
						gBill1000PrevCounter = gBill1000Counter;	/* 前回枚数更新 */
						gBill1000KikanCounter = 0;					/* 期間枚数クリア */
						gfErmUp1000In = 1;							/* 更新時1000円入金枚数書き込み要求 */
					}
					
					/* 100円払い出し枚数 */
					if( gCoin100OutPrevCounter != gCoin100OutCounter )	/* 変化あり? */
					{
						gCoin100OutPrevCounter = gCoin100OutCounter;	/* 前回枚数更新 */
						gCoin100OutKikanCounter = 0;					/* 期間枚数クリア */
						gfErmUp100Out = 1;								/* 更新時100円払い出し枚数書き込み要求 */
					}
					
					/* 外部パルス回数 */
					if( gPulsePrevCounter != gPulseCounter )	/* 変化あり? */
					{
						gPulsePrevCounter = gPulseCounter;		/* 前回回数更新 */
						gPulseKikanCounter = 0;					/* 期間回数クリア */
						gfErmUpPulse = 1;						/* 更新時外部パルス回数書き込み要求 */
					}
					
					/* 更新時刻 */
					pRtcRead(&gClockNow);	/* RTC読み込み */
					if( gClockNow.Year != gClockUpdate.Year ||		/* 変化あり? */
						gClockNow.Month != gClockUpdate.Month ||
						gClockNow.Day != gClockUpdate.Day ||
						gClockNow.Hour != gClockUpdate.Hour ||
						gClockNow.Minits != gClockUpdate.Minits )
					{
						gClockUpdate = gClockNow;	/* 時刻更新 */
						gfErmUpClock = 1;			/* 更新時刻書き込み要求 */
					}
				}
			}
			break;
		
		case cMD_STEP02:	/* 書き込み完了待ち */
			/* EEPROM書き込み完了で結果チェック */
/* A200_02,A200_04<S> */
//			if( gEepromCtrl == 0 && gEepromWriteReq == 0 && gEepromReqNo == cNO_IDLE )
			if( gEepromCtrl == 0 && gEepromWriteReq == 0 && gEepromWriteReq2 == 0 && gEepromReqNo == cNO_IDLE )
/* A200_02,A200_04<E> */
			{
				/* EEPROM書き込み失敗,RTC読み込み失敗なら失敗表示 */
				if( gfEepromTrbl == 1 || gfRtcTrbl == 1 )
				{
					gDataWork[0] = 1;
				}
				
				gModeStep = cMD_STEP03;
				gTmMode = cTM_RESULT;		/* 結果表示時間設定 */
			}
			break;
		
		case cMD_STEP03:	/* 結果表示 */
			/* SW2スイッチか結果表示時間経過で戻る */
			if( gfKeySW2 == 1 || gTmMode == 0 )
			{
				gModeStep = cMD_STEP00;
			}
			break;
		
		case cMD_STEP04:	/* 印字 */
			/* プリンター通信完了ならエラーチェック */
			if( gPrinterCtrl == 0 )
			{
				/* 受信エラー,タイムアウトエラー,RTC読み込み失敗なら失敗表示 */
				if( gPrinCom.Error != 0 || gfRtcTrbl == 1 )
				{
					gDataWork[0] = 1;
				}
				
				gModeStep = cMD_STEP03;
				gTmMode = cTM_RESULT;		/* 結果表示時間設定 */
			}
			break;
		
/* A201_02<S> */
		case cMD_STEP05:	/* 100円払い出し期間枚数項目表示 */
			/* 項目表示時間経過で枚数表示 */
			if( gTmMode == 0 )
			{
				/* 100円払い出し期間枚数 */
				if( gCoin100OutCounter < gCoin100OutPrevCounter )
				{
					gCoin100OutKikanCounter = 10000 + gCoin100OutCounter - gCoin100OutPrevCounter;
				}
				else
				{
					gCoin100OutKikanCounter = gCoin100OutCounter - gCoin100OutPrevCounter;
				}
				
				if( gCoin100OutKikanCounter > 1000 )
				{
					gCoin100OutKikanCounter %= 1000;
				}
				
				gTmMode = cTM_IDLE_RE;		/* 待機状態復帰時間設定 */
				gModeStep = cMD_STEP06;
			}
			else
			{
				/* SW2スイッチで次項目 */
				if( gfKeySW2 == 1 )
				{
					gTmMode = cTM_CNT_TITLE;	/* 項目表示時間設定 */
					gModeStep = cMD_STEP07;
				}
			}
			break;
		
		case cMD_STEP06:	/* 100円払い出し期間枚数表示 */
			/* 待機状態復帰時間経過で戻る */
			if( gTmMode == 0 )
			{
				gModeStep = cMD_STEP00;
			}
			else
			{
				/* SW2スイッチで次項目 */
				if( gfKeySW2 == 1 )
				{
					gTmMode = cTM_CNT_TITLE;	/* 項目表示時間設定 */
					gModeStep = cMD_STEP07;
				}
			}
			break;
		
		case cMD_STEP07:	/* 1000円入金期間枚数項目表示 */
			/* 項目表示時間経過で枚数表示 */
			if( gTmMode == 0 )
			{
				/* 1000円入金期間枚数 */
				if( gBill1000Counter < gBill1000PrevCounter )
				{
					gBill1000KikanCounter = 10000 + gBill1000Counter - gBill1000PrevCounter;
				}
				else
				{
					gBill1000KikanCounter = gBill1000Counter - gBill1000PrevCounter;
				}
				
				if( gBill1000KikanCounter > 1000 )
				{
					gBill1000KikanCounter %= 1000;
				}
				
				gTmMode = cTM_IDLE_RE;		/* 待機状態復帰時間設定 */
				gModeStep = cMD_STEP08;
			}
			else
			{
				/* SW2スイッチで次項目 */
				if( gfKeySW2 == 1 )
				{
					gTmMode = cTM_CNT_TITLE;	/* 項目表示時間設定 */
					gModeStep = cMD_STEP09;
				}
			}
			break;
		
		case cMD_STEP08:	/* 1000円入金期間枚数表示 */
			/* 待機状態復帰時間経過で戻る */
			if( gTmMode == 0 )
			{
				gModeStep = cMD_STEP00;
			}
			else
			{
				/* SW2スイッチで商品1販売期間個数表示 */
				if( gfKeySW2 == 1 )
				{
					gTmMode = cTM_CNT_TITLE;	/* 項目表示時間設定 */
					gModeStep = cMD_STEP09;
				}
			}
			break;
		
		case cMD_STEP09:	/* 商品1販売期間個数項目表示 */
			/* 項目表示時間経過で個数表示 */
			if( gTmMode == 0 )
			{
				/* 商品1販売期間個数 */
				if( gItem1OutCounter < gItem1OutPrevCounter )
				{
					gItem1OutKikanCounter = 10000 + gItem1OutCounter - gItem1OutPrevCounter;
				}
				else
				{
					gItem1OutKikanCounter = gItem1OutCounter - gItem1OutPrevCounter;
				}
				
				if( gItem1OutKikanCounter > 1000 )
				{
					gItem1OutKikanCounter %= 1000;
				}
				
				gTmMode = cTM_IDLE_RE;		/* 待機状態復帰時間設定 */
				gModeStep = cMD_STEP10;
			}
			else
			{
				/* SW2スイッチで次項目 */
				if( gfKeySW2 == 1 )
				{
					gTmMode = cTM_CNT_TITLE;	/* 項目表示時間設定 */
					gModeStep = cMD_STEP11;
				}
			}
			break;
		
		case cMD_STEP10:	/* 商品1販売期間個数表示 */
			/* 待機状態復帰時間経過で戻る */
			if( gTmMode == 0 )
			{
				gModeStep = cMD_STEP00;
			}
			else
			{
				/* SW2スイッチで商品2販売期間個数表示 */
				if( gfKeySW2 == 1 )
				{
					gTmMode = cTM_CNT_TITLE;	/* 項目表示時間設定 */
					gModeStep = cMD_STEP11;
				}
			}
			break;
		
		case cMD_STEP11:	/* 商品2販売期間個数項目表示 */
			/* 項目表示時間経過で個数表示 */
			if( gTmMode == 0 )
			{
				/* 商品2販売期間個数 */
				if( gItem2OutCounter < gItem2OutPrevCounter )
				{
					gItem2OutKikanCounter = 10000 + gItem2OutCounter - gItem2OutPrevCounter;
				}
				else
				{
					gItem2OutKikanCounter = gItem2OutCounter - gItem2OutPrevCounter;
				}
				
				if( gItem2OutKikanCounter > 1000 )
				{
					gItem2OutKikanCounter %= 1000;
				}
				
				gTmMode = cTM_IDLE_RE;		/* 待機状態復帰時間設定 */
				gModeStep = cMD_STEP12;
			}
			else
			{
				/* SW2スイッチで戻る */
				if( gfKeySW2 == 1 )
				{
					gModeStep = cMD_STEP00;
				}
			}
			break;
		
		case cMD_STEP12:	/* 商品2販売期間個数表示 */
			/* 待機状態復帰時間経過かSW2スイッチで戻る */
			if( gTmMode == 0 || gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			break;
/* A201_02<E> */
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdClockSet()										*
*---------------:-------------------------------------------------------*
*	機能		:	時計設定動作処理									*
************************************************************************/
void pMdClockSet( void )
{
	unsigned char	md;
	unsigned char	dummy;
	unsigned char	i;
	
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				
				/* RTC未設定ならデフォルト値設定 */
				if( gfRtcTrbl == 0 )
				{
					pRtcRead(&gClockNow);	/* RTC読み込み */
				}
				else
				{
					/* 初期値設定 */
					gClockNow.Second = 0x00;
					gClockNow.Minits = 0x00;
					gClockNow.Hour = 0x00;
					gClockNow.Week = 0x00;
					gClockNow.Day = 0x01;
					gClockNow.Month = 0x01;
					gClockNow.Year = 0x0015;
				}
				
				gsDataWork = gClockNow.Year;
				gDataWork[0] = gClockNow.Month;
				gDataWork[1] = gClockNow.Day;
				gDataWork[2] = gClockNow.Hour;
				gDataWork[3] = gClockNow.Minits;
			}
			break;
		
		case cMD_STEP01:	/* 年表示 */
			/* SW2スイッチでRTC設定 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP11;
			}
			/* SW3スイッチで変更開始,値変更 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP02;
				
				/* 範囲00～99年 */
				gsDataWork++;
				if( (gsDataWork & 0x000f) > 0x0009 )
				{
					gsDataWork += 0x0010;	/* 2桁目加算 */
					gsDataWork &= 0xfff0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x0000～0x0099) */
				if( gsDataWork > 0x0099 )
				{
					gsDataWork = 0x0000;	/* クリア */
				}
				
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			/* SW4スイッチで月変更 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP03;
			}
			break;
		
		case cMD_STEP02:	/* 年変更 */
			/* SW2スイッチでRTC設定 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP11;
			}
			/* SW3スイッチで値変更 */
			else if( gfKeySW3 == 1 )
			{
				/* 範囲00～99年 */
				gsDataWork++;
				if( (gsDataWork & 0x000f) > 0x0009 )
				{
					gsDataWork += 0x0010;	/* 2桁目加算 */
					gsDataWork &= 0xfff0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x0000～0x0099) */
				if( gsDataWork > 0x0099 )
				{
					gsDataWork = 0x0000;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			/* SW3スイッチ長押し,連続加算開始タイマー経過で連続加算 */
			else if( gfDKeySW3 == 1 && gTmMode == 0 )
			{
				/* 範囲00～99年 */
				gsDataWork++;
				if( (gsDataWork & 0x000f) > 0x0009 )
				{
					gsDataWork += 0x0010;	/* 2桁目加算 */
					gsDataWork &= 0xfff0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x0000～0x0099) */
				if( gsDataWork > 0x0099 )
				{
					gsDataWork = 0x0000;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT;	/* 連続加算タイマー設定 */
			}
			/* SW4スイッチで変更完了,月変更 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP03;
				
				/* 現在値と異なるならRTC書き込み */
				if( gClockNow.Year != gsDataWork )
				{
					gClockNow.Year = gsDataWork;
					gfClockSet = 1;
				}
			}
			break;
		
		case cMD_STEP03:	/* 月表示 */
			/* SW2スイッチでRTC設定 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP11;
			}
			/* SW3スイッチで変更開始,値変更 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP04;
				
				/* 範囲1～12月 */
				gDataWork[0]++;
				if( (gDataWork[0] & 0x0f) > 0x09 )
				{
					gDataWork[0] += 0x10;	/* 2桁目加算 */
					gDataWork[0] &= 0xf0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x01～0x12) */
				if( gDataWork[0] > 0x12 )
				{
					gDataWork[0] = 0x01;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			/* SW4スイッチで日変更 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP05;
			}
			break;
		
		case cMD_STEP04:	/* 月変更 */
			/* SW2スイッチでRTC設定 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP11;
			}
			/* SW3スイッチで値変更 */
			else if( gfKeySW3 == 1 )
			{
				/* 範囲1～12月 */
				gDataWork[0]++;
				if( (gDataWork[0] & 0x0f) > 0x09 )
				{
					gDataWork[0] += 0x10;	/* 2桁目加算 */
					gDataWork[0] &= 0xf0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x01～0x12) */
				if( gDataWork[0] > 0x12 )
				{
					gDataWork[0] = 0x01;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			/* SW3スイッチ長押し,連続加算開始タイマー経過で連続加算 */
			else if( gfDKeySW3 == 1 && gTmMode == 0 )
			{
				/* 範囲1～12月 */
				gDataWork[0]++;
				if( (gDataWork[0] & 0x0f) > 0x09 )
				{
					gDataWork[0] += 0x10;	/* 2桁目加算 */
					gDataWork[0] &= 0xf0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x01～0x12) */
				if( gDataWork[0] > 0x12 )
				{
					gDataWork[0] = 0x01;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT;	/* 連続加算タイマー設定 */
			}
			/* SW4スイッチで変更完了,日変更 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP05;
				
				/* 現在値と異なるならRTC書き込み */
				if( gClockNow.Month != gDataWork[0] )
				{
					gClockNow.Month = gDataWork[0];
					gfClockSet = 1;
				}
			}
			
			break;
		
		case cMD_STEP05:	/* 日表示 */
			/* SW2スイッチでRTC設定 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP11;
			}
			/* SW3スイッチで変更開始,値変更 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP06;
				
				/* 範囲1～28日,29日,30日,31日(暦による) */
				gDataWork[1]++;
				if( (gDataWork[1] & 0x0f) > 0x09 )
				{
					gDataWork[1] += 0x10;	/* 2桁目加算 */
					gDataWork[1] &= 0xf0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x01～0x28,0x29,0x30,0x31) */
				md = pGetMaxDay(gsDataWork, gDataWork[0]);
				if( gDataWork[1] > md )
				{
					gDataWork[1] = 0x01;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			/* SW4スイッチで分変更 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP07;
			}
			break;
		
		case cMD_STEP06:	/* 日変更 */
			/* SW2スイッチでRTC設定 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP11;
			}
			/* SW3スイッチで値変更 */
			else if( gfKeySW3 == 1 )
			{
				/* 範囲1～28日,29日,30日,31日(暦による) */
				gDataWork[1]++;
				if( (gDataWork[1] & 0x0f) > 0x09 )
				{
					gDataWork[1] += 0x10;	/* 2桁目加算 */
					gDataWork[1] &= 0xf0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x01～0x28,0x29,0x30,0x31) */
				md = pGetMaxDay(gsDataWork, gDataWork[0]);
				if( gDataWork[1] > md )
				{
					gDataWork[1] = 0x01;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			/* SW3スイッチ長押し,連続加算開始タイマー経過で連続加算 */
			else if( gfDKeySW3 == 1 && gTmMode == 0 )
			{
				/* 範囲1～28日,29日,30日,31日(暦による) */
				gDataWork[1]++;
				if( (gDataWork[1] & 0x0f) > 0x09 )
				{
					gDataWork[1] += 0x10;	/* 2桁目加算 */
					gDataWork[1] &= 0xf0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x01～0x28,0x29,0x30,0x31) */
				md = pGetMaxDay(gsDataWork, gDataWork[0]);
				if( gDataWork[1] > md )
				{
					gDataWork[1] = 0x01;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT;	/* 連続加算タイマー変更 */
			}
			/* SW4スイッチで変更完了,時変更 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP07;
				
				/* 現在値と異なるならRTC書き込み */
				if( gClockNow.Day != gDataWork[1] )
				{
					gClockNow.Day = gDataWork[1];
					gfClockSet = 1;
				}
			}
			break;
		
		case cMD_STEP07:	/* 時表示 */
			/* SW2スイッチでRTC設定 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP11;
			}
			/* SW3スイッチで変更開始,値変更 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP08;
				
				/* 範囲0～23時 */
				gDataWork[2]++;
				if( (gDataWork[2] & 0x0f) > 0x09 )
				{
					gDataWork[2] += 0x10;	/* 2桁目加算 */
					gDataWork[2] &= 0xf0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x00～0x23) */
				if( gDataWork[2] > 0x23 )
				{
					gDataWork[2] = 0x00;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			/* SW4スイッチで分変更 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP09;
			}
			break;
		
		case cMD_STEP08:	/* 時変更 */
			/* SW2スイッチでRTC設定 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP11;
			}
			/* SW3スイッチで値変更 */
			else if( gfKeySW3 == 1 )
			{
				/* 範囲0～23時 */
				gDataWork[2]++;
				if( (gDataWork[2] & 0x0f) > 0x09 )
				{
					gDataWork[2] += 0x10;	/* 2桁目加算 */
					gDataWork[2] &= 0xf0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x00～0x23) */
				if( gDataWork[2] > 0x23 )
				{
					gDataWork[2] = 0x00;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			/* SW3スイッチ長押し,連続加算開始タイマー経過で連続加算 */
			else if( gfDKeySW3 == 1 && gTmMode == 0 )
			{
				/* 範囲0～23時 */
				gDataWork[2]++;
				if( (gDataWork[2] & 0x0f) > 0x09 )
				{
					gDataWork[2] += 0x10;	/* 2桁目加算 */
					gDataWork[2] &= 0xf0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x00～0x23) */
				if( gDataWork[2] > 0x23 )
				{
					gDataWork[2] = 0x00;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT;	/* 連続加算タイマー変更 */
			}
			/* SW4スイッチで変更完了,分変更 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP09;
				
				/* 現在値と異なるならRTC書き込み */
				if( gClockNow.Hour != gDataWork[2] )
				{
					gClockNow.Hour = gDataWork[2];
					gfClockSet = 1;
				}
			}
			break;
		
		case cMD_STEP09:	/* 分表示 */
			/* SW2スイッチでRTC設定 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP11;
			}
			/* SW3スイッチで変更開始,値変更 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP10;
				
				/* 範囲0～59分 */
				gDataWork[3]++;
				if( (gDataWork[3] & 0x0f) > 0x09 )
				{
					gDataWork[3] += 0x10;	/* 2桁目加算 */
					gDataWork[3] &= 0xf0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x00～0x59) */
				if( gDataWork[3] > 0x59 )
				{
					gDataWork[3] = 0x00;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			/* SW4スイッチで年変更 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			break;
		
		case cMD_STEP10:	/* 分変更 */
			/* SW2スイッチでRTC設定 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP11;
			}
			/* SW3スイッチで値変更 */
			else if( gfKeySW3 == 1 )
			{
				/* 範囲0～59分 */
				gDataWork[3]++;
				if( (gDataWork[3] & 0x0f) > 0x09 )
				{
					gDataWork[3] += 0x10;	/* 2桁目加算 */
					gDataWork[3] &= 0xf0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x00～0x59) */
				if( gDataWork[3] > 0x59 )
				{
					gDataWork[3] = 0x00;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			/* SW3スイッチ長押し,連続加算開始タイマー経過で連続加算 */
			else if( gfDKeySW3 == 1 && gTmMode == 0 )
			{
				/* 範囲0～59分 */
				gDataWork[3]++;
				if( (gDataWork[3] & 0x0f) > 0x09 )
				{
					gDataWork[3] += 0x10;	/* 2桁目加算 */
					gDataWork[3] &= 0xf0;	/* 1桁目クリア */
				}
				
				/* 最大値チェック(0x00～0x59) */
				if( gDataWork[3] > 0x59 )
				{
					gDataWork[3] = 0x00;	/* クリア */
				}
				gTmMode = cTM_SW_INPUT;	/* 連続加算タイマー変更 */
			}
			/* SW4スイッチで変更完了,分変更 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				
				/* 現在値と異なるならRTC書き込み */
				if( gClockNow.Minits != gDataWork[3] )
				{
					gClockNow.Minits = gDataWork[3];
					gfClockSet = 1;
				}
			}
			break;
		
		case cMD_STEP11:	/* RTC設定 */
			/* 時計変更ありならサブクロック,RTC再設定 */
			if( gfClockSet == 1 )
			{
				/* サブクロック発振安定待機中でないなら設定 */
				if( gfSubClockWait == 0 )
				{
					/* サブクロック再設定 */
					SYSTEM.PRCR.WORD = 0xA507;	/* レジスタ書き込み許可 */
					
					SYSTEM.SOSCCR.BYTE = 0x01;	/* サブクロック停止 */
					while( 0x01 != SYSTEM.SOSCCR.BYTE )
					{
						nop();	/* Confirm that the written value can be read correctly. */
					}
					
					RTC.RCR3.BIT.RTCEN = 0;
					
					/* 3回空読み */
					for( i=0; i<3; i++ )
					{
						dummy = RTC.RCR3.BIT.RTCEN;
					}
					
					while( 0 != RTC.RCR3.BIT.RTCEN )
					{
						nop();	/* Confirm that the written */
					}
					
					/* サブクロック 5サイクル(約152us)待ち (実測値約192us) */
					for( i=0; i<2; i++ )
					{
						nop();
					}
					
					RTC.RCR3.BYTE = 0x0C;		/* サブクロック停止,標準CL用ドライブ能力 */
					
					/* 3回空読み */
					for( i=0; i<3; i++ )
					{
						dummy = RTC.RCR3.BYTE;
					}
					
					while( 0x0C != RTC.RCR3.BYTE )
					{
						nop();	/* Confirm that the written */
					}
					
					SYSTEM.SOSCWTCR.BYTE = 0x00;	/* サブクロック発振待機時間 2s+2サイクル */
					
					SYSTEM.SOSCCR.BYTE = 0x00;	/* サブクロック動作 */
					while( 0x00 != SYSTEM.SOSCCR.BYTE )
					{
						nop();	/* Confirm that the written */
					}
					
					SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
					
					gTmMode = cTM_SUBCLOCK;		/* サブクロック発振安定待機時間設定 */
					gfSubClockWait = 1;			/* サブクロック発振安定待機状態 */
				}
				else
				{
					/* サブクロック発振安定待機時間経過ならRTC設定 */
					if( gTmMode == 0 )
					{
						/* RTC再設定 */
						SYSTEM.PRCR.WORD = 0xA507;	/* レジスタ書き込み許可 */
						
						RTC.RCR3.BIT.RTCEN = 1;	/* サブクロック発振 */
						
						for( i=0; i<3; i++)
						{
							dummy = RTC.RCR3.BIT.RTCEN;
						}
						
						while( 1 != RTC.RCR3.BIT.RTCEN )
						{
							nop();	/* Confirm that the written value can be read correctly. */
						}
						
						/* サブクロック 6サイクル以上(約183us)待ち (実測値約192us) */
						for( i=0; i<2; i++ )
						{
							nop();
						}
						
						RTC.RCR2.BYTE &= 0x40;	/* RTC停止 */
						while( 0 != RTC.RCR2.BIT.START )
						{
							nop();	/* Confirm that the written value can be read correctly. */
						}
						
						RTC.RCR2.BIT.RESET = 1;	/* RTCレジスタリセット */
						while( 0 != RTC.RCR2.BIT.RESET )
						{
							nop();	/* Confirm that the written value can be read correctly. */
						}
						
						SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
						
						RTC.RSECCNT.BYTE = 0x00;				/* 秒書き込み */
						RTC.RMINCNT.BYTE = gClockNow.Minits;	/* 分書き込み */
						RTC.RHRCNT.BYTE = gClockNow.Hour;		/* 時書き込み */
						RTC.RWKCNT.BYTE = 0x00;					/* 曜日書き込み */
						RTC.RDAYCNT.BYTE = gClockNow.Day;		/* 日書き込み */
						RTC.RMONCNT.BYTE = gClockNow.Month;		/* 月書き込み */
						RTC.RYRCNT.WORD = gClockNow.Year;		/* 年書き込み */
						
						RTC.RCR2.BIT.HR24 = 1;	/* 24時間モード */
						
						/* 3回空読み */
						for( i=0; i<3; i++ )
						{
							dummy = RTC.RCR2.BYTE;
						}
						
						RTC.RCR1.BYTE = 0x00;	/* アラーム割り込み禁止,桁上げ割り込み禁止,周期割り込み禁止 */
						while( 0x00 != RTC.RCR1.BYTE )
						{
							nop();	/* Confirm that the written value can be read correctly. */
						}
						
						RTC.RCR2.BIT.START = 1;	/* RTC開始 */
						while( 1 != RTC.RCR2.BIT.START )
						{
							nop();	/* Confirm that the written value can be read correctly. */
						}
						
						gfClockSet = 0;			/* 時計変更クリア */
						gfSubClockWait = 0;		/* サブクロック発振安定待機状態クリア */
						gfRtcTrbl = 0;			/* 時計エラークリア */
						
						gModeStep = cMD_STEP12;		/* A102_02 */
					}
				}
			}
			else
			{
				gModeStep = cMD_STEP00;
			}
			break;
		
/* A102_02<S> */
		case cMD_STEP12:	/* RTC設定結果 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			break;
/* A102_02<E> */
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdUnitNoSet()										*
*---------------:-------------------------------------------------------*
*	機能		:	機械№設定動作処理									*
************************************************************************/
void pMdUnitNoSet( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gDataWork[0] = gUnitNo;
			}
			break;
		
		case cMD_STEP01:	/* 機械№表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで変更開始,値変更 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP02;
				
				/* 範囲1～99 */
				gDataWork[0]++;
				if( gDataWork[0] > 99 )
				{
					gDataWork[0] = 1;
				}
				
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			break;
		
		case cMD_STEP02:	/* 機械№設定 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで値変更 */
			else if( gfKeySW3 == 1 )
			{
				/* 範囲1～99 */
				gDataWork[0]++;
				if( gDataWork[0] > 99 )
				{
					gDataWork[0] = 1;
				}
				
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			/* SW3スイッチ長押し,連続加算開始タイマー経過で連続加算 */
			else if( gfDKeySW3 == 1 && gTmMode == 0 )
			{
				/* 範囲1～99 */
				gDataWork[0]++;
				if( gDataWork[0] > 99 )
				{
					gDataWork[0] = 1;
				}
				
				gTmMode = cTM_SW_INPUT;		/* 連続加算タイマー変更 */
			}
			/* SW4スイッチで設定完了 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				
				/* 設定前と値が異なる場合はEEPROM書き込み */
				if( gUnitNo != gDataWork[0] )
				{
					gUnitNo = gDataWork[0];	/* 機械№更新 */
					gfErmUno = 1;			/* 機械№書き込み要求 */
				}
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdItemPrcSet()										*
*---------------:-------------------------------------------------------*
*	機能		:	販売金額設定動作処理								*
************************************************************************/
void pMdItemPrcSet( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gModeSubStep = 0;
			}
			break;
		
		case cMD_STEP01:	/* 商品選択 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで商品選択 */
			else if( gfKeySW3 == 1 )
			{
				gModeSubStep++;
				if( gModeSubStep > 1 )
				{
					gModeSubStep = 0;
				}
			}
			/* SW4スイッチで設定開始 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP02;
				
				if( gModeSubStep == 0 )
				{
					gDataWork[0] = gPrice1;
				}
				else
				{
					gDataWork[0] = gPrice2;
				}
			}
			break;
		
		case cMD_STEP02:	/* 販売金額表示 */
			/* SW2スイッチで商品選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			/* SW3スイッチで変更開始,値変更 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP03;
				
				/* 範囲100～7000(上2桁) */
				gDataWork[0]++;
				if( gDataWork[0] > cMONEY_MAX )
				{
					gDataWork[0] = 1;
				}
				
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			break;
		
		case cMD_STEP03:	/* 販売金額設定 */
			/* SW2スイッチで商品選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			/* SW3スイッチで値変更 */
			else if( gfKeySW3 == 1 )
			{
				/* 範囲100～7000(上2桁) */
				gDataWork[0]++;
				if( gDataWork[0] > cMONEY_MAX )
				{
					gDataWork[0] = 1;
				}
				
				gTmMode = cTM_SW_INPUT_START;	/* 連続加算開始タイマー設定 */
			}
			/* SW3スイッチ長押し,連続加算開始タイマー経過で連続加算 */
			else if( gfDKeySW3 == 1 && gTmMode == 0 )
			{
				/* 範囲100～7000(上2桁) */
				gDataWork[0]++;
				if( gDataWork[0] > cMONEY_MAX )
				{
					gDataWork[0] = 1;
				}
				
				gTmMode = cTM_SW_INPUT;		/* 連続加算タイマー変更 */
			}
			/* SW4スイッチで設定完了 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP02;
				
				/* 設定前と値が異なる場合はEEPROM書き込み */
				if( gModeSubStep == 0 )
				{
					if( gPrice1 != gDataWork[0] )
					{
						gPrice1 = gDataWork[0];		/* 商品1販売金額更新 */
						gfErmPrice1 = 1;			/* 商品1販売金額書き込み要求 */
					}
				}
				else
				{
					if( gPrice2 != gDataWork[0] )
					{
						gPrice2 = gDataWork[0];		/* 商品2販売金額更新 */
						gfErmPrice2 = 1;			/* 商品2販売金額書き込み要求 */
					}
				}
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdItemCntSet()										*
*---------------:-------------------------------------------------------*
*	機能		:	販売個数設定動作処理								*
************************************************************************/
void pMdItemCntSet( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gModeSubStep = 0;
			}
			break;
		
		case cMD_STEP01:	/* 商品選択 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで商品選択 */
			else if( gfKeySW3 == 1 )
			{
				gModeSubStep++;
				if( gModeSubStep > 1 )
				{
					gModeSubStep = 0;
				}
			}
			/* SW4スイッチで設定開始 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP02;
				
				if( gModeSubStep == 0 )
				{
					gDataWork[0] = gCount1;
				}
				else
				{
					gDataWork[0] = gCount2;
				}
			}
			break;
		
		case cMD_STEP02:	/* 販売個数表示 */
			/* SW2スイッチで商品選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			/* SW3スイッチで変更開始,値変更 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP03;
				
				/* 範囲1～2 */
				gDataWork[0]++;
				if( gDataWork[0] > 2 )
				{
					gDataWork[0] = 1;
				}
			}
			break;
		
		case cMD_STEP03:	/* 販売個数設定 */
			/* SW2スイッチで商品選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			/* SW3スイッチで値変更 */
			else if( gfKeySW3 == 1 )
			{
				/* 範囲1～2 */
				gDataWork[0]++;
				if( gDataWork[0] > 2 )
				{
					gDataWork[0] = 1;
				}
			}
			/* SW4スイッチで設定完了 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP02;
				
				/* 設定前と値が異なる場合はEEPROM書き込み */
				if( gModeSubStep == 0 )
				{
					if( gCount1 != gDataWork[0] )
					{
						gCount1 = gDataWork[0];		/* 商品1販売個数更新 */
						gfErmCount1 = 1;			/* 商品1販売個数書き込み要求 */
					}
				}
				else
				{
					if( gCount2 != gDataWork[0] )
					{
						gCount2 = gDataWork[0];		/* 商品2販売個数更新 */
						gfErmCount2 = 1;			/* 商品2販売個数書き込み要求 */
					}
				}
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdMoneyRtnSet()									*
*---------------:-------------------------------------------------------*
*	機能		:	残金返却設定動作処理								*
************************************************************************/
void pMdMoneyRtnSet( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gDataWork[0] = gMoneyRtn;
			}
			break;
		
		case cMD_STEP01:	/* 残金返却表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで変更開始,値変更 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP02;
				
				/* 範囲0～1 */
				gDataWork[0]++;
				if( gDataWork[0] > 1 )
				{
					gDataWork[0] = 0;
				}
			}
			break;
		
		case cMD_STEP02:	/* 残金返却設定 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで値変更 */
			else if( gfKeySW3 == 1 )
			{
				/* 範囲0～1 */
				gDataWork[0]++;
				if( gDataWork[0] > 1 )
				{
					gDataWork[0] = 0;
				}
			}
			/* SW4スイッチで設定完了 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				
				/* 設定前と値が異なる場合はEEPROM書き込み */
				if( gMoneyRtn != gDataWork[0] )
				{
					gMoneyRtn = gDataWork[0];	/* 残金返却更新 */
					gfErmMoneyRtn = 1;			/* 残金返却書き込み要求 */
				}
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdMoneyTest()										*
*---------------:-------------------------------------------------------*
*	機能		:	入金テスト動作処理									*
************************************************************************/
void pMdMoneyTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gMoneyDisp = 0;		/* 入金金額クリア */
			}
			break;
		
		case cMD_STEP01:	/* テスト中 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
				gErrStatus &= ~(cERR_BILL + cERR_COIN);		/* 紙幣識別機関連エラー,硬貨選別機関連エラークリア */
				
				gfBillInh = 0;			/* 紙幣入金禁止 */
				goCOIN_100_BLK = 0;		/* 100円入金禁止 */
				goCOIN_500_BLK = 0;		/* 500円入金禁止 */
			}
			else
			{
				/* 入金禁止チェック */
				if( (gErrStatus & (cERR_BILL + cERR_COIN)) > 0 )	/* 紙幣識別機関連,硬貨選別機関連エラー発生中 */
				{
					gfBillInh = 0;			/* 紙幣入金禁止 */
					goCOIN_100_BLK = 0;		/* 100円入金禁止 */
					goCOIN_500_BLK = 0;		/* 500円入金禁止 */
				}
				else
				{
					gfBillInh = 1;			/* 紙幣入金許可 */
					goCOIN_100_BLK = 1;		/* 100円入金許可 */
					goCOIN_500_BLK = 1;		/* 500円入金許可 */
				}
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdCoinOutTest()									*
*---------------:-------------------------------------------------------*
*	機能		:	硬貨払い出しテスト動作処理							*
************************************************************************/
void pMdCoinOutTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gErrStatus &= ~cERR_HOPPER;	/* 硬貨払い出し機関連エラークリア */
				gMoneyDisp = 0;		/* 払い出し枚数クリア */
//				gfCoinCol = 0;		/* 硬貨回収状態クリア */	/* A200_03 */
			}
			break;
		
		case cMD_STEP01:	/* テスト中 */
			/* 硬貨払い出し処理中は動作しない */
			if( gHopperCtrl == 0 )
			{
				/* SW2スイッチでモード選択 */
				if( gfKeySW2 == 1 )
				{
					gModeStep = cMD_STEP00;
				}
/* A200_03<S> */
#if 0
				/* SW3スイッチ1秒間長押しで硬貨回収 */
				else if( gfKeySW3 == 1 )
				{
					gModeStep = cMD_STEP02;
					gfCoinCol = 1;		/* 硬貨回収状態 */
					gTmMode = cTM_COIN_COL_START;	/* 硬貨回収開始タイマー設定 */
				}
#endif
/* A200_03<E> */
				else
				{
					/* 硬貨払い出し機関連エラー発生中は払い出し禁止 */
					if( (gErrStatus & cERR_HOPPER) == 0 )
					{
						/* SW4スイッチで1枚払い出し */
						if( gfKeySW4 == 1 )
						{
//							gfCoinCol = 0;		/* 硬貨回収状態クリア */	/* A200_03 */
							
							/* 1枚払い出し */
							gCoinOut = 1;
							gHopperCtrl = pHopperCtrl0;
						}
					}
				}
			}
/* A200_03<S> */
#if 0
			else
			{
				/* SW3スイッチで硬貨回収停止 */
				if( gfKeySW3 == 1 )
				{
					gfCoinStop = 1;	/* 硬貨払い出し停止 */
				}
			}
#endif
/* A200_03<E> */
			break;
		
/* A200_03<S> */
#if 0
		case cMD_STEP02:	/* 硬貨回収 */
			/* SW3スイッチ解放で戻る */
			if( gfDKeySW3 == 0 )
			{
				gModeStep = cMD_STEP01;
			}
			else
			{
				/* 硬貨回収開始タイマー経過で硬貨回収開始 */
				if( gTmMode == 0 )
				{
					gModeStep = cMD_STEP01;
					
					/* 1000枚払い出し */
					gCoinOut = 1000;
					gHopperCtrl = pHopperCtrl0;
				}
			}
			break;
#endif
/* A200_03<E> */
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdItemOutTest()									*
*---------------:-------------------------------------------------------*
*	機能		:	商品送り出しテスト動作処理							*
************************************************************************/
void pMdItemOutTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gErrStatus &= ~cERR_ITEM;	/* 商品送り出し機関連エラークリア */
			}
			break;
		
		case cMD_STEP01:	/* テスト中 */
			/* 商品送り出し処理中は動作しない */
			if( gItemCtrl == 0 )
			{
				/* SW2スイッチでモード選択 */
				if( gfKeySW2 == 1 )
				{
					gModeStep = cMD_STEP00;
				}
				else
				{
					/* 商品送り出し機エラーではないなら販売スイッチ待ち */
					if( gfItemTrbl == 0 )
					{
						/* 販売スイッチ1なら商品1送り出し */
						if( gfSaleSW1 == 1 )
						{
							gfSaleSW1 = 0;
							
							goITEM1_SEL = 0;
							goITEM2_SEL = 1;
							
							gItemOut = 1;
							gItemCtrl = pItemCtrl0;
						}
						
						/* 販売スイッチ2なら商品2送り出し */
						if( gfSaleSW2 == 1 )
						{
							gfSaleSW2 = 0;
							
							goITEM1_SEL = 1;
							goITEM2_SEL = 0;
							
							gItemOut = 1;
							gItemCtrl = pItemCtrl0;
						}
					}
					/* 商品送り出し機エラーなら入力スイッチクリア */
					else
					{
						gfSaleSW1 = 0;
						gfSaleSW2 = 0;
					}
				}
			}
			/* 商品送り出し処理中は入力スイッチクリア */
			else
			{
				gfSaleSW1 = 0;
				gfSaleSW2 = 0;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdChangeChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	両替回数動作処理									*
************************************************************************/
void pMdChangeChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				
				/* 期間カウンター値算出 */
				/* トータルが9999を超えている場合は10000を加算してから算出 */
				/* 期間が999を超えている場合は1000の位削除 */
				/* 両替期間回数 */
				if( gChangeCounter < gChangePrevCounter )
				{
					gChangeKikanCounter = 10000 + gChangeCounter - gChangePrevCounter;
				}
				else
				{
					gChangeKikanCounter = gChangeCounter - gChangePrevCounter;
				}
				
				if( gChangeKikanCounter > 1000 )
				{
					gChangeKikanCounter %= 1000;
				}
			}
			break;
		
		case cMD_STEP01:	/* 両替トータル回数表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで両替期間回数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP02;
			}
			break;
		
		case cMD_STEP02:	/* 両替期間回数表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで両替トータル回数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdSaleChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	販売回数動作処理									*
************************************************************************/
void pMdSaleChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gModeSubStep = 0;
				
				/* 期間カウンター値算出 */
				/* トータルが9999を超えている場合は10000を加算してから算出 */
				/* 期間が999を超えている場合は1000の位削除 */
				/* 商品1販売期間回数 */
				if( gSale1Counter < gSale1PrevCounter )
				{
					gSale1KikanCounter = 10000 + gSale1Counter - gSale1PrevCounter;
				}
				else
				{
					gSale1KikanCounter = gSale1Counter - gSale1PrevCounter;
				}
				
				if( gSale1KikanCounter > 1000 )
				{
					gSale1KikanCounter %= 1000;
				}
				
				/* 商品2販売期間回数 */
				if( gSale2Counter < gSale2PrevCounter )
				{
					gSale2KikanCounter = 10000 + gSale2Counter - gSale2PrevCounter;
				}
				else
				{
					gSale2KikanCounter = gSale2Counter - gSale2PrevCounter;
				}
				
				if( gSale2KikanCounter > 1000 )
				{
					gSale2KikanCounter %= 1000;
				}
			}
			break;
		
		case cMD_STEP01:	/* 商品選択 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで商品選択 */
			else if( gfKeySW3 == 1 )
			{
				gModeSubStep++;
				if( gModeSubStep > 1 )
				{
					gModeSubStep = 0;
				}
			}
			/* SW4スイッチでトータル回数表示 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP02;
			}
			break;
		
		case cMD_STEP02:	/* 販売トータル回数表示 */
			/* SW2スイッチで商品選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			/* SW3スイッチで販売期間回数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP03;
			}
			break;
		
		case cMD_STEP03:	/* 販売期間回数表示 */
			/* SW2スイッチで商品選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			/* SW3スイッチで販売トータル回数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP02;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdItemOutChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	販売個数動作処理									*
************************************************************************/
void pMdItemOutChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gModeSubStep = 0;
				
				/* 期間カウンター値算出 */
				/* トータルが9999を超えている場合は10000を加算してから算出 */
				/* 期間が999を超えている場合は1000の位削除 */
				/* 商品1販売期間個数 */
				if( gItem1OutCounter < gItem1OutPrevCounter )
				{
					gItem1OutKikanCounter = 10000 + gItem1OutCounter - gItem1OutPrevCounter;
				}
				else
				{
					gItem1OutKikanCounter = gItem1OutCounter - gItem1OutPrevCounter;
				}
				
				if( gItem1OutKikanCounter > 1000 )
				{
					gItem1OutKikanCounter %= 1000;
				}
				
				/* 商品2販売期間個数 */
				if( gItem2OutCounter < gItem2OutPrevCounter )
				{
					gItem2OutKikanCounter = 10000 + gItem2OutCounter - gItem2OutPrevCounter;
				}
				else
				{
					gItem2OutKikanCounter = gItem2OutCounter - gItem2OutPrevCounter;
				}
				
				if( gItem2OutKikanCounter > 1000 )
				{
					gItem2OutKikanCounter %= 1000;
				}
			}
			break;
		
		case cMD_STEP01:	/* 商品選択 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで商品選択 */
			else if( gfKeySW3 == 1 )
			{
				gModeSubStep++;
				if( gModeSubStep > 1 )
				{
					gModeSubStep = 0;
				}
			}
			/* SW4スイッチでトータル回数表示 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP02;
			}
			break;
		
		case cMD_STEP02:	/* 販売トータル回数表示 */
			/* SW2スイッチで商品選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			/* SW3スイッチで販売期間回数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP03;
			}
			break;
		
		case cMD_STEP03:	/* 販売期間回数表示 */
			/* SW2スイッチで商品選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			/* SW3スイッチで販売トータル回数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP02;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdReturnChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	つり銭返却回数動作処理								*
************************************************************************/
void pMdReturnChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				
				/* 期間カウンター値算出 */
				/* トータルが9999を超えている場合は10000を加算してから算出 */
				/* 期間が999を超えている場合は1000の位削除 */
				if( gReturnCounter < gReturnPrevCounter )
				{
					gReturnKikanCounter = 10000 + gReturnCounter - gReturnPrevCounter;
				}
				else
				{
					gReturnKikanCounter = gReturnCounter - gReturnPrevCounter;
				}
				
				if( gReturnKikanCounter > 1000 )
				{
					gReturnKikanCounter %= 1000;
				}
			}
			break;
		
		case cMD_STEP01:	/* つり銭返却トータル回数表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチでつり銭返却期間回数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP02;
			}
			break;
		
		case cMD_STEP02:	/* つり銭返却期間回数表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチでつり銭返却トータル回数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdMoneyChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	入金枚数動作処理									*
************************************************************************/
void pMdMoneyChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gModeSubStep = 0;
				
				/* 期間カウンター値算出 */
				/* トータルが9999を超えている場合は10000を加算してから算出 */
				/* 期間が999を超えている場合は1000の位削除 */
				/* 100円入金期間枚数 */
				if( gCoin100Counter < gCoin100PrevCounter )
				{
					gCoin100KikanCounter = 10000 + gCoin100Counter - gCoin100PrevCounter;
				}
				else
				{
					gCoin100KikanCounter = gCoin100Counter - gCoin100PrevCounter;
				}
				
				if( gCoin100KikanCounter > 1000 )
				{
					gCoin100KikanCounter %= 1000;
				}
				
				/* 500円入金期間枚数 */
				if( gCoin500Counter < gCoin500PrevCounter )
				{
					gCoin500KikanCounter = 10000 + gCoin500Counter - gCoin500PrevCounter;
				}
				else
				{
					gCoin500KikanCounter = gCoin500Counter - gCoin500PrevCounter;
				}
				
				if( gCoin500KikanCounter > 1000 )
				{
					gCoin500KikanCounter %= 1000;
				}
				
				/* 1000円入金期間枚数 */
				if( gBill1000Counter < gBill1000PrevCounter )
				{
					gBill1000KikanCounter = 10000 + gBill1000Counter - gBill1000PrevCounter;
				}
				else
				{
					gBill1000KikanCounter = gBill1000Counter - gBill1000PrevCounter;
				}
				
				if( gBill1000KikanCounter > 1000 )
				{
					gBill1000KikanCounter %= 1000;
				}
			}
			break;
		
		case cMD_STEP01:	/* 金種選択 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで金種選択 */
			else if( gfKeySW3 == 1 )
			{
				gModeSubStep++;
				if( gModeSubStep > 2 )
				{
					gModeSubStep = 0;
				}
			}
			/* SW4スイッチでトータル回数表示 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP02;
			}
			break;
		
		case cMD_STEP02:	/* 入金トータル枚数表示 */
			/* SW2スイッチで金種選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			/* SW3スイッチで入金期間枚数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP03;
			}
			break;
		
		case cMD_STEP03:	/* 入金期間枚数表示 */
			/* SW2スイッチで金種選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			/* SW3スイッチで入金トータル回数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP02;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdCoinOutChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	硬貨払い出し枚数動作処理							*
************************************************************************/
void pMdCoinOutChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				
				/* 期間カウンター値算出 */
				/* トータルが9999を超えている場合は10000を加算してから算出 */
				/* 期間が999を超えている場合は1000の位削除 */
				if( gCoin100OutCounter < gCoin100OutPrevCounter )
				{
					gCoin100OutKikanCounter = 10000 + gCoin100OutCounter - gCoin100OutPrevCounter;
				}
				else
				{
					gCoin100OutKikanCounter = gCoin100OutCounter - gCoin100OutPrevCounter;
				}
				
				if( gCoin100OutKikanCounter > 1000 )
				{
					gCoin100OutKikanCounter %= 1000;
				}
			}
			break;
		
		case cMD_STEP01:	/* 100円払い出しトータル枚数表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで100円払い出し期間枚数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP02;
			}
			break;
		
		case cMD_STEP02:	/* 100円払い出し期間枚数表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで100円払い出しトータル枚数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdPulseChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	外部パルス入力回数動作処理							*
************************************************************************/
void pMdPulseChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
/* A200_03<S> */
//				gMode = cMD_TOP;	/* 最初のモード */
				gMode++;	/* 次のモード */
/* A200_03<E> */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				
				/* 期間カウンター値算出 */
				/* トータルが9999を超えている場合は10000を加算してから算出 */
				/* 期間が999を超えている場合は1000の位削除 */
				if( gPulseCounter < gPulsePrevCounter )
				{
					gPulseKikanCounter = 10000 + gPulseCounter - gPulsePrevCounter;
				}
				else
				{
					gPulseKikanCounter = gPulseCounter - gPulsePrevCounter;
				}
				
				if( gPulseKikanCounter > 1000 )
				{
					gPulseKikanCounter %= 1000;
				}
			}
			break;
		
		case cMD_STEP01:	/* 外部パルス入力トータル回数表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで外部パルス入力期間回数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP02;
			}
			break;
		
		case cMD_STEP02:	/* 外部パルス入力期間回数表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで外部パルス入力トータル回数表示 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/* A200_02<S> */
/************************************************************************
*	関数名		:	pMdErrDispSet()										*
*---------------:-------------------------------------------------------*
*	機能		:	エラー表示設定動作処理								*
************************************************************************/
void pMdErrDispSet( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gDataWork[0] = gErrDisp;
			}
			break;
		
		case cMD_STEP01:	/* エラー表示 表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで変更開始,値変更 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP02;
				
				/* 範囲0～1 */
				gDataWork[0]++;
				if( gDataWork[0] > 1 )
				{
					gDataWork[0] = 0;
				}
			}
			break;
		
		case cMD_STEP02:	/* エラー表示設定 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで値変更 */
			else if( gfKeySW3 == 1 )
			{
				/* 範囲0～1 */
				gDataWork[0]++;
				if( gDataWork[0] > 1 )
				{
					gDataWork[0] = 0;
				}
			}
			/* SW4スイッチで設定完了 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				
				/* 設定前と値が異なる場合はEEPROM書き込み */
				if( gErrDisp != gDataWork[0] )
				{
					gErrDisp = gDataWork[0];	/* エラー表示更新 */
					gfErmErrDisp = 1;			/* エラー表示書き込み要求 */
				}
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}
/* A200_02<E> */


/* A200_03<S> */
/************************************************************************
*	関数名		:	pMdCoinCol()										*
*---------------:-------------------------------------------------------*
*	機能		:	硬貨回収動作処理									*
************************************************************************/
void pMdCoinCol( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gErrStatus &= ~cERR_HOPPER;	/* 硬貨払い出し機関連エラークリア */
				gMoneyDisp = 0;		/* 払い出し枚数クリア */
				gfCoinCol = 1;		/* 硬貨回収状態 */
			}
			break;
		
		case cMD_STEP01:	/* 硬貨回収待ち */
			/* 硬貨払い出し処理中は動作しない */
			if( gHopperCtrl == 0 )
			{
				/* SW2スイッチでモード選択 */
				if( gfKeySW2 == 1 )
				{
					gModeStep = cMD_STEP00;
					gfCoinCol = 0;		/* 硬貨回収状態クリア */
				}
				/* SW4スイッチ1秒間長押しで硬貨回収 */
				else if( gfKeySW4 == 1 )
				{
					gModeStep = cMD_STEP02;
					gTmMode = cTM_COIN_COL_START;	/* 硬貨回収開始タイマー設定 */
				}
			}
			else
			{
				/* SW4スイッチで硬貨回収停止 */
				if( gfKeySW4 == 1 )
				{
					gfCoinStop = 1;	/* 硬貨払い出し停止 */
				}
			}
			break;
		
		case cMD_STEP02:	/* 硬貨回収 */
			/* SW4スイッチ解放で戻る */
			if( gfDKeySW4 == 0 )
			{
				gModeStep = cMD_STEP01;
			}
			else
			{
				/* 硬貨回収開始タイマー経過で硬貨回収開始 */
				if( gTmMode == 0 )
				{
					gModeStep = cMD_STEP01;
					
					/* 1000枚払い出し */
					gCoinOut = 1000;
					gHopperCtrl = pHopperCtrl0;
				}
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}
/* A200_03<E> */


/* A200_04<S> */
/************************************************************************
*	関数名		:	pMdSaleOut()										*
*---------------:-------------------------------------------------------*
*	機能		:	売上払い出し動作処理								*
************************************************************************/
void pMdSaleOut( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
/* A202_02<S> */
//				gMode = cMD_TOP;	/* 最初のモード */
				gMode++;			/* 次のモード */
/* A202_02<E> */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gErrStatus &= ~cERR_HOPPER;	/* 硬貨払い出し機関連エラークリア */
				gMoneyDisp = gSaleOut;		/* 売上払い出し枚数設定 */
				gfCoinCol = 1;				/* 硬貨回収状態 */
				gSaleOutMem = gSaleOut;		/* 売上払い出し枚数記憶値更新 */
			}
			break;
		
		case cMD_STEP01:	/* 売上払い出し待ち */
			/* 硬貨払い出し処理中は動作しない */
			if( gHopperCtrl == 0 )
			{
				/* SW2スイッチでモード選択 */
				if( gfKeySW2 == 1 )
				{
					gModeStep = cMD_STEP00;
					gfCoinCol = 0;		/* 硬貨回収状態クリア */
				}
				/* SW4スイッチ1秒間長押しで売上払い出し */
				else if( gfKeySW4 == 1 )
				{
					/* 売上払い出し枚数が1以上なら払い出し */
					if( gSaleOutMem > 0 )
					{
						gModeStep = cMD_STEP02;
						gTmMode = cTM_COIN_COL_START;	/* 硬貨回収開始タイマー設定 */
					}
				}
			}
			else
			{
				/* SW4スイッチで売上払い出し停止 */
				if( gfKeySW4 == 1 )
				{
					gfCoinStop = 1;	/* 硬貨払い出し停止 */
				}
			}
			break;
		
		case cMD_STEP02:	/* 売上払い出し */
			/* SW4スイッチ解放で戻る */
			if( gfDKeySW4 == 0 )
			{
				gModeStep = cMD_STEP01;
			}
			else
			{
				/* 硬貨回収開始タイマー経過で売上払い出し開始 */
				if( gTmMode == 0 )
				{
					gModeStep = cMD_STEP01;
					
					/* 1000枚以上あれば1000枚毎に払い出し */
					if( gSaleOutMem > 1000 )
					{
						gCoinOut = 1000;
					}
					else
					{
						gCoinOut = gSaleOutMem;
					}
					gHopperCtrl = pHopperCtrl0;
				}
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}
/* A200_04<E> */


/* A202_02<S> */
/************************************************************************
*	関数名		:	pMdPrinSet()										*
*---------------:-------------------------------------------------------*
*	機能		:	プリンタモード設定動作処理							*
************************************************************************/
void pMdPrinSet( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
/* gA01_03<S> */
//				gMode = cMD_TOP;	/* 最初のモード */
				gMode++;			/* 次のモード */
/* gA01_03<E> */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gDataWork[0] = gPrinterMode;
			}
			break;
		
		case cMD_STEP01:	/* プリンタモード表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで変更開始,値変更 */
			else if( gfKeySW3 == 1 )
			{
				gModeStep = cMD_STEP02;
				
				/* 範囲0～2 */
				gDataWork[0]++;
				if( gDataWork[0] > 2 )
				{
					gDataWork[0] = 0;
				}
			}
			break;
		
		case cMD_STEP02:	/* プリンタモード設定 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW3スイッチで値変更 */
			else if( gfKeySW3 == 1 )
			{
				/* 範囲0～2 */
				gDataWork[0]++;
				if( gDataWork[0] > 2 )
				{
					gDataWork[0] = 0;
				}
			}
			/* SW4スイッチで設定完了 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				
				/* 設定前と値が異なる場合はEEPROM書き込み */
				if( gPrinterMode != gDataWork[0] )
				{
					gPrinterMode = gDataWork[0];	/* プリンタモード更新 */
					gfErmPrinMode = 1;				/* プリンタモード書き込み要求 */
				}
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}
/* A202_02<E> */


/* gA01_03<S> */
/************************************************************************
*	関数名		:	pMdHopperMent()										*
*---------------:-------------------------------------------------------*
*	機能		:	ホッパーメンテナンス動作処理						*
************************************************************************/
void pMdHopperMent( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 最初のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			break;
		
		case cMD_STEP01:	/* ホッパー劣化状態表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW4スイッチでホッパー劣化状態クリア */
			else if( gfKeySW4 == 1 )
			{
				if( gHopperMente != cHOPPER_HPL0 )
				{
					gModeStep = cMD_STEP02;
				}
			}
			break;
		
		case cMD_STEP02:	/* ホッパー劣化状態クリア */
			/* SW2スイッチでホッパー劣化状態表示 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			/* SW4スイッチでホッパー劣化状態クリア(SW4スイッチ長押し中) */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP03;
				gTmMode = cTM_HOPPER_CLR;		/* ホッパー劣化状態クリア開始タイマー設定 */
			}
			break;
		
		case cMD_STEP03:	/* ホッパー劣化状態クリア(SETスイッチ長押し中) */
			/* SW4スイッチ解放で戻る */
			if( gfDKeySW4 == 0 )
			{
				gModeStep = cMD_STEP02;
			}
			else
			{
				/* 2秒経過でホッパー劣化状態クリア完了 */
				if( gTmMode == 0 )
				{
					gModeStep = cMD_STEP04;
					gTmMode = cTM_HOPPER_RET;	/* ホッパー劣化状態クリア完了表示タイマー設定 */
					if( gHopperMente != cHOPPER_HPL0 )
					{
						gHopperMente = cHOPPER_HPL0;	/* ホッパー劣化状態クリア */
						gHopperCounter = 0;				/* ホッパー動作回数クリア */
						gfErmHopperMent = 1;	/* ホッパー劣化状態書き込み要求 */
						gfErmHopperCnt = 1;		/* ホッパー動作回数書き込み要求 */
					}
				}
			}
			break;
		
		case cMD_STEP04:	/* ホッパー劣化状態クリア完了 */
			/* 3秒経過でホッパー劣化状態表示 */
			if( gTmMode == 0 )
			{
				gModeStep = cMD_STEP01;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdHopperChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	ホッパー動作回数動作処理							*
************************************************************************/
void pMdHopperChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode = cMD_TOP;	/* 最初のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			break;
		
		case cMD_STEP01:	/* ホッパー動作回数(上位)表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW4スイッチでホッパー動作回数(下位)表示 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP02;
			}
			break;
		
		case cMD_STEP02:	/* ホッパー動作回数(下位)表示 */
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			/* SW4スイッチでホッパー動作回数(上位)表示 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}
/* gA01_03<E> */


/************************************************************************
*	関数名		:	pMdLedTest()										*
*---------------:-------------------------------------------------------*
*	機能		:	LEDテスト動作処理									*
************************************************************************/
void pMdLedTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gTmMode = cTM_LED_TEST;		/* LEDテスト切り替え時間設定 */
				gModeSubStep = 0;
			}
			break;
		
		case cMD_STEP01:	/* テスト中 */
			/* SW2スイッチでテスト終了 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			else
			{
				/* LEDテスト切り替え時間経過毎に表示切り替え */
				if( gTmMode == 0 )
				{
					gTmMode = cTM_LED_TEST;
					gModeSubStep++;
					if( gModeSubStep > 15 )
					{
						gModeSubStep = 0;
					}
				}
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdSwTest()											*
*---------------:-------------------------------------------------------*
*	機能		:	スイッチテスト動作処理								*
************************************************************************/
void pMdSwTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gDataWork[0] = 0;	/* スイッチ状態クリア */
				gDataWork[1] = 0;
				gDataWork[2] = 0;
				gDataWork[3] = 0;
			}
			break;
		
		case cMD_STEP01:	/* テスト中 */
			/* SW2スイッチでスイッチテスト終了時間設定 */
			if( gfKeySW2 == 1 )
			{
				gTmMode = cTM_SW_TEST_RET;
			}
			/* SW2スイッチ長押し中に2秒経過でテスト終了 */
			else if( gfDKeySW2 == 1 && gTmMode == 0 )
			{
				gModeStep = cMD_STEP00;
			}
			else
			{
				/* SW2スイッチなら1桁目上点灯 */
				if( gfKeySW2 == 1 || gfDKeySW2 == 1 )
				{
					gDataWork[0] |= 0x01;
				}
				else
				{
					gDataWork[0] &= ~0x01;
				}
				
				/* SW3スイッチなら2桁目上点灯 */
				if( gfKeySW3 == 1 || gfDKeySW3 == 1 )
				{
					gDataWork[0] |= 0x02;
				}
				else
				{
					gDataWork[0] &= ~0x02;
				}
				
				/* SW4スイッチなら3桁目上点灯 */
				if( gfKeySW4 == 1 || gfDKeySW4 == 1 )
				{
					gDataWork[0] |= 0x04;
				}
				else
				{
					gDataWork[0] &= ~0x04;
				}
				
				/* SW5スイッチなら4桁目上点灯 */
				if( gfKeySW5 == 1 || gfDKeySW5 == 1 )
				{
					gDataWork[0] |= 0x08;
				}
				else
				{
					gDataWork[0] &= ~0x08;
				}
				
				/* 両替スイッチなら1桁目下点灯 */
				if( gfCHANGE_SW == 0 )
				{
					gDataWork[0] |= 0x10;
				}
				else
				{
					gDataWork[0] &= ~0x10;
				}
				
				/* 販売スイッチ1なら2桁目下点灯 */
				if( gfSALE_SW1 == 0 )
				{
					gDataWork[0] |= 0x20;
				}
				else
				{
					gDataWork[0] &= ~0x20;
				}
				
				/* 販売スイッチ2なら3桁目下点灯 */
				if( gfSALE_SW2 == 0 )
				{
					gDataWork[0] |= 0x40;
				}
				else
				{
					gDataWork[0] &= ~0x40;
				}
				
				/* 返却スイッチなら4桁目下点灯 */
				if( gfRETURN_SW == 0 )
				{
					gDataWork[0] |= 0x80;
				}
				else
				{
					gDataWork[0] &= ~0x80;
				}
				
				/* 両替スイッチ毎に両替スイッチ表示切り替え */
				if( gfChangeSW == 1 )
				{
					gfChangeSW = 0;
					
					gDataWork[1]++;
					if( gDataWork[1] > 1 )
					{
						gDataWork[1] = 0;
					}
				}
				
				/* 販売スイッチ1毎に販売スイッチ1表示切り替え */
				if( gfSaleSW1 == 1 )
				{
					gfSaleSW1 = 0;
					
					gDataWork[2]++;
					if( gDataWork[2] > 2 )
					{
						gDataWork[2] = 0;
					}
				}
				
				/* 販売スイッチ2毎に販売スイッチ2表示切り替え */
				if( gfSaleSW2 == 1 )
				{
					gfSaleSW2 = 0;
					
					gDataWork[3]++;
					if( gDataWork[3] > 2 )
					{
						gDataWork[3] = 0;
					}
				}
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdPrinTest()										*
*---------------:-------------------------------------------------------*
*	機能		:	プリンター通信テスト動作処理						*
************************************************************************/
void pMdPrinTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gDataWork[0] = 0x00;	/* テストデータ(00～FF) */
				gDataWork[1] = 0;		/* 結果表示用クリア */
				gfRxEnd = 0;			/* 受信完了クリア */
				
				/* データ送信 */
				gPrinCom.TX_buf[0] = gDataWork[0];	/* 送信データ設定 */
				gPrinCom.TX_size = 1;				/* 送信データサイズ設定 */
				gPrinCom.Error = 0;					/* 通信エラークリア */
				gPrinCom.TX_ptr = 0;				/* 送信データ位置クリア */
				gPrinCom.Timer = cTM_PRINCOM_TIME;	/* 通信タイマー開始 */
				
/* A202_02<S> */
				pPrinterBaudRate();		/* プリンターボーレート設定 */
/* A202_02<E> */
				SCI5.SCR.BIT.TIE = 1;	/* 送信割り込み許可 */
				SCI5.SCR.BIT.TE = 1;
				PORTA.PMR.BIT.B4 = 1;
				IEN(SCI5, TXI5) = 1;
			}
			break;
		
		case cMD_STEP01:	/* テスト中 */
			/* 通信タイマー経過中なら受信チェック */
			if( gPrinCom.Timer > 0 )
			{
				/* 受信エラーありならNG終了 */
				if( gPrinCom.Error != 0 )
				{
					gModeStep = cMD_STEP03;
				}
				else
				{
					/* 受信完了なら値チェック */
					if( gfRxEnd == 1 )
					{
						gfRxEnd = 0;	/* 受信完了クリア */
						
						/* 受信データ=送信データなら送信データ更新 */
						if( gPrinCom.RX_buf == gDataWork[0] )
						{
							/* テストデータ一周(0x00)でテスト完了 */
							gDataWork[0]++;		/* テストデータ更新 */
							if( gDataWork[0] == 0x00 )
							{
								gModeStep = cMD_STEP03;
							}
							else
							{
								gModeStep = cMD_STEP02;
								gTmPrinWait = cTM_PRIN_WAIT;
							}
						}
						else
						{
							gModeStep = cMD_STEP03;
							gPrinCom.Error = 1;		/* 受信データNGエラー */
						}
					}
				}
			}
			else
			{
				gModeStep = cMD_STEP03;
				gPrinCom.Error = 1;			/* 受信タイムアウトエラー */
			}
			break;
		
		case cMD_STEP02:	/* データ送信 */
			/* 遅延時間経過ならデータ送信 */
			if( gTmPrinWait == 0 )
			{
				gModeStep = cMD_STEP01;
				
				gPrinCom.TX_buf[0] = gDataWork[0];	/* 送信データ設定 */
				gPrinCom.TX_size = 1;				/* 送信データサイズ設定 */
				gPrinCom.TX_ptr = 0;				/* 送信データ位置クリア */
				gPrinCom.Timer = cTM_PRINCOM_TIME;	/* 通信タイマー開始 */
				
				SCI5.SCR.BIT.TIE = 1;	/* 送信割り込み許可 */
				SCI5.SCR.BIT.TE = 1;
				PORTA.PMR.BIT.B4 = 1;
				IEN(SCI5, TXI5) = 1;
			}
			break;
		
		case cMD_STEP03:	/* 結果表示 */
			/* SW2スイッチでテスト終了 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			
			/* 受信エラー,タイムアウトエラーならNG表示 */
			if( gPrinCom.Error != 0 )
			{
				gDataWork[1] = 1;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdPcTest()											*
*---------------:-------------------------------------------------------*
*	機能		:	外部通信テスト動作処理								*
************************************************************************/
void pMdPcTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode++;	/* 次のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gDataWork[0] = 0x00;	/* テストデータ(00～FF) */
				gDataWork[1] = 0;		/* 結果表示用クリア */
				gfPcRxEnd = 0;			/* 受信完了クリア */
				
				/* データ送信 */
				gPcCom.TX_buf[0] = gDataWork[0];	/* 送信データ設定 */
				gPcCom.TX_size = 1;					/* 送信データサイズ設定 */
				gPcCom.Error = 0;					/* 通信エラークリア */
				gPcCom.TX_ptr = 0;					/* 送信データ位置クリア */
				gPcCom.Timer = cTM_PCCOM_TIME;		/* 通信タイマー開始 */
				
				SCI6.SCR.BIT.TIE = 1;	/* 送信割り込み許可 */
				SCI6.SCR.BIT.TE = 1;
				PORTB.PMR.BIT.B1 = 1;
				IEN(SCI6, TXI6) = 1;
			}
			break;
		
		case cMD_STEP01:	/* テスト中 */
			/* 通信タイマー経過中なら受信チェック */
			if( gPcCom.Timer > 0 )
			{
				/* 受信エラーありならNG終了 */
				if( gPcCom.Error != 0 )
				{
					gModeStep = cMD_STEP03;
				}
				else
				{
					/* 受信完了なら値チェック */
					if( gfPcRxEnd == 1 )
					{
						gfPcRxEnd = 0;	/* 受信完了クリア */
						
						/* 受信データ=送信データなら送信データ更新 */
						if( gPcCom.RX_buf[0] == gDataWork[0] )
						{
							/* テストデータ一周(0x00)でテスト完了 */
							gDataWork[0]++;		/* テストデータ更新 */
							if( gDataWork[0] == 0x00 )
							{
								gModeStep = cMD_STEP03;
							}
							else
							{
								gModeStep = cMD_STEP02;
								gTmPcWait = cTM_PC_WAIT;
							}
						}
						else
						{
							gModeStep = cMD_STEP03;
							gPcCom.Error = 1;		/* 受信データNGエラー */
						}
					}
				}
			}
			else
			{
				gModeStep = cMD_STEP03;
				gPcCom.Error = 1;			/* 受信タイムアウトエラー */
			}
			break;
		
		case cMD_STEP02:	/* データ送信 */
			/* 遅延時間経過ならデータ送信 */
			if( gTmPcWait == 0 )
			{
				gModeStep = cMD_STEP01;
				
				gPcCom.TX_buf[0] = gDataWork[0];	/* 送信データ設定 */
				gPcCom.TX_size = 1;					/* 送信データサイズ設定 */
				gPcCom.TX_ptr = 0;					/* 送信データ位置クリア */
				gPcCom.Timer = cTM_PCCOM_TIME;		/* 通信タイマー開始 */
				
				SCI6.SCR.BIT.TIE = 1;	/* 送信割り込み許可 */
				SCI6.SCR.BIT.TE = 1;
				PORTB.PMR.BIT.B1 = 1;
				IEN(SCI6, TXI6) = 1;
			}
			break;
		
		case cMD_STEP03:	/* 結果表示 */
			/* SW2スイッチでテスト終了 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			
			/* 受信エラー,タイムアウトエラーならNG表示 */
			if( gPcCom.Error != 0 )
			{
				gDataWork[1] = 1;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pMdEepromTest()										*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROMテスト動作処理								*
************************************************************************/
void pMdEepromTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			/* SW2スイッチでモード選択 */
			if( gfKeySW2 == 1 )
			{
				gMode = cHMD_TOP;	/* 最初のモード */
			}
			/* SW4スイッチで実行 */
			else if( gfKeySW4 == 1 )
			{
				gModeStep = cMD_STEP01;
				gDataWork[0] = 0;		/* 結果表示用クリア */
				
				/* SW5スイッチ押しながらでEEPROMクリア */
				if( gfDKeySW5 == 1 )
				{
					gfErmAllCl = 1;		/* EEPROMクリア要求 */
				}
				else
				{
					gfErmTest = 1;		/* EEPROMテスト要求 */
				}
				
				/* 前回EEPROM読み書き失敗ならEEPROM通信初期化 */
				if( gfEepromTrbl == 1 )
				{
					gfEepromTrbl = 0;	/* 設定エラークリア */
					RIIC0_init();		/* EEPROM通信設定 */
				}
			}
			break;
		
		case cMD_STEP01:	/* テスト中 */
			/* 書き込み要求なしならテスト完了 */
/* A200_02,A200_04<S> */
//			if( gEepromCtrl == 0 && gEepromWriteReq == 0 && gEepromReqNo == cNO_IDLE )
			if( gEepromCtrl == 0 && gEepromWriteReq == 0 && gEepromWriteReq2 == 0 && gEepromReqNo == cNO_IDLE )
/* A200_02,A200_04<E> */
			{
				gModeStep = cMD_STEP02;
				
				/* EEPROM読み書き失敗なら失敗表示 */
				if( gfEepromTrbl == 1 )
				{
					gDataWork[0] = 1;
				}
			}
			break;
		
		case cMD_STEP02:	/* 結果表示 */
			/* SW2スイッチでテスト終了 */
			if( gfKeySW2 == 1 )
			{
				gModeStep = cMD_STEP00;
			}
			break;
		
		default:
			pToReset();		/* モードステップRAM破損 */
			break;
	}
}


/************************************************************************
*	関数名		:	pToReset()											*
*---------------:-------------------------------------------------------*
*	機能		:	モード制御RAM破壊時安全処理							*
************************************************************************/
void pToReset( void )
{
	gMode = cMD_OVER;
	gModeStep = cMD_STEP_OVER;
	
	/* ソフトウェアリセット */
	SYSTEM.PRCR.WORD = 0xA502;	/* レジスタ書き込み許可 */
	SYSTEM.SWRR = 0xA501;		/* ソフトウェアリセット */
	SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
}


/************************************************************************
*	関数名		:	pGetMaxDay()										*
*---------------:-------------------------------------------------------*
*	機能		:	最大日付算出処理									*
************************************************************************/
unsigned char pGetMaxDay( unsigned short year, unsigned char month )
{
	unsigned char	day;
	
	year = (((year >> 4) * 10) & 0x000f) + (year & 0x000f);
	
	switch( month )
	{
		case 0x01:
		case 0x03:
		case 0x05:
		case 0x07:
		case 0x08:
		case 0x10:
		case 0x12:
			day = 0x31;
			break;
		
		case 0x02:
			if( (year % 4) == 0 )
			{
				day = 0x29;
			}
			else
			{
				day = 0x28;
			}
			break;
		
		case 0x04:
		case 0x06:
		case 0x09:
		case 0x11:
			day = 0x30;
			break;
	}
	return day;
}


/************************************************************************
*	関数名		:	pRtcRead()											*
*---------------:-------------------------------------------------------*
*	機能		:	RTC読み込み処理										*
************************************************************************/
void pRtcRead( ST_CLOCK *clock )
{
	unsigned char	md;
	
	IEN(RTC, CUP) = 0;		/* ICU桁上げ割り込み要求禁止 */
	RTC.RCR1.BIT.CIE = 1;	/* RTC桁上げ割り込み要求許可 */
	
	while( 1 )
	{
		IR(RTC, CUP) = 0;	/* 桁上げフラグ 0 */
		
		clock->Second = RTC.RSECCNT.BYTE & 0x7f;	/* 秒読み込み */
		clock->Minits = RTC.RMINCNT.BYTE & 0x7f;	/* 分読み込み */
		clock->Hour = RTC.RHRCNT.BYTE & 0x3f;	/* 時読み込み */
		clock->Week = RTC.RWKCNT.BYTE & 0x07;	/* 曜日読み込み(使用しない) */
		clock->Day = RTC.RDAYCNT.BYTE & 0x3f;	/* 日読み込み */
		clock->Month = RTC.RMONCNT.BYTE & 0x1f;	/* 月読み込み */
		clock->Year = RTC.RYRCNT.WORD & 0x00ff;	/* 年読み込み */
		
		/* 桁上げフラグ=1なら再読み込み */
		if( IR(RTC, CUP) == 0 )
		{
			break;
		}
	}
	
	/* 読み込み値が範囲外ならエラー*/
	md = pGetMaxDay(clock->Year, clock->Month);
	if( (clock->Second & 0xf0) > 0x50 ||		/* 秒 0x00～0x59 */
		(clock->Second & 0x0f) > 0x09 ||
		(clock->Minits & 0xf0) > 0x50 ||		/* 分 0x00～0x59 */
		(clock->Minits & 0x0f) > 0x09 ||
		(clock->Hour & 0xf0) > 0x20 ||			/* 時 0x00～0x23 */
		((clock->Hour & 0xf0) < 0x20 && (clock->Hour & 0x0f) > 0x09) ||
		((clock->Hour & 0xf0) == 0x20 && (clock->Hour & 0x0f) > 0x03) ||
		clock->Week > 0x06 ||					/* 曜日 0x00～0x06 */
		(clock->Day & 0xf0) > (md & 0xf0) ||	/* 日 0x01～0x28,0x29,0x30,0x31(暦による) */
		((clock->Day & 0xf0) < (md & 0xf0) && (clock->Day & 0x0f) > 0x09) ||
		((clock->Day & 0xf0) == (md & 0xf0) && (clock->Day & 0x0f) > (md & 0x0f)) ||
		clock->Day < 0x01 ||
		(clock->Month & 0xf0) > 0x10 ||			/* 月 0x01～0x12 */
		((clock->Month & 0xf0) < 0x10 && (clock->Month & 0x0f) > 0x09) ||
		((clock->Month & 0xf0) == 0x10 && (clock->Month & 0x0f) > 0x02) ||
		clock->Month < 0x01 ||
		(clock->Year & 0x00f0) > 0x0090 ||		/* 年 0x0000～0x0099 */
		(clock->Year & 0x000f) > 0x0009 )
	{
		gfRtcTrbl = 1;	/* 時計エラー(RTC読み込み失敗) */
	}
	
	/* 24時間モードでなければエラー */
	if( RTC.RCR2.BIT.HR24 == 0 )
	{
		gfRtcTrbl = 1;	/* 時計エラー(24時間モード未設定) */
	}
	
	/* エラーならRTC停止 */
	if( gfRtcTrbl == 1 )
	{
		/* RTC停止 */
		RTC.RCR2.BYTE &= 0x40;
		while( 0 != RTC.RCR2.BIT.START )
		{
			nop();	/* Confirm that the written value can be read correctly. */
		}
	}
}
