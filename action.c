/************************************************************************
*	ファイル名	:	action.c											*
*---------------:-------------------------------------------------------*
*	機能		:	動作開始処理ソースファイル							*
************************************************************************/
#include "allinc.h"


/************************************************************************
*	関数名		:	mAction()											*
*---------------:-------------------------------------------------------*
*	機能		:	動作開始メイン処理									*
************************************************************************/
void mAction( void )
{
	unsigned char	inh[3];
	
	/* 通常モードなら処理 */
	if( gfMode == 0 )
	{
/* A200_02<S> */
		/* エラー表示あり(前バージョン同様) */
		if( gErrDisp == 1 )
		{
/* A200_02<E> */
		/* 入金待ちチェック */
		if( gTmMoneyRun == 0 &&				/* 入金待機タイマー経過 */
			gfBillInit == 1 &&				/* 紙幣識別機初期処理完了 */
			gfBillAllRx == 0 &&				/* 紙幣識別機データ全受信 */
			gfChange == 0 &&				/* 両替動作停止中 */
			gfSale == 0 &&					/* 販売動作停止中 */
			gfReturn == 0 &&				/* つり銭返却停止中 */
			gfPulse == 0 &&					/* 外部パルス停止中 */
			gfPcCom == 0 &&					/* 外部通信払い出し停止中 */
			gfRETURN_SW == 1 &&				/* 返却スイッチなし */
			gModeStep == cMD_STEP00 )		/* 待機中 */
		{
			/* 入金中なら金種毎に禁止 */
			if( gMoneyIn > 0 )
			{
				/* 一時格納入金禁止状態クリア(許可) */
				inh[0] = 1;
				inh[1] = 1;
				inh[2] = 1;
				
				/* 禁止LED点灯条件 */
				/* エラーにより禁止 */
				if( gfEepromTrbl == 1 ||	/* 設定エラー */
					gfRtcTrbl == 1 ||		/* 時計エラー */
					gfDoorOpen == 1 )		/* 扉こじ開け */
				{
					inh[0] = 0;				/* 紙幣入金禁止 */
					inh[1] = 0;				/* 100円入金禁止 */
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				if( gfBillCon == 1 ||		/* 紙幣識別機コネクタ抜け */
					gfBillFull == 1 ||		/* 紙幣満タン */
					gfBillTrbl == 1 )		/* 紙幣識別機エラー */
				{
					inh[0] = 0;				/* 紙幣入金禁止 */
				}
				
				if( gfCoinCon == 1 ||		/* 硬貨選別機コネクタ抜け */
					gfCoinTrbl == 1 )		/* 硬貨選別機エラー */
				{
					inh[1] = 0;				/* 100円入金禁止 */
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				if( gf500Full == 1 )		/* 500円硬貨満タン */
				{
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				if( (gfITEM1_ON == 1 && gfITEM2_ON == 1) ||	/* 全商品なし(商品売り切れは片方売り切れでも発生する為) */
					gfItemTrbl == 1 )						/* 商品送り出し機エラー */
				{
					inh[1] = 0;				/* 100円入金禁止 */
				}
				
				/* 入金金額により禁止 */
				if( (gMoneyIn+1) > gMoneyMax )
				{
					inh[0] = 0;				/* 紙幣入金禁止 */
					inh[1] = 0;				/* 100円入金禁止 */
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				if( (gMoneyIn+5) > gMoneyMax )
				{
					inh[0] = 0;				/* 紙幣入金禁止 */
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				if( (gMoneyIn+10) > gMoneyMax )
				{
					inh[0] = 0;				/* 紙幣入金禁止 */
				}
				
				/* 紙幣識別機動作中なら硬貨禁止 */
				if( (gBillState1 & 0xe0) != 0 )
				{
					inh[1] = 0;				/* 100円入金禁止 */
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				/* 入金状態更新 */
				gfBillInh = inh[0];
				goCOIN_100_BLK = inh[1];
				goCOIN_500_BLK = inh[2];
			}
			else
			{
				/* 待機中なら全金種禁止 */
				if( gSetClear == 0 ||				/* 出荷状態 */
					(gErrStatus & ~cERR_ITEM) > 0 )	/* エラー発生中(商品売り切れ,商品送り出し機エラー以外) */
				{
					/* 入金禁止 */
					gfBillInh = 0;			/* 紙幣入金禁止 */
					goCOIN_100_BLK = 0;		/* 100円入金禁止 */
					goCOIN_500_BLK = 0;		/* 500円入金禁止 */
				}
				else if( (gfITEM1_ON == 1 && gfITEM2_ON == 1) || gfItemTrbl == 1 )	/* 全商品なし(商品売り切れは片方売り切れでも発生する為),商品送り出し機エラー */
				{
					/* 100円以外入金待ち */
					gfBillInh = 1;			/* 紙幣入金許可 */
					goCOIN_100_BLK = 0;		/* 100円入金禁止 */
					goCOIN_500_BLK = 1;		/* 500円入金許可 */
				}
				else
				{
					/* 入金待ち */
					gfBillInh = 1;			/* 紙幣入金許可 */
					goCOIN_100_BLK = 1;		/* 100円入金許可 */
					goCOIN_500_BLK = 1;		/* 500円入金許可 */
				}
			}
		}
		else
		{
			/* 入金禁止 */
			gfBillInh = 0;			/* 紙幣入金禁止 */
			goCOIN_100_BLK = 0;		/* 100円入金禁止 */
			goCOIN_500_BLK = 0;		/* 500円入金禁止 */
		}
/* A200_02<S> */
		}
		/* エラー表示なし(仕様追加分) */
		else if( gErrDisp == 0 )
		{
			/* 入金待ちチェック */
			if( gSetClear == 1 &&				/* 出荷状態解除 */
				gTmMoneyRun == 0 &&				/* 入金待機タイマー経過 */
				gfChange == 0 &&				/* 両替動作停止中 */
				gfSale == 0 &&					/* 販売動作停止中 */
				gfReturn == 0 &&				/* つり銭返却停止中 */
				gfPulse == 0 &&					/* 外部パルス停止中 */
				gfPcCom == 0 &&					/* 外部通信払い出し停止中 */
				gfRETURN_SW == 1 &&				/* 返却スイッチなし */
				gTmErrDisp == 0 &&				/* エラー表示時間なし */
				gModeStep == cMD_STEP00 )		/* 待機中 */
			{
				/* 一時格納入金禁止状態クリア(許可) */
				inh[0] = 1;
				inh[1] = 1;
				inh[2] = 1;
				
				/* エラーにより禁止 */
				if( gfEepromTrbl == 1 ||	/* 設定エラー */
					gfRtcTrbl == 1 ||		/* 時計エラー */
					gfDoorOpen == 1 ||		/* 扉こじ開け */
					gfHopperTrbl == 1 )		/* 硬貨払い出し機エラー */
				{
					inh[0] = 0;				/* 紙幣入金禁止 */
					inh[1] = 0;				/* 100円入金禁止 */
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				if( gfBillCon == 1 ||		/* 紙幣識別機コネクタ抜け */
					gfBillFull == 1 ||		/* 紙幣満タン */
					gfBillTrbl == 1 )		/* 紙幣識別機エラー */
				{
					inh[0] = 0;				/* 紙幣入金禁止 */
				}
				
				if( gfCoinCon == 1 ||		/* 硬貨選別機コネクタ抜け */
					gfCoinTrbl == 1 )		/* 硬貨選別機エラー */
				{
					inh[1] = 0;				/* 100円入金禁止 */
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				if( gf500Full == 1 )		/* 500円硬貨満タン */
				{
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				if( gf100Emp == 1 )			/* 100円硬貨切れ */
				{
					inh[0] = 0;				/* 紙幣入金禁止 */
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				if( (gfITEM1_ON == 1 && gfITEM2_ON == 1) ||	/* 全商品なし(商品売り切れは片方売り切れでも発生する為) */
					gfItemTrbl == 1 )						/* 商品送り出し機エラー */
				{
					inh[1] = 0;				/* 100円入金禁止 */
				}
				
				/* 入金金額により禁止 */
				if( (gMoneyIn+1) > gMoneyMax )
				{
					inh[0] = 0;				/* 紙幣入金禁止 */
					inh[1] = 0;				/* 100円入金禁止 */
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				if( (gMoneyIn+5) > gMoneyMax )
				{
					inh[0] = 0;				/* 紙幣入金禁止 */
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				if( (gMoneyIn+10) > gMoneyMax )
				{
					inh[0] = 0;				/* 紙幣入金禁止 */
				}
				
				/* 紙幣識別機動作中なら硬貨禁止 */
				if( (gBillState1 & 0xe0) != 0 )
				{
					inh[1] = 0;				/* 100円入金禁止 */
					inh[2] = 0;				/* 500円入金禁止 */
				}
				
				/* 紙幣識別機初期処理未完了か全データ未受信なら紙幣禁止 */
				if( !(gfBillInit == 1 && gfBillAllRx == 0) )
				{
					inh[0] = 0;				/* 紙幣入金禁止 */
				}
				
				/* 入金中ではない,紙幣識別機待機中ならエラー表示判断 */
				if( gMoneyIn == 0 && (gBillState1 & 0xe0) == 0 )
				{
					/* 全金種禁止ならエラー表示 */
					if( inh[0] == 0 && inh[1] == 0 && inh[2] == 0 )
					{
						gAllMnyInh = 1;
					}
					else
					{
						gAllMnyInh = 0;
					}
				}
				
				/* 入金状態更新 */
				gfBillInh = inh[0];
				goCOIN_100_BLK = inh[1];
				goCOIN_500_BLK = inh[2];
			}
			else
			{
				/* 入金禁止 */
				gfBillInh = 0;			/* 紙幣入金禁止 */
				goCOIN_100_BLK = 0;		/* 100円入金禁止 */
				goCOIN_500_BLK = 0;		/* 500円入金禁止 */
			}
		}
/* A200_02<E> */
		
		/* 入金確認 */
		/* 1000円入金 */
		if( gfBill1000In == 1 )
		{
			gfBill1000In = 0;
			gTmReturn = cTM_RETURN;		/* つり銭返却待ち時間設定 */
			
			gBill++;			/* 計算用入金枚数更新 */
			gMoneyIn += 10;		/* 入金金額更新 */
		}
		
		/* 100円入金 */
		if( gfCoin100In == 1 )
		{
			gfCoin100In = 0;
			gTmReturn = cTM_RETURN;		/* つり銭返却待ち時間設定 */
			
			gCoin100Counter++;	/* 100円入金トータル枚数更新 */
			/* 9999超えなら10000減算 */
			if( gCoin100Counter > 9999 )
			{
				gCoin100Counter -= 10000;
			}
			gfErm100In = 1;		/* 100円入金トータル枚数書き込み要求 */
			
			gCoin1++;			/* 計算用入金枚数更新 */
			gMoneyIn += 1;		/* 入金金額更新 */
		}
		
		/* 500円入金 */
		if( gfCoin500In == 1 )
		{
			gfCoin500In = 0;
			gTmReturn = cTM_RETURN;		/* つり銭返却待ち時間設定 */
			
			gCoin500Counter++;	/* 500円入金トータル枚数更新 */
			/* 9999超えなら10000減算 */
			if( gCoin500Counter > 9999 )
			{
				gCoin500Counter -= 10000;
			}
			gfErm500In = 1;		/* 500円入金トータル枚数書き込み要求 */
			
			gCoin5++;			/* 計算用入金枚数更新 */
			gMoneyIn += 5;		/* 入金金額更新 */
		}
		
		/* 入金中なら動作確認 */
		if( gMoneyIn > 0 )
		{
			/* 動作中ではない,紙幣識別機待機中ならエスクロ確認,入力スイッチ待ち */
			if( gfChange == 0 && gfSale == 0 && gfReturn == 0 && (gBillState1 & 0xe0) == 0 )
			{
				/* 販売動作後に1000円未満になった場合にエスクロ中なら取り込み */
				if( gfSaleCmp == 1 && gMoneyIn < 10 && gfReserve == 1 )
				{
					gfReserve = 0;	/* エスクロ状態クリア */
					
					gfBillInReq1 = 1;	/* 紙幣取り込み要求 */
					
					gBill1000Counter++;	/* 1000円入金トータル枚数更新 */
					/* 9999超えなら10000減算 */
					if( gBill1000Counter > 9999 )
					{
						gBill1000Counter -= 10000;
					}
					gfErm1000In = 1;	/* 1000円入金トータル枚数書き込み要求 */
				}
				else
				{
					/* 両替スイッチなら両替動作 */
					if( gfChangeSW == 1 )
					{
						gfChangeSW = 0;
						
						/* 入金が1000円か500円,入金1000円以下,販売動作前なら両替開始 */
						if( (gBill > 0 || gCoin5 > 0) && gMoneyIn <= 10 && gfSaleCmp == 0 )
						{
							gfChange = 1;	/* 両替動作 */
							
							/* 入金金額分払い出し */
							gCoinOut = gMoneyIn;
							gHopperCtrl = pHopperCtrl0;
							
							gMoneyIn = 0;		/* 入金金額クリア */
						}
					}
					/* 販売スイッチ1なら商品送り出し状態確認 */
					else if( gfSaleSW1 == 1 )
					{
						gfSaleSW1 = 0;
						
						/* 残金返却なしならつり銭返却待ち時間設定 */
						if( gMoneyRtn == 0 )
						{
							gTmReturn = cTM_RETURN;		/* つり銭返却待ち時間設定 */
						}
						else
						{
							gTmReturn = 0;
						}
						
						/* 商品送り出し停止,商品1在庫あり,販売金額1超え,商品送り出し機エラーなしで商品送り出し */
						if( gItemCtrl == 0 && gfITEM1_ON == 0 && gMoneyIn >= gPrice1 && gfItemTrbl == 0 )
						{
							gfSale = 1;		/* 販売動作 */
							
							goITEM1_SEL = 0;
							goITEM2_SEL = 1;
							
							gItemOut = gCount1;
							gItemCtrl = pItemCtrl0;
						}
					}
					/* 販売スイッチ2なら商品送り出し状態確認 */
					else if( gfSaleSW2 == 1 )
					{
						gfSaleSW2 = 0;
						
						/* 残金返却なしならつり銭返却待ち時間設定 */
						if( gMoneyRtn == 0 )
						{
							gTmReturn = cTM_RETURN;		/* つり銭返却待ち時間設定 */
						}
						else
						{
							gTmReturn = 0;
						}
						
						/* 商品送り出し停止,商品2在庫あり,販売金額2,商品送り出し機エラーなしで商品送り出し */
						if( gItemCtrl == 0 && gfITEM2_ON == 0 && gMoneyIn >= gPrice2 && gfItemTrbl == 0 )
						{
							gfSale = 1;		/* 販売動作 */
							
							goITEM1_SEL = 1;
							goITEM2_SEL = 0;
							
							gItemOut = gCount2;
							gItemCtrl = pItemCtrl0;
						}
					}
					/* 返却スイッチかつり銭返却待ち時間経過なら返却動作 */
					else if( gfReturnSW == 1 || gTmReturn == 0 )
					{
						gfReturnSW = 0;
						
						gfReturn = 1;	/* つり銭返却動作 */
						
						/* エスクロ中なら1000円分減算 */
						if( gfReserve == 1 )
						{
							gCoinOut = gMoneyIn - 10;
							gMoneyIn -= 10;		/* 入金金額更新 */
						}
						else
						{
							gCoinOut = gMoneyIn;
							gMoneyIn = 0;		/* 入金金額クリア */
						}
						
						/* 差額分あれば100円払い出し */
						if( gCoinOut > 0 )
						{
							gHopperCtrl = pHopperCtrl0;
						}
					}
				}
			}
		}
		else
		{
			/* 入金金額なしで計算用入金枚数クリア */
			gBill = 0;
			gCoin5 = 0;
			gCoin1 = 0;
			
			gfSaleCmp = 0;	/* 販売動作完了状態クリア */
			
			/* 待機中にエスクロ中なら取り込み */
			if( gfChange == 0 && gfSale == 0 && gfReturn == 0 && gfReserve == 1 )
			{
				gfReserve = 0;	/* エスクロ状態クリア */
				
				gfBillInReq1 = 1;	/* 紙幣取り込み要求 */
				
				gBill1000Counter++;	/* 1000円入金トータル枚数更新 */
				/* 9999超えなら10000減算 */
				if( gBill1000Counter > 9999 )
				{
					gBill1000Counter -= 10000;
				}
				gfErm1000In = 1;	/* 1000円入金トータル枚数書き込み要求 */
			}
		}
	}
}
