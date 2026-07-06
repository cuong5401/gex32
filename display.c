/************************************************************************
*	ファイル名	:	display.c											*
*---------------:-------------------------------------------------------*
*	機能		:	表示処理ソースファイル								*
************************************************************************/
#include "allinc.h"

/* 数字表示データテーブル */
const unsigned char tNoData[16] = {cSG_0,cSG_1,cSG_2,cSG_3,cSG_4,cSG_5,cSG_6,cSG_7,cSG_8,cSG_9,cSG_A,cSG_B,cSG_C,cSG_D,cSG_E,cSG_F};

/* 表示データテーブル */
const unsigned char tModeTable[][4] = {
	{cSG_BAR,cSG_SPS,cSG_1  ,cSG_BAR},		/* 時計設定 */
	{cSG_BAR,cSG_SPS,cSG_2  ,cSG_BAR},		/* 機械№設定 */
	{cSG_BAR,cSG_SPS,cSG_3  ,cSG_BAR},		/* 販売金額設定 */
	{cSG_BAR,cSG_SPS,cSG_4  ,cSG_BAR},		/* 販売個数設定 */
	{cSG_BAR,cSG_SPS,cSG_5  ,cSG_BAR},		/* 残金返却設定 */
	{cSG_BAR,cSG_SPS,cSG_6  ,cSG_BAR},		/* 入金テスト */
	{cSG_BAR,cSG_SPS,cSG_7  ,cSG_BAR},		/* 硬貨払い出しテスト */
	{cSG_BAR,cSG_SPS,cSG_8  ,cSG_BAR},		/* 商品送り出しテスト */
	{cSG_BAR,cSG_SPS,cSG_9  ,cSG_BAR},		/* 両替回数 */
	{cSG_BAR,cSG_1  ,cSG_0  ,cSG_BAR},		/* 販売回数 */
	{cSG_BAR,cSG_1  ,cSG_1  ,cSG_BAR},		/* 販売個数 */
	{cSG_BAR,cSG_1  ,cSG_2  ,cSG_BAR},		/* つり銭返却回数 */
	{cSG_BAR,cSG_1  ,cSG_3  ,cSG_BAR},		/* 入金枚数 */
	{cSG_BAR,cSG_1  ,cSG_4  ,cSG_BAR},		/* 硬貨払い出し枚数 */
	{cSG_BAR,cSG_1  ,cSG_5  ,cSG_BAR},		/* 外部パルス入力回数 */
	{cSG_BAR,cSG_1  ,cSG_6  ,cSG_BAR},		/* エラー表示設定 */	/* A200_02 */
	{cSG_BAR,cSG_1  ,cSG_7  ,cSG_BAR},		/* 硬貨回収 */	/* A200_03 */
	{cSG_BAR,cSG_1  ,cSG_8  ,cSG_BAR},		/* 売上払い出し */	/* A200_04 */
	{cSG_BAR,cSG_1  ,cSG_9  ,cSG_BAR},		/* プリンター設定 */	/* A202_02 */
/* gA01_03<S> */
	{cSG_BAR,cSG_2  ,cSG_0  ,cSG_BAR},		/* ホッパーメンテナンス */
	{cSG_BAR,cSG_2  ,cSG_1  ,cSG_BAR},		/* ホッパー動作回数 */
/* gA01_03<E> */
	
	{cSG_H  ,cSG_BAR,cSG_1  ,cSG_BAR},		/* LEDテスト */
	{cSG_H  ,cSG_BAR,cSG_2  ,cSG_BAR},		/* スイッチテスト */
	{cSG_H  ,cSG_BAR,cSG_3  ,cSG_BAR},		/* センサーテスト */
	{cSG_H  ,cSG_BAR,cSG_4  ,cSG_BAR},		/* プリンター通信テスト */
	{cSG_H  ,cSG_BAR,cSG_5  ,cSG_BAR}		/* EEPROMテスト */
};

const unsigned char tSetClear[] =	{cSG_SPS,cSG_SPS,cSG_C,cSG_L};	/* 出荷状態 */

const unsigned char tItem1[] =		{cSG_SPS,cSG_SPS,cSG_SPS,cSG_1 | cSG_DOT};	/* 商品1選択 */
const unsigned char tItem2[] =		{cSG_SPS,cSG_SPS,cSG_SPS,cSG_2 | cSG_DOT};	/* 商品2選択 */

const unsigned char tOn[] =			{cSG_SPS,cSG_SPS,cSG_O  ,cSG_N  };	/* ON */
const unsigned char tOff[] =		{cSG_SPS,cSG_O  ,cSG_F  ,cSG_F  };	/* OFF */

const unsigned char t100[] =		{cSG_SPS,cSG_1,cSG_0,cSG_0 | cSG_DOT};		/* 100円選択 */
const unsigned char t500[] =		{cSG_SPS,cSG_5,cSG_0,cSG_0 | cSG_DOT};		/* 500円選択 */
const unsigned char t1000[] =		{cSG_1,cSG_0,cSG_0,cSG_0 | cSG_DOT};		/* 1000円選択 */

const unsigned char tGood[] =		{cSG_G  ,cSG_O  ,cSG_O  ,cSG_D  };	/* 成功時 */
const unsigned char tNg[] =			{cSG_SPS,cSG_SPS,cSG_N  ,cSG_G  };	/* 失敗時 */
const unsigned char tBar[] =		{cSG_BAR,cSG_BAR,cSG_BAR,cSG_BAR};	/* 処理中 */
const unsigned char tSpace[] =		{cSG_SPS,cSG_SPS,cSG_SPS,cSG_SPS};	/* ブランク */

extern const unsigned char tErrorCode[];

const unsigned char tPrn1[] =		{cSG_P,cSG_R,cSG_N,cSG_1};	/* Prn1 */	/* A202_02 */
const unsigned char tPrn3[] =		{cSG_P,cSG_R,cSG_N,cSG_3};	/* Prn3 */	/* A202_02 */
const unsigned char tPrn4[] =		{cSG_P,cSG_R,cSG_N,cSG_4};	/* Prn4 */	/* A202_02 */

/* gA01_02<S> */
const unsigned char tHpl0[] =		{cSG_H,cSG_P,cSG_L,cSG_0};	/* HPL0 */
const unsigned char tHpl1[] =		{cSG_H,cSG_P,cSG_L,cSG_1};	/* HPL1 */
const unsigned char tHpl2[] =		{cSG_H,cSG_P,cSG_L,cSG_2};	/* HPL2 */
const unsigned char tHpl3[] =		{cSG_H,cSG_P,cSG_L,cSG_3};	/* HPL3 */

const unsigned char tClr[] =		{cSG_SPS,cSG_C,cSG_L,cSG_R};	/* CLr */
/* gA01_02<E> */
/************************************************************************
*	関数名		:	mDisplay()											*
*---------------:-------------------------------------------------------*
*	機能		:	表示メイン処理										*
************************************************************************/
void mDisplay( void )
{
	/* 更新用変数クリア */
	gBlueLEDBuf = 0;
	gRedLEDBuf = 0;
	gLD1Buf = 0;
	gLD2Buf = 0;
	gLD3Buf = 0;
	gLD4Buf = 0;
	gChangeSWSelBuf = 0;
	gSaleSW1SelBuf = 0;
	gSaleSW1SdoBuf = 0;
	gSaleSW2SelBuf = 0;
	gSaleSW2SdoBuf = 0;
	
	if( gfMode == 0 )
	{
		/* 通常モード処理 */
		pDspNormal();
	}
	else
	{
		/* メンテナンスモード処理 */
		switch( gMode )
		{
			case cMD_CLOCK_SET:		pDspClockSet();			break;	/* 時計設定 */
			case cMD_UNITNO_SET:	pDspUnitNoSet();		break;	/* 機械№設定 */
			case cMD_ITEMPRC_SET:	pDspItemPrcSet();		break;	/* 販売金額設定 */
			case cMD_ITEMCNT_SET:	pDspItemCntSet();		break;	/* 販売個数設定 */
			case cMD_MONEYRTN_SET:	pDspMoneyRtnSet();		break;	/* 残金返却設定 */
			case cMD_MONEY_TEST:	pDspMoneyTest();		break;	/* 入金テスト */
			case cMD_COINOUT_TEST:	pDspCoinOutTest();		break;	/* 硬貨払い出しテスト */
			case cMD_ITEMOUT_TEST:	pDspItemOutTest();		break;	/* 商品送り出しテスト */
			case cMD_CHANGE_CHK:	pDspChangeChk();		break;	/* 両替回数 */
			case cMD_SALE_CHK:		pDspSaleChk();			break;	/* 販売回数 */
			case cMD_ITEMOUT_CHK:	pDspItemOutChk();		break;	/* 販売個数 */
			case cMD_RETURN_CHK:	pDspReturnChk();		break;	/* つり銭返却回数 */
			case cMD_MONEY_CHK:		pDspMoneyChk();			break;	/* 入金枚数 */
			case cMD_COINOUT_CHK:	pDspCoinOutChk();		break;	/* 硬貨払い出し枚数 */
			case cMD_PULSE_CHK:		pDspPulseChk();			break;	/* 外部パルス入力回数 */
			case cMD_ERR_DISP_SET:	pDspErrDispSet();		break;	/* エラー表示設定 */	/* A200_02 */
			case cMD_COIN_COL:		pDspCoinCol();			break;	/* 硬貨回収 */	/* A200_03 */
			case cMD_SALE_OUT:		pDspSaleOut();			break;	/* 売上払い出し */	/* A200_04 */
			case cMD_PRIN_SET:		pDspPrinSet();			break;	/* プリンター設定 */	/* A202_02 */
/* gA01_03<S> */
			case cMD_HOPPER_MENT:	pDspHopperMent();		break;	/* ホッパーメンテナンス */
			case cMD_HOPPER_CHK:	pDspHopperChk();		break;	/* ホッパー動作回数 */
/* gA01_03<E> */
			
			case cMD_LED_TEST:		pDspLedTest();			break;	/* LEDテスト */
			case cMD_SW_TEST:		pDspSwTest();			break;	/* スイッチテスト */
			case cMD_PRIN_TEST:		pDspPrinTest();			break;	/* プリンター通信テスト */
			case cMD_PC_TEST:		pDspPcTest();			break;	/* 外部通信テスト */
			case cMD_EEPROM_TEST:	pDspEepromTest();		break;	/* EEPROMテスト */
			default:										break;
		}
	}
	
	/* 表示更新 */
	gBlueLED = gBlueLEDBuf;
	gRedLED = gRedLEDBuf;
	gLD1 = gLD1Buf;
	gLD2 = gLD2Buf;
	gLD3 = gLD3Buf;
	gLD4 = gLD4Buf;
	goCHANGE_SW_SEL = gChangeSWSelBuf;
	goSALE_SW1_SEL = gSaleSW1SelBuf;
	goSALE_SW1_SDO = gSaleSW1SdoBuf;
	goSALE_SW2_SEL = gSaleSW2SelBuf;
	goSALE_SW2_SDO = gSaleSW2SdoBuf;
}


/************************************************************************
*	関数名		:	pDspNormal()										*
*---------------:-------------------------------------------------------*
*	機能		:	通常動作表示処理									*
************************************************************************/
void pDspNormal( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:	/* 待機 */
			/* 出荷状態なら出荷状態表示 */
			if( gSetClear == 0 )
			{
				/* 設定エラー,時計エラーがなければ出荷状態表示(設定エラー,時計エラーが優先) */
				if( gfEepromTrbl == 0 && gfRtcTrbl == 0 )
				{
					pDspTableSet((unsigned char *)tSetClear, 1);	/* 出荷状態 */
				}
				else
				{
					pDspErr(gError);	/* エラー番号表示 */
				}
			}
			else
			{
/* A200_02<S> */
				/* エラー表示あり(前バージョン同様) */
				if( gErrDisp == 1 )
				{
/* A200_02<E> */
				/* 待機中,入金中ではない場合にエラー発生(商品売り切れ,商品送り出し機エラー以外)か商品送り出し機エラー表示タイマー経過中か設定エラー,時計エラー,扉こじ開けならエラー番号表示 */
				if( (gfChange == 0 && gfSale == 0 && gfReturn == 0 && gMoneyIn == 0 && (gErrStatus & ~cERR_ITEM) > 0) ||
					gTmItemErrDisp > 0 ||
					(gfEepromTrbl == 1 || gfRtcTrbl == 1 || gfDoorOpen == 1) )
				{
					gActSts = 0;	/* 停止中 */	/* A200_05 */
					
					/* 商品送り出し機エラー表示タイマー経過中なら商品送り出し機エラー固定 */
					if( gTmItemErrDisp > 0 )
					{
						pDspErr(cERR_ITEM_TRBL);	/* エラー番号表示(商品送り出し機エラー) */
					}
					else
					{
						pDspErr(gError);			/* エラー番号表示 */
					}
				}
				else
				{
					gActSts = 1;	/* 動作中 */	/* A200_05 */
					
					/* 動作待機なら入金待ち,入金中 */
					if( gfChange == 0 && gfSale == 0 && gfPulse == 0 && gfPcCom == 0 && gfReturn == 0 )
					{
						/* 返却スイッチ入力がなければLED点灯 */
						if( gfRETURN_SW == 1 )
						{
							/* 商品送り出し機エラーなら青LED点滅 */
							if( gfItemTrbl == 1 )
							{
								if( gfSwitch == 0 )
								{
									gBlueLEDBuf = 1;
								}
								else
								{
									gBlueLEDBuf = 0;
								}
							}
/* gA01_02<S> */
							/* ホッパーメンテナンス状態がHPL2かHPL3なら青LED点滅 */
							else if( gfHopperHPL2 == 1 || gfHopperHPL3 == 1 )
							{
								if( gfHopperSwitch == 0 )
								{
									gBlueLEDBuf = 1;
								}
								else
								{
									gBlueLEDBuf = 0;
								}
							}
/* gA01_02<E> */
							/* 入金待ちは青LED点灯 */
							else
							{
								gBlueLEDBuf = 1;
							}
							
							/* 100円入金禁止なら赤LED1点灯 */
							if( goCOIN_100_BLK == 0 )
							{
								gRedLEDBuf |= cLD8;
							}
							
							/* 500円入金禁止なら赤LED2点灯 */
							if( goCOIN_500_BLK == 0 )
							{
								gRedLEDBuf |= cLD9;
							}
							
							/* 1000円入金禁止なら赤LED3点灯 */
							if( gfBillInh == 0 )
							{
								gRedLEDBuf |= cLD10;
							}
						}
						
						/* 入金中ではないならブランク表示 */
						if( gMoneyIn == 0 )
						{
							gMoneyDisp = 0;
							pDspTableSet((unsigned char *)tSpace, 0);
						}
						else
						{
							gMoneyDisp = gMoneyIn * 100;
							pDspZeroSupSet(gMoneyDisp, 4, 0);
						}
					}
					else
					{
						/* 両替動作,販売動作,返却動作中なら入金金額点滅表示 */
						if( gfChange == 1 || gfSale == 1 || gfReturn == 1 )
						{
							pDspZeroSupSet(gMoneyDisp, 4, 1);
						}
						/* 外部パルス,外部通信払い出しなら処理中表示 */
						else if( gfPulse == 1 || gfPcCom == 1 )
						{
							pDspTableSet((unsigned char *)tBar, 1);
						}
					}
					
					/* 販売スイッチ選択表示 */
					/* 返却中,紙幣識別機待機中ならスイッチ点灯なし */
					if( gfReturn == 0 && (gBillState1 & 0xe0) == 0 )
					{
						/* 入金中なら選択確認 */
						if( gMoneyIn > 0 )
						{
							/* 商品送り出し機動作中ではなく在庫あり,商品送り出し機エラーなしか商品送り出し機動作中で選択中側を点灯 */
							/* 販売スイッチ1選択表示 */
							if( (gItemCtrl == 0 && gfITEM1_ON == 0 && gfItemTrbl == 0) || (gItemCtrl != 0 && goITEM1_SEL == 0) )
							{
								/* 入金金額が販売金額1超えで点灯 */
								if( gMoneyIn >= gPrice1 )
								{
									gSaleSW1SelBuf = 1;
								}
							}
							
							/* 販売スイッチ2選択表示 */
							if( (gItemCtrl == 0 && gfITEM2_ON == 0 && gfItemTrbl == 0) || (gItemCtrl != 0 && goITEM2_SEL == 0) )
							{
								/* 入金金額が販売金額2超えで点灯 */
								if( gMoneyIn >= gPrice2 )
								{
									gSaleSW2SelBuf = 1;
								}
							}
						}
						
						/* 両替スイッチ選択表示 */
						/* 販売中ではない時に入金が1000円か500円,入金1000円以下,販売動作前か両替動作中なら点灯 */
						if( (gfSale == 0 && (gBill > 0 || gCoin5 > 0) && gMoneyIn <= 10 && gfSaleCmp == 0) || gfChange == 1 )
						{
							gChangeSWSelBuf = 1;
						}
					}
				}
/* A200_02<S> */
				}
				/* エラー表示なし(仕様追加分) */
				else if( gErrDisp == 0 )
				{
					/* 待機中にエラー番号記憶値ありならエラー表示時間設定(残金なし状態でエラー表示を行う) */
					if( gfChange == 0 && gfSale == 0 && gfReturn == 0 && gMoneyIn == 0 && gErrorMem != 0 )
					{
						/* エラー表示タイマー設定 */
						if( gTmErrDisp == 0 )
						{
							gTmErrDisp = cTM_ERR_DISP;
						}
					}
					
					/* エラー番号表示 */
					if( gfEepromTrbl == 1 ||	/* 設定エラーあり */
						gfRtcTrbl == 1 ||		/* 時計エラーあり */
						gfDoorOpen == 1 ||		/* 扉こじ開けあり */
						gfHopperTrbl == 1 ||	/* 硬貨払い出し機エラーあり */
						gAllMnyInh == 1 ||		/* 全金種禁止 */
						gTmErrDisp > 0 )		/* エラー表示時間あり */
					{
						gActSts = 0;	/* 停止中 */	/* A200_05 */
						
						/* エラー番号記憶値あり */
						if( gErrorMem != 0 )
						{
							pDspErr(gErrorMem);		/* エラー番号記憶値表示 */
						}
						else
						{
							pDspErr(gError);		/* エラー番号表示 */
						}
					}
					else
					{
						gActSts = 1;	/* 動作中 */	/* A200_05 */
						
						/* 動作待機なら入金待ち,入金中 */
						if( gfChange == 0 && gfSale == 0 && gfPulse == 0 && gfPcCom == 0 && gfReturn == 0 )
						{
							/* 返却スイッチ入力がなければLED点灯 */
							if( gfRETURN_SW == 1 )
							{
								/* エラーありなら青LED点滅(商品売り切れ以外) */
								if( gfItemTrbl == 1 || (gErrStatus & ~cERR_ITEM) > 0 )
								{
									if( gfSwitch == 0 )
									{
										gBlueLEDBuf = 1;
									}
									else
									{
										gBlueLEDBuf = 0;
									}
								}
/* gA01_02<S> */
								/* ホッパーメンテナンス状態がHPL2かHPL3なら青LED点滅 */
								else if( gfHopperHPL2 == 1 || gfHopperHPL3 == 1 )
								{
									if( gfHopperSwitch == 0 )
									{
										gBlueLEDBuf = 1;
									}
									else
									{
										gBlueLEDBuf = 0;
									}
								}
/* gA01_02<E> */
								/* 入金待ちは青LED点灯 */
								else
								{
									gBlueLEDBuf = 1;
								}
								
								/* 100円入金禁止なら赤LED1点灯 */
								if( goCOIN_100_BLK == 0 )
								{
									gRedLEDBuf |= cLD8;
								}
								
								/* 500円入金禁止なら赤LED2点灯 */
								if( goCOIN_500_BLK == 0 )
								{
									gRedLEDBuf |= cLD9;
								}
								
								/* 1000円入金禁止なら赤LED3点灯 */
								if( gfBillInh == 0 )
								{
									gRedLEDBuf |= cLD10;
								}
							}
							
							/* 入金中ではないならブランク表示 */
							if( gMoneyIn == 0 )
							{
								gMoneyDisp = 0;
								pDspTableSet((unsigned char *)tSpace, 0);
							}
							else
							{
								gMoneyDisp = gMoneyIn * 100;
								pDspZeroSupSet(gMoneyDisp, 4, 0);
							}
						}
						else
						{
							/* 両替動作,販売動作,返却動作中なら入金金額点滅表示 */
							if( gfChange == 1 || gfSale == 1 || gfReturn == 1 )
							{
								pDspZeroSupSet(gMoneyDisp, 4, 1);
							}
							/* 外部パルス,外部通信払い出しなら処理中表示 */
							else if( gfPulse == 1 || gfPcCom == 1 )
							{
								pDspTableSet((unsigned char *)tBar, 1);
							}
						}
						
						/* 販売スイッチ選択表示 */
						/* 返却中,紙幣識別機待機中ならスイッチ点灯なし */
						if( gfReturn == 0 && (gBillState1 & 0xe0) == 0 )
						{
							/* 入金中なら選択確認 */
							if( gMoneyIn > 0 )
							{
								/* 商品送り出し機動作中ではなく在庫あり,商品送り出し機エラーなしか商品送り出し機動作中で選択中側を点灯 */
								/* 販売スイッチ1選択表示 */
								if( (gItemCtrl == 0 && gfITEM1_ON == 0 && gfItemTrbl == 0) || (gItemCtrl != 0 && goITEM1_SEL == 0) )
								{
									/* 入金金額が販売金額1超えで点灯 */
									if( gMoneyIn >= gPrice1 )
									{
										gSaleSW1SelBuf = 1;
									}
								}
								
								/* 販売スイッチ2選択表示 */
								if( (gItemCtrl == 0 && gfITEM2_ON == 0 && gfItemTrbl == 0) || (gItemCtrl != 0 && goITEM2_SEL == 0) )
								{
									/* 入金金額が販売金額2超えで点灯 */
									if( gMoneyIn >= gPrice2 )
									{
										gSaleSW2SelBuf = 1;
									}
								}
							}
							
							/* 両替スイッチ選択表示 */
							/* 販売中ではない時に入金が1000円か500円,入金1000円以下,販売動作前か両替動作中なら点灯 */
							if( (gfSale == 0 && (gBill > 0 || gCoin5 > 0) && gMoneyIn <= 10 && gfSaleCmp == 0) || gfChange == 1 )
							{
								gChangeSWSelBuf = 1;
							}
						}
					}
				}
/* A200_02<E> */
				/* 商品売り切れか商品送り出し機エラーなら売り切れ表示 */
				/* 販売スイッチ1売り切れ表示 */
				if( gfITEM1_ON == 1 || gfItemTrbl == 1 )
				{
					/* 商品送り出し機動作中ではないか商品送り出し機動作中なら選択中側を点灯 */
					if( gItemCtrl == 0 || (gItemCtrl != 0 && goITEM1_SEL == 1) )
					{
						gSaleSW1SdoBuf = 1;
					}
				}
				
				/* 販売スイッチ2売り切れ表示 */
				if( gfITEM2_ON == 1 || gfItemTrbl == 1 )
				{
					/* 商品送り出し機動作中ではないか商品送り出し機動作中なら選択中側を点灯 */
					if( gItemCtrl == 0 || (gItemCtrl != 0 && goITEM2_SEL == 1) )
					{
						gSaleSW2SdoBuf = 1;
					}
				}
			}
			break;
		
		case cMD_STEP01:	/* 更新待ち */
		case cMD_STEP02:	/* 書き込み完了待ち */
		case cMD_STEP04:	/* 印字 */
			pDspTableSet((unsigned char *)tBar, 1);
			break;
		
		case cMD_STEP03:	/* 結果表示 */
			if( gDataWork[0] == 1 )
			{
				pDspTableSet((unsigned char *)tNg, 0);		/* 失敗表示 */
			}
			else
			{
				pDspTableSet((unsigned char *)tGood, 0);	/* 成功表示 */
			}
			break;
		
/* A201_02<S> */
		case cMD_STEP05:	/* 100円払い出し期間枚数項目表示 */
			pDspSet(cSG_C, cSG_1 | cSG_DOT, cSG_SPS, cSG_SPS, 0x00);
			break;
		
		case cMD_STEP06:	/* 100円払い出し期間枚数表示 */
			pDspZeroSupSet(gCoin100OutKikanCounter, 3, 0);
			break;
		
		case cMD_STEP07:	/* 1000円入金期間枚数項目表示 */
			pDspSet(cSG_C, cSG_2 | cSG_DOT, cSG_SPS, cSG_SPS, 0x00);
			break;
		
		case cMD_STEP08:	/* 1000円入金期間枚数表示 */
			pDspZeroSupSet(gBill1000KikanCounter, 3, 0);
			break;
		
		case cMD_STEP09:	/* 商品1販売期間個数項目表示 */
			pDspSet(cSG_C, cSG_3 | cSG_DOT, cSG_SPS, cSG_SPS, 0x00);
			break;
		
		case cMD_STEP10:	/* 商品1販売期間個数表示 */
			pDspZeroSupSet(gItem1OutKikanCounter, 3, 0);
			break;
		
		case cMD_STEP11:	/* 商品2販売期間個数項目表示 */
			pDspSet(cSG_C, cSG_4 | cSG_DOT, cSG_SPS, cSG_SPS, 0x00);
			break;
		
		case cMD_STEP12:	/* 商品2販売期間個数表示 */
			pDspZeroSupSet(gItem2OutKikanCounter, 3, 0);
			break;
/* A201_02<E> */
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspClockSet()										*
*---------------:-------------------------------------------------------*
*	機能		:	時計設定表示処理									*
************************************************************************/
void pDspClockSet( void )
{
	unsigned char	data1,data2;
	
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* 年表示 */
			data1 = tNoData[(unsigned char)((gsDataWork & 0x00f0) >> 4)];
			data2 = tNoData[(unsigned char)(gsDataWork & 0x000f)];
			pDspSet(cSG_Y | cSG_DOT, cSG_SPS, data1, data2, 0x00);		/* 点滅なし */
			break;
		
		case cMD_STEP02:	/* 年変更 */
			data1 = tNoData[(unsigned char)((gsDataWork & 0x00f0) >> 4)];
			data2 = tNoData[(unsigned char)(gsDataWork & 0x000f)];
			pDspSet(cSG_Y | cSG_DOT, cSG_SPS, data1, data2, 0x03);		/* 変更値点滅 */
			break;
		
		case cMD_STEP03:	/* 月表示 */
			data1 = tNoData[((gDataWork[0] & 0xf0) >> 4)];
			data2 = tNoData[(gDataWork[0] & 0x0f)];
			pDspSet(cSG_T | cSG_DOT, cSG_SPS, data1, data2, 0x00);		/* 点滅なし */
			break;
		
		case cMD_STEP04:	/* 月変更 */
			data1 = tNoData[((gDataWork[0] & 0xf0) >> 4)];
			data2 = tNoData[(gDataWork[0] & 0x0f)];
			pDspSet(cSG_T | cSG_DOT, cSG_SPS, data1, data2, 0x03);		/* 変更値点滅 */
			break;
		
		case cMD_STEP05:	/* 日表示 */
			data1 = tNoData[((gDataWork[1] & 0xf0) >> 4)];
			data2 = tNoData[(gDataWork[1] & 0x0f)];
			pDspSet(cSG_D | cSG_DOT, cSG_SPS, data1, data2, 0x00);		/* 点滅なし */
			break;
		
		case cMD_STEP06:	/* 日変更 */
			data1 = tNoData[((gDataWork[1] & 0xf0) >> 4)];
			data2 = tNoData[(gDataWork[1] & 0x0f)];
			pDspSet(cSG_D | cSG_DOT, cSG_SPS, data1, data2, 0x03);		/* 変更値点滅 */
			break;
		
		case cMD_STEP07:	/* 時表示 */
			data1 = tNoData[((gDataWork[2] & 0xf0) >> 4)];
			data2 = tNoData[(gDataWork[2] & 0x0f)];
			pDspSet(cSG_H | cSG_DOT, cSG_SPS, data1, data2, 0x00);		/* 点滅なし */
			break;
		
		case cMD_STEP08:	/* 時変更 */
			data1 = tNoData[((gDataWork[2] & 0xf0) >> 4)];
			data2 = tNoData[(gDataWork[2] & 0x0f)];
			pDspSet(cSG_H | cSG_DOT, cSG_SPS, data1, data2, 0x03);		/* 変更値点滅 */
			break;
		
		case cMD_STEP09:	/* 分表示 */
			data1 = tNoData[((gDataWork[3] & 0xf0) >> 4)];
			data2 = tNoData[(gDataWork[3] & 0x0f)];
			pDspSet(cSG_F | cSG_DOT, cSG_SPS, data1, data2, 0x00);		/* 点滅なし */
			break;
		
		case cMD_STEP10:	/* 分変更 */
			data1 = tNoData[((gDataWork[3] & 0xf0) >> 4)];
			data2 = tNoData[(gDataWork[3] & 0x0f)];
			pDspSet(cSG_F | cSG_DOT, cSG_SPS, data1, data2, 0x03);		/* 変更値点滅 */
			break;
		
/* A102_02<S> */
#if 0
		case cMD_STEP11:	/* RTC設定 */
			pDspTableSet((unsigned char *)tBar, 1);
			break;
#endif
		case cMD_STEP11:	/* RTC設定 */
			if( gfClockSet == 1 )
			{
				if( gTmMode > 300 )
				{
					pDspSet(cSG_BAR, cSG_SPS, cSG_SPS, cSG_SPS, 0x00);	/* [-   ] */
				}
				else if( gTmMode > 200 )
				{
					pDspSet(cSG_BAR, cSG_BAR, cSG_SPS, cSG_SPS, 0x00);	/* [--  ] */
				}
				else if( gTmMode > 100 )
				{
					pDspSet(cSG_BAR, cSG_BAR, cSG_BAR, cSG_SPS, 0x00);	/* [--- ] */
				}
				else
				{
					pDspSet(cSG_BAR, cSG_BAR, cSG_BAR, cSG_BAR, 0x00);	/* [----] */
				}
			}
			break;
		
		case cMD_STEP12:	/* RTC設定結果 */
			pDspTableSet((unsigned char *)tGood, 0);					/* 成功表示 */
			break;
/* A102_02<E> */
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspUnitNoSet()										*
*---------------:-------------------------------------------------------*
*	機能		:	機械№設定表示処理									*
************************************************************************/
void pDspUnitNoSet( void )
{
	unsigned char	data1,data2;
	
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* 機械№表示 */
			data1 = tNoData[((gDataWork[0] / 10) % 10)];
			data2 = tNoData[(gDataWork[0] % 10)];
			pDspSet(cSG_SPS, cSG_SPS, data1, data2, 0x00);	/* 点滅なし */
			break;
		
		case cMD_STEP02:	/* 機械№設定 */
			data1 = tNoData[((gDataWork[0] / 10) % 10)];
			data2 = tNoData[(gDataWork[0] % 10)];
			pDspSet(cSG_SPS, cSG_SPS, data1, data2, 0x03);	/* 設定値点滅 */
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspItemPrcSet()									*
*---------------:-------------------------------------------------------*
*	機能		:	販売金額設定表示処理								*
************************************************************************/
void pDspItemPrcSet( void )
{
	unsigned char	data1,data2;
	
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* 商品選択 */
			if( gModeSubStep == 0 )
			{
				pDspTableSet((unsigned char *)tItem1, 0);	/* 商品1 */
			}
			else if( gModeSubStep == 1 )
			{
				pDspTableSet((unsigned char *)tItem2, 0);	/* 商品2 */
			}
			break;
		
		case cMD_STEP02:	/* 販売金額表示 */
			/* 1桁目が0ならゼロサプレス */
			data1 = (gDataWork[0] / 10) % 10;
			if( data1 > 0 )
			{
				data1 = tNoData[data1];
			}
			else
			{
				data1 = cSG_SPS;
			}
			
			data2 = tNoData[(gDataWork[0] % 10)];
			pDspSet(data1, data2, cSG_0, cSG_0, 0x00);	/* 点滅なし */
			break;
		
		case cMD_STEP03:	/* 販売金額設定 */
			/* 1桁目が0ならゼロサプレス */
			data1 = (gDataWork[0] / 10) % 10;
			if( data1 > 0 )
			{
				data1 = tNoData[data1];
			}
			else
			{
				data1 = cSG_SPS;
			}
			
			data2 = tNoData[(gDataWork[0] % 10)];
			pDspSet(data1, data2, cSG_0, cSG_0, 0x0f);	/* 設定値点滅 */
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspItemCntSet()									*
*---------------:-------------------------------------------------------*
*	機能		:	販売個数設定表示処理								*
************************************************************************/
void pDspItemCntSet( void )
{
	unsigned char	data;
	
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* 商品選択 */
			if( gModeSubStep == 0 )
			{
				pDspTableSet((unsigned char *)tItem1, 0);	/* 商品1 */
			}
			else if( gModeSubStep == 1 )
			{
				pDspTableSet((unsigned char *)tItem2, 0);	/* 商品2 */
			}
			break;
		
		case cMD_STEP02:	/* 販売個数表示 */
			data = tNoData[gDataWork[0]];
			pDspSet(cSG_SPS, cSG_SPS, cSG_SPS, data, 0x00);	/* 点滅なし */
			break;
		
		case cMD_STEP03:	/* 販売個数設定 */
			data = tNoData[gDataWork[0]];
			pDspSet(cSG_SPS, cSG_SPS, cSG_SPS, data, 0x0f);	/* 設定値点滅 */
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspMoneyRtnSet()									*
*---------------:-------------------------------------------------------*
*	機能		:	残金返却設定表示処理								*
************************************************************************/
void pDspMoneyRtnSet( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* 残金返却表示 */
			if( gDataWork[0] == 0 )
			{
				pDspTableSet((unsigned char *)tOff, 0);		/* OFF表示 */
			}
			else
			{
				pDspTableSet((unsigned char *)tOn, 0);		/* ON表示 */
			}
			break;
		
		case cMD_STEP02:	/* 残金返却設定 */
			if( gDataWork[0] == 0 )
			{
				pDspTableSet((unsigned char *)tOff, 1);		/* OFF表示(点滅) */
			}
			else
			{
				pDspTableSet((unsigned char *)tOn, 1);		/* ON表示(点滅) */
			}
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspMoneyTest()										*
*---------------:-------------------------------------------------------*
*	機能		:	入金テスト表示処理									*
************************************************************************/
void pDspMoneyTest( void )
{
	unsigned short	err;
	unsigned short	msk;
	unsigned char	cnt;
	
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* テスト中 */
			/* 紙幣識別機関連エラー,硬貨選別機関連エラーありならエラー表示 */
			err = gErrStatus & (cERR_BILL + cERR_COIN);
			if( err > 0 )
			{
				/* 全エラー(16ビット)確認 */
				msk = 0x0001;
				for( cnt=0; cnt<16; cnt++ )
				{
					/* 一致すればエラー番号を設定して確認終了 */
					if( err & msk )
					{
						break;
					}
					msk <<= 1;		/* 次ビットチェック */
				}
				pDspErr(tErrorCode[cnt]);	/* エラー表示 */
			}
			else
			{
				pDspZeroSupSet(gMoneyDisp, 4, 0);	/* 入金金額表示 */
			}
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspCoinOutTest()									*
*---------------:-------------------------------------------------------*
*	機能		:	硬貨払い出しテスト表示処理							*
************************************************************************/
void pDspCoinOutTest( void )
{
	unsigned short	err;
	unsigned short	msk;
	unsigned char	cnt;
	
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:
//		case cMD_STEP02:	/* A200_03 */
			/* 硬貨払い出し機関連エラーありならエラー表示 */
			err = gErrStatus & cERR_HOPPER;
			if( err > 0 )
			{
				/* 全エラー(16ビット)確認 */
				msk = 0x0001;
				for( cnt=0; cnt<16; cnt++ )
				{
					/* 一致すればエラー番号を設定して確認終了 */
					if( err & msk )
					{
						break;
					}
					msk <<= 1;		/* 次ビットチェック */
				}
				pDspErr(tErrorCode[cnt]);	/* エラー表示 */
			}
			else
			{
				pDspZeroSupSet(gMoneyDisp, 4, 0);	/* 払い出し枚数表示 */
			}
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspItemOutTest()									*
*---------------:-------------------------------------------------------*
*	機能		:	商品送り出しテスト表示処理							*
************************************************************************/
void pDspItemOutTest( void )
{
	unsigned short	err;
	unsigned short	msk;
	unsigned char	cnt;
	
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* テスト中 */
			/* 商品送り出し機処理中ではないなら点灯 */
			if( gItemCtrl == 0 )
			{
				/* 販売スイッチ1 */
				if( gfITEM1_ON == 0 && gfItemTrbl == 0 )
				{
					gSaleSW1SelBuf = 1;		/* 選択表示 */
				}
				else
				{
					gSaleSW1SdoBuf = 1;		/* 売り切れ表示 */
				}
				
				/* 販売スイッチ2 */
				if( gfITEM2_ON == 0 && gfItemTrbl == 0 )
				{
					gSaleSW2SelBuf = 1;		/* 選択表示 */
				}
				else
				{
					gSaleSW2SdoBuf = 1;		/* 売り切れ表示 */
				}
			}
			/* 商品送り出し機処理中なら選択側点灯 */
			else
			{
				if( goITEM1_SEL == 0 )
				{
					gSaleSW1SelBuf = 1;		/* 選択表示 */
				}
				else
				{
					if( gfITEM1_ON == 1 )
					{
						gSaleSW1SdoBuf = 1;		/* 売り切れ表示 */
					}
				}
				
				if( goITEM2_SEL == 0 )
				{
					gSaleSW2SelBuf = 1;		/* 選択表示 */
				}
				else
				{
					if( gfITEM2_ON == 1 )
					{
						gSaleSW2SdoBuf = 1;		/* 売り切れ表示 */
					}
				}
			}
			
			/* 商品送り出し機関連エラーありならエラー表示 */
			err = gErrStatus & cERR_ITEM;
			if( err > 0 )
			{
				/* 全エラー(16ビット)確認 */
				msk = 0x0001;
				for( cnt=0; cnt<16; cnt++ )
				{
					/* 一致すればエラー番号を設定して確認終了 */
					if( err & msk )
					{
						break;
					}
					msk <<= 1;		/* 次ビットチェック */
				}
				pDspErr(tErrorCode[cnt]);	/* エラー表示 */
			}
			else
			{
				/* 待機中は処理中表示 */
				if( gItemCtrl == 0 )
				{
					pDspTableSet((unsigned char *)tBar, 1);
				}
				/* 商品送り出し機処理中は1,2点滅表示 */
				else
				{
					if( goITEM1_SEL == 0 && goITEM2_SEL == 1 )
					{
						pDspTableSet((unsigned char *)tItem1, 1);
					}
					else if( goITEM1_SEL == 1 && goITEM2_SEL == 0 )
					{
						pDspTableSet((unsigned char *)tItem2, 1);
					}
				}
			}
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspChangeChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	両替回数表示処理									*
************************************************************************/
void pDspChangeChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* 両替トータル回数表示 */
			pDspNoZeroSupSet(gChangeCounter);
			break;
		
		case cMD_STEP02:	/* 両替期間回数表示 */
			pDspZeroSupSet(gChangeKikanCounter, 3, 0);
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspSaleChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	販売回数表示処理									*
************************************************************************/
void pDspSaleChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* 商品選択 */
			if( gModeSubStep == 0 )
			{
				pDspTableSet((unsigned char *)tItem1, 0);	/* 商品1 */
			}
			else if( gModeSubStep == 1 )
			{
				pDspTableSet((unsigned char *)tItem2, 0);	/* 商品2 */
			}
			break;
		
		case cMD_STEP02:	/* 販売トータル回数表示 */
			if( gModeSubStep == 0 )
			{
				pDspNoZeroSupSet(gSale1Counter);	/* 商品1販売トータル回数 */
			}
			else if( gModeSubStep == 1 )
			{
				pDspNoZeroSupSet(gSale2Counter);	/* 商品2販売トータル回数 */
			}
			break;
		
		case cMD_STEP03:	/* 販売期間回数表示 */
			if( gModeSubStep == 0 )
			{
				pDspZeroSupSet(gSale1KikanCounter, 3, 0);	/* 商品1販売期間回数 */
			}
			else if( gModeSubStep == 1 )
			{
				pDspZeroSupSet(gSale2KikanCounter, 3, 0);	/* 商品2販売期間回数 */
			}
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspItemOutChk()									*
*---------------:-------------------------------------------------------*
*	機能		:	販売個数表示処理									*
************************************************************************/
void pDspItemOutChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* 商品選択 */
			if( gModeSubStep == 0 )
			{
				pDspTableSet((unsigned char *)tItem1, 0);	/* 商品1 */
			}
			else if( gModeSubStep == 1 )
			{
				pDspTableSet((unsigned char *)tItem2, 0);	/* 商品2 */
			}
			break;
		
		case cMD_STEP02:	/* 販売トータル回数表示 */
			if( gModeSubStep == 0 )
			{
				pDspNoZeroSupSet(gItem1OutCounter);	/* 商品1販売トータル個数 */
			}
			else if( gModeSubStep == 1 )
			{
				pDspNoZeroSupSet(gItem2OutCounter);	/* 商品2販売トータル個数 */
			}
			break;
		
		case cMD_STEP03:	/* 販売期間回数表示 */
			if( gModeSubStep == 0 )
			{
				pDspZeroSupSet(gItem1OutKikanCounter, 3, 0);	/* 商品1販売期間個数 */
			}
			else if( gModeSubStep == 1 )
			{
				pDspZeroSupSet(gItem2OutKikanCounter, 3, 0);	/* 商品2販売期間個数 */
			}
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspReturnChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	つり銭返却回数表示処理								*
************************************************************************/
void pDspReturnChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* つり銭返却トータル回数表示 */
			pDspNoZeroSupSet(gReturnCounter);
			break;
		
		case cMD_STEP02:	/* つり銭返却期間回数表示 */
			pDspZeroSupSet(gReturnKikanCounter, 3, 0);
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspMoneyChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	入金枚数表示処理									*
************************************************************************/
void pDspMoneyChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* 金種選択 */
			if( gModeSubStep == 0 )
			{
				pDspTableSet((unsigned char *)t100, 0);		/* 100円 */
			}
			else if( gModeSubStep == 1 )
			{
				pDspTableSet((unsigned char *)t500, 0);		/* 500円 */
			}
			else if( gModeSubStep == 2 )
			{
				pDspTableSet((unsigned char *)t1000, 0);	/* 1000円 */
			}
			break;
		
		case cMD_STEP02:	/* 入金トータル枚数表示 */
			if( gModeSubStep == 0 )
			{
				pDspNoZeroSupSet(gCoin100Counter);	/* 100円入金トータル枚数 */
			}
			else if( gModeSubStep == 1 )
			{
				pDspNoZeroSupSet(gCoin500Counter);	/* 500円入金トータル枚数 */
			}
			else if( gModeSubStep == 2 )
			{
				pDspNoZeroSupSet(gBill1000Counter);	/* 1000円入金トータル枚数 */
			}
			break;
		
		case cMD_STEP03:	/* 入金期間枚数表示 */
			if( gModeSubStep == 0 )
			{
				pDspZeroSupSet(gCoin100KikanCounter, 3, 0);	/* 100円入金期間枚数 */
			}
			else if( gModeSubStep == 1 )
			{
				pDspZeroSupSet(gCoin500KikanCounter, 3, 0);	/* 500円入金期間枚数 */
			}
			else if( gModeSubStep == 2 )
			{
				pDspZeroSupSet(gBill1000KikanCounter, 3, 0);	/* 1000円入金期間枚数 */
			}
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspCoinOutChk()									*
*---------------:-------------------------------------------------------*
*	機能		:	硬貨払い出し枚数表示処理							*
************************************************************************/
void pDspCoinOutChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* 100円払い出しトータル枚数表示 */
			pDspNoZeroSupSet(gCoin100OutCounter);
			break;
		
		case cMD_STEP02:	/* 100円払い出し期間枚数表示 */
			pDspZeroSupSet(gCoin100OutKikanCounter, 3, 0);
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspPulseChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	外部パルス入力回数表示処理							*
************************************************************************/
void pDspPulseChk( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* 外部パルス入力トータル回数表示 */
			pDspNoZeroSupSet(gPulseCounter);
			break;
		
		case cMD_STEP02:	/* 外部パルス入力期間回数表示 */
			pDspZeroSupSet(gPulseKikanCounter, 3, 0);
			break;
		
		default:
			break;
	}
}


/* A200_02<S> */
/************************************************************************
*	関数名		:	pDspErrDispSet()									*
*---------------:-------------------------------------------------------*
*	機能		:	エラー表示設定表示処理								*
************************************************************************/
void pDspErrDispSet( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* エラー表示 表示 */
			if( gDataWork[0] == 0 )
			{
				pDspTableSet((unsigned char *)tOff, 0);		/* OFF表示 */
			}
			else
			{
				pDspTableSet((unsigned char *)tOn, 0);		/* ON表示 */
			}
			break;
		
		case cMD_STEP02:	/* エラー表示設定 */
			if( gDataWork[0] == 0 )
			{
				pDspTableSet((unsigned char *)tOff, 1);		/* OFF表示(点滅) */
			}
			else
			{
				pDspTableSet((unsigned char *)tOn, 1);		/* ON表示(点滅) */
			}
			break;
		
		default:
			break;
	}
}
/* A200_02<E> */


/* A200_03<S> */
/************************************************************************
*	関数名		:	pDspCoinCol()										*
*---------------:-------------------------------------------------------*
*	機能		:	硬貨回収表示処理									*
************************************************************************/
void pDspCoinCol( void )
{
	unsigned short	err;
	unsigned short	msk;
	unsigned char	cnt;
	
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:
		case cMD_STEP02:
			/* 硬貨払い出し機関連エラーありならエラー表示 */
			err = gErrStatus & cERR_HOPPER;
			if( err > 0 )
			{
				/* 全エラー(16ビット)確認 */
				msk = 0x0001;
				for( cnt=0; cnt<16; cnt++ )
				{
					/* 一致すればエラー番号を設定して確認終了 */
					if( err & msk )
					{
						break;
					}
					msk <<= 1;		/* 次ビットチェック */
				}
				pDspErr(tErrorCode[cnt]);	/* エラー表示 */
			}
			else
			{
				pDspZeroSupSet(gMoneyDisp, 4, 0);	/* 払い出し枚数表示 */
			}
			break;
		
		default:
			break;
	}
}
/* A200_03<E> */


/* A200_04<S> */
/************************************************************************
*	関数名		:	pDspSaleOut()										*
*---------------:-------------------------------------------------------*
*	機能		:	売上払い出し表示処理								*
************************************************************************/
void pDspSaleOut( void )
{
	unsigned short	err;
	unsigned short	msk;
	unsigned char	cnt;
	
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:
		case cMD_STEP02:
			/* 硬貨払い出し機関連エラーありならエラー表示 */
			err = gErrStatus & cERR_HOPPER;
			if( err > 0 )
			{
				/* 全エラー(16ビット)確認 */
				msk = 0x0001;
				for( cnt=0; cnt<16; cnt++ )
				{
					/* 一致すればエラー番号を設定して確認終了 */
					if( err & msk )
					{
						break;
					}
					msk <<= 1;		/* 次ビットチェック */
				}
				pDspErr(tErrorCode[cnt]);	/* エラー表示 */
			}
			else
			{
				pDspZeroSupSet(gSaleOutMem, 4, 0);	/* 払い出し枚数表示 */
			}
			break;
		
		default:
			break;
	}
}
/* A200_04<E> */


/* A202_02<S> */
/************************************************************************
*	関数名		:	pDspPrinSet()										*
*---------------:-------------------------------------------------------*
*	機能		:	プリンター設定										*
************************************************************************/
void pDspPrinSet( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* プリンター表示 */
			if( gDataWork[0] == 0 )
			{
				pDspTableSet((unsigned char *)tPrn1, 0);		/* Prn1表示 */
			}
			else if( gDataWork[0] == 1 )
			{
				pDspTableSet((unsigned char *)tPrn3, 0);		/* Prn3表示 */
			}
			else if( gDataWork[0] == 2 )
			{
				pDspTableSet((unsigned char *)tPrn4, 0);		/* Prn4表示 */
			}
			break;
		
		case cMD_STEP02:	/* プリンター設定 */
			if( gDataWork[0] == 0 )
			{
				pDspTableSet((unsigned char *)tPrn1, 1);		/* Prn1表示(点滅) */
			}
			else if( gDataWork[0] == 1 )
			{
				pDspTableSet((unsigned char *)tPrn3, 1);		/* Prn3表示(点滅) */
			}
			else if( gDataWork[0] == 2 )
			{
				pDspTableSet((unsigned char *)tPrn4, 1);		/* Prn4表示(点滅) */
			}
			break;
		
		default:
			break;
	}
}
/* A202_02<E> */


/* gA01_03<S> */
/************************************************************************
*	関数名		:	pDspHopperMent()									*
*---------------:-------------------------------------------------------*
*	機能		:	ホッパーメンテナンス表示処理						*
************************************************************************/
void pDspHopperMent( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* ホッパー劣化状態表示 */
			if( gHopperMente == cHOPPER_HPL0 )
			{
				pDspTableSet((unsigned char *)tHpl0, 0);		/* HPL0表示 */
			}
			else if( gHopperMente == cHOPPER_HPL1 )
			{
				pDspTableSet((unsigned char *)tHpl1, 0);		/* HPL1表示 */
			}
			else if( gHopperMente == cHOPPER_HPL2 )
			{
				pDspTableSet((unsigned char *)tHpl2, 0);		/* HPL2表示 */
			}
			else if( gHopperMente == cHOPPER_HPL3 )
			{
				pDspTableSet((unsigned char *)tHpl3, 0);		/* HPL3表示 */
			}
			break;
		
		case cMD_STEP02:	/* ホッパー劣化状態クリア */
		case cMD_STEP03:	/* ホッパー劣化状態クリア(SETスイッチ長押し中) */
			pDspTableSet((unsigned char *)tClr, 0);				/* CLr表示 */
			break;
		
		case cMD_STEP04:	/* ホッパー劣化状態クリア完了 */
			pDspTableSet((unsigned char *)tGood, 0);			/* Good表示 */
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspHopperChk()										*
*---------------:-------------------------------------------------------*
*	機能		:	ホッパー動作回数表示処理							*
************************************************************************/
void pDspHopperChk( void )
{
	unsigned char	data1,data2,data3,data4;
	
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* ホッパー動作回数(上位)表示 */
			data2 = tNoData[((gHopperCounter / 1000000) % 10)];
			data3 = tNoData[((gHopperCounter / 100000) % 10)];
			data4 = tNoData[((gHopperCounter / 10000) % 10)];
			pDspSet(cSG_H | cSG_DOT, data2, data3, data4, 0x00);
			break;
		
		case cMD_STEP02:	/* ホッパー動作回数(下位)表示 */
			data1 = tNoData[((gHopperCounter / 1000) % 10)];
			data2 = tNoData[((gHopperCounter / 100) % 10)];
			data3 = tNoData[((gHopperCounter / 10) % 10)];
			data4 = tNoData[(gHopperCounter % 10)];
			pDspSet(data1, data2, data3, data4, 0x00);
			break;
		
		default:
			break;
	}
}
/* gA01_03<E> */


/************************************************************************
*	関数名		:	pDspLedTest()										*
*---------------:-------------------------------------------------------*
*	機能		:	LEDテスト表示処理									*
************************************************************************/
void pDspLedTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* テスト中 */
			switch( gModeSubStep )
			{
				case 0:
					pDspSet(cSG_ALL, cSG_ALL, cSG_ALL, cSG_ALL, 0x00);
					gBlueLEDBuf = 1;
					gRedLEDBuf = cLD8 | cLD9 | cLD10;
					break;
				
				case 1:
					pDspSet(cSG_a, cSG_a, cSG_a, cSG_a, 0x00);
					gRedLEDBuf = cLD8;
					break;
				
				case 2:
					pDspSet(cSG_b, cSG_b, cSG_b, cSG_b, 0x00);
					gRedLEDBuf = cLD9;
					break;
				
				case 3:
					pDspSet(cSG_c, cSG_c, cSG_c, cSG_c, 0x00);
					gRedLEDBuf = cLD10;
					break;
				
				case 4:
					pDspSet(cSG_d, cSG_d, cSG_d, cSG_d, 0x00);
					break;
				
				case 5:
					pDspSet(cSG_e, cSG_e, cSG_e, cSG_e, 0x00);
					break;
				
				case 6:
					pDspSet(cSG_f, cSG_f, cSG_f, cSG_f, 0x00);
					break;
				
				case 7:
					pDspSet(cSG_BAR, cSG_BAR, cSG_BAR, cSG_BAR, 0x00);
					break;
				
				case 8:
					pDspSet(cSG_DOT, cSG_DOT, cSG_DOT, cSG_DOT, 0x00);
					break;
				
				case 9:
					pDspSet(cSG_SPS, cSG_SPS, cSG_SPS, cSG_ALL, 0x00);
					break;
				
				case 10:
					pDspSet(cSG_SPS, cSG_SPS, cSG_ALL, cSG_SPS, 0x00);
					break;
				
				case 11:
					pDspSet(cSG_SPS, cSG_ALL, cSG_SPS, cSG_SPS, 0x00);
					break;
				
				case 12:
					pDspSet(cSG_ALL, cSG_SPS, cSG_SPS, cSG_SPS, 0x00);
					break;
				
				case 13:
					pDspSet(cSG_SPS, cSG_SPS, cSG_SPS, cSG_SPS, 0x00);
					gRedLEDBuf = cLD8 | cLD9 | cLD10;
					break;
				
				case 14:
					pDspSet(cSG_SPS, cSG_SPS, cSG_SPS, cSG_SPS, 0x00);
					break;
				
				case 15:
					pDspSet(cSG_SPS, cSG_SPS, cSG_SPS, cSG_SPS, 0x00);
					gBlueLEDBuf = 1;
					break;
				
				default:
					break;
			}
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspSwTest()										*
*---------------:-------------------------------------------------------*
*	機能		:	スイッチテスト表示処理								*
************************************************************************/
void pDspSwTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* テスト中 */
			/* 何も押されていないなら処理中表示 */
			if( gDataWork[0] == 0x00 )
			{
				pDspTableSet((unsigned char *)tBar, 1);		/* 処理中表示 */
			}
			else
			{
				/* SW2スイッチ,両替スイッチなら1桁目上下点灯 */
				if( (gDataWork[0] & 0x11) == 0x11 )
				{
					gLD1Buf = cSG_8;
				}
				/* SW2スイッチなら1桁目上点灯 */
				else if( (gDataWork[0] & 0x01) == 0x01 )
				{
					gLD1Buf = cSG_O2;
				}
				/* 両替スイッチなら1桁目下点灯 */
				else if( (gDataWork[0] & 0x10) == 0x10 )
				{
					gLD1Buf = cSG_O;
				}
				
				/* SW3スイッチ,販売スイッチ1なら2桁目上下点灯 */
				if( (gDataWork[0] & 0x22) == 0x22 )
				{
					gLD2Buf = cSG_8;
				}
				/* SW3スイッチなら2桁目上点灯 */
				else if( (gDataWork[0] & 0x02) == 0x02 )
				{
					gLD2Buf = cSG_O2;
				}
				/* 販売スイッチ1なら2桁目下点灯 */
				else if( (gDataWork[0] & 0x20) == 0x20 )
				{
					gLD2Buf = cSG_O;
				}
				
				/* SW4スイッチ,販売スイッチ2なら3桁目上下点灯 */
				if( (gDataWork[0] & 0x44) == 0x44 )
				{
					gLD3Buf = cSG_8;
				}
				/* SW4スイッチなら3桁目上点灯 */
				else if( (gDataWork[0] & 0x04) == 0x04 )
				{
					gLD3Buf = cSG_O2;
				}
				/* 販売スイッチ2なら3桁目下点灯 */
				else if( (gDataWork[0] & 0x40) == 0x40 )
				{
					gLD3Buf = cSG_O;
				}
				
				/* SW5スイッチ,返却スイッチなら4桁目上下点灯 */
				if( (gDataWork[0] & 0x88) == 0x88 )
				{
					gLD4Buf = cSG_8;
				}
				/* SW5スイッチなら4桁目上点灯 */
				else if( (gDataWork[0] & 0x08) == 0x08 )
				{
					gLD4Buf = cSG_O2;
				}
				/* 返却スイッチなら4桁目下点灯 */
				else if( (gDataWork[0] & 0x80) == 0x80 )
				{
					gLD4Buf = cSG_O;
				}
			}
			
			/* 両替スイッチ表示切り替え */
			if( gDataWork[1] == 1 )
			{
				gChangeSWSelBuf = 1;
			}
			
			/* 販売スイッチ1表示切り替え */
			if( gDataWork[2] == 1 )
			{
				gSaleSW1SelBuf = 1;
			}
			else if( gDataWork[2] == 2 )
			{
				gSaleSW1SdoBuf = 1;
			}
			
			/* 販売スイッチ2表示切り替え */
			if( gDataWork[3] == 1 )
			{
				gSaleSW2SelBuf = 1;
			}
			else if( gDataWork[3] == 2 )
			{
				gSaleSW2SdoBuf = 1;
			}
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspPrinTest()										*
*---------------:-------------------------------------------------------*
*	機能		:	プリンター通信テスト表示処理						*
************************************************************************/
void pDspPrinTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* テスト中 */
		case cMD_STEP02:
			pDspTableSet((unsigned char *)tBar, 1);		/* 処理中表示 */
			break;
		
		case cMD_STEP03:	/* 結果表示 */
			if( gDataWork[1] == 1 )
			{
				pDspTableSet((unsigned char *)tNg, 0);		/* 失敗表示 */
			}
			else
			{
				pDspTableSet((unsigned char *)tGood, 0);	/* 成功表示 */
			}
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspPcTest()										*
*---------------:-------------------------------------------------------*
*	機能		:	外部通信テスト表示処理								*
************************************************************************/
void pDspPcTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* テスト中 */
		case cMD_STEP02:
			pDspTableSet((unsigned char *)tBar, 1);		/* 処理中表示 */
			break;
		
		case cMD_STEP03:	/* 結果表示 */
			if( gDataWork[1] == 1 )
			{
				pDspTableSet((unsigned char *)tNg, 0);		/* 失敗表示 */
			}
			else
			{
				pDspTableSet((unsigned char *)tGood, 0);	/* 成功表示 */
			}
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspEepromTest()									*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROMテスト表示処理								*
************************************************************************/
void pDspEepromTest( void )
{
	switch( gModeStep )
	{
		case cMD_STEP00:
			gLD1Buf = tModeTable[gMode][0];
			gLD2Buf = tModeTable[gMode][1];
			gLD3Buf = tModeTable[gMode][2];
			gLD4Buf = tModeTable[gMode][3];
			break;
		
		case cMD_STEP01:	/* テスト中 */
			pDspTableSet((unsigned char *)tBar, 1);		/* 処理中表示 */
			break;
		
		case cMD_STEP02:	/* 結果表示 */
			if( gDataWork[0] == 1 )
			{
				pDspTableSet((unsigned char *)tNg, 0);		/* 失敗表示 */
			}
			else
			{
				pDspTableSet((unsigned char *)tGood, 0);	/* 成功表示 */
			}
			break;
		
		default:
			break;
	}
}


/************************************************************************
*	関数名		:	pDspTableSet()										*
*---------------:-------------------------------------------------------*
*	機能		:	テーブル表示データ設定処理							*
*	備考		:	num:1で点滅											*
************************************************************************/
void pDspTableSet( unsigned char *table, unsigned char num )
{
	if( gfSwitch == 0 && num == 1 )
	{
		gLD1Buf = cSG_SPS;
		gLD2Buf = cSG_SPS;
		gLD3Buf = cSG_SPS;
		gLD4Buf = cSG_SPS;
	}
	else
	{
		gLD1Buf = table[0];
		gLD2Buf = table[1];
		gLD3Buf = table[2];
		gLD4Buf = table[3];
	}
}


/************************************************************************
*	関数名		:	pDspSet()											*
*---------------:-------------------------------------------------------*
*	機能		:	手動表示データ設定処理								*
*	備考		:	num:指定ビットのみ点滅(例 num=0x03は1,2桁目が点滅)	*
************************************************************************/
void pDspSet( unsigned char data1, unsigned char data2, unsigned char data3, unsigned char data4, unsigned char num )
{
	if( gfSwitch == 0 )
	{
		if( (num & 0x08) > 0 )
		{
			gLD1Buf = cSG_SPS;
		}
		else
		{
			gLD1Buf = data1;
		}
		
		if( (num & 0x04) > 0 )
		{
			gLD2Buf = cSG_SPS;
		}
		else
		{
			gLD2Buf = data2;
		}
		
		if( (num & 0x02) > 0 )
		{
			gLD3Buf = cSG_SPS;
		}
		else
		{
			gLD3Buf = data3;
		}
		
		if( (num & 0x01) > 0 )
		{
			gLD4Buf = cSG_SPS;
		}
		else
		{
			gLD4Buf = data4;
		}
	}
	else
	{
		gLD1Buf = data1;
		gLD2Buf = data2;
		gLD3Buf = data3;
		gLD4Buf = data4;
	}
}


/************************************************************************
*	関数名		:	pDspErr()											*
*---------------:-------------------------------------------------------*
*	機能		:	エラー表示処理										*
************************************************************************/
void pDspErr( unsigned char err )
{
	unsigned char	data1,data2;
	
	data1 = tNoData[((err & 0xf0) >> 4)];
	data2 = tNoData[(err & 0x0f)];
	pDspSet(cSG_E, cSG_BAR, data1, data2, 0x0f);
}


/************************************************************************
*	関数名		:	pDspNoZeroSupSet()									*
*---------------:-------------------------------------------------------*
*	機能		:	ゼロサプレスなし表示データ設定処理					*
************************************************************************/
void pDspNoZeroSupSet( unsigned short num )
{
	unsigned char	data;
	
	if( num == 0 )
	{
		gLD1Buf = cSG_0;
		gLD2Buf = cSG_0;
		gLD3Buf = cSG_0;
		gLD4Buf = cSG_0;
	}
	else
	{
		/* 4桁目 */
		data = (unsigned char)((num / 1000) % 10);
		gLD1Buf = tNoData[data];
		
		/* 3桁目 */
		data = (unsigned char)((num / 100) % 10);
		gLD2Buf = tNoData[data];
		
		/* 2桁目 */
		data = (unsigned char)((num / 10) % 10);
		gLD3Buf = tNoData[data];
		
		/* 1桁目 */
		data = (unsigned char)(num % 10);
		gLD4Buf = tNoData[data];
	}
}


/************************************************************************
*	関数名		:	pDspZeroSupSet()									*
*---------------:-------------------------------------------------------*
*	機能		:	ゼロサプレスあり表示データ設定処理					*
************************************************************************/
void pDspZeroSupSet( unsigned short num, unsigned char num2, unsigned char num3 )
{
	unsigned char	data;
	
	if( gfSwitch == 0 && num3 == 1 )
	{
		gLD1Buf = cSG_SPS;
		gLD2Buf = cSG_SPS;
		gLD3Buf = cSG_SPS;
		gLD4Buf = cSG_SPS;
	}
	else
	{
		if( num == 0 )
		{
			gLD1Buf = cSG_SPS;
			gLD2Buf = cSG_SPS;
			gLD3Buf = cSG_SPS;
			gLD4Buf = cSG_0;
		}
		else
		{
			/* 4桁表示 */
			if( num2 >= 4 )
			{
				data = (unsigned char)((num / 1000) % 10);
				if( data > 0 )
				{
					gLD1Buf = tNoData[data];
				}
				else
				{
					gLD1Buf = cSG_SPS;
				}
			}
			else
			{
				gLD1Buf = cSG_SPS;
			}
			
			/* 3桁表示 */
			if( num2 >= 3 )
			{
				data = (unsigned char)((num / 100) % 10);
				if( data > 0 || gLD1Buf != cSG_SPS )
				{
					gLD2Buf = tNoData[data];
				}
				else
				{
					gLD2Buf = cSG_SPS;
				}
			}
			else
			{
				gLD1Buf = cSG_SPS;
			}
			
			/* 2桁表示 */
			if( num2 >= 2 )
			{
				data = (unsigned char)((num / 10) % 10);
				if( data > 0 || gLD2Buf != cSG_SPS )
				{
					gLD3Buf = tNoData[data];
				}
				else
				{
					gLD3Buf = cSG_SPS;
				}
			}
			else
			{
				gLD1Buf = cSG_SPS;
			}
			
			/* 1桁表示 */
			data = (unsigned char)(num % 10);
			gLD4Buf = tNoData[data];
		}
	}
}
