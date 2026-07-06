/************************************************************************
*	ファイル名	:	eeprom.c											*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM処理ソースファイル							*
************************************************************************/
#include "allinc.h"


/************************************************************************
*	関数名		:	mEeprom()											*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROMメイン処理									*
************************************************************************/
void mEeprom( void )
{
	unsigned long	msk;
	unsigned char	cnt;
	unsigned char	i;
	unsigned char	sumbuf;
	
	/* EEPROMの制御ポインタがある場合は実行 */
	if( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	else
	{
		/* 書き込み処理中でなければ書き込み要求確認 */
		if( gEepromReqNo == cNO_IDLE )
		{
			/* 書き込み要求ありなら内容確認 */
			if( gEepromWriteReq > 0 )
			{
				/* 全要求(32ビット)確認 */
				msk = 0x00000001;
				for( cnt=0; cnt<32; cnt++ )
				{
					/* 一致すれば書き込み要求を設定して確認終了 */
					if( gEepromWriteReq & msk )
					{
						gEepromReqNo = cnt+1;	/* 書き込み要求番号設定 */
						break;
					}
					msk <<= 1;		/* 次ビットチェック */
				}
			}
/* A200_02,A200_04<S> */
			/* 書き込み要求2ありなら内容確認 */
			else if( gEepromWriteReq2 > 0 )
			{
				/* 全要求(32ビット)確認 */
				msk = 0x00000001;
				for( cnt=32; cnt<64; cnt++ )
				{
					/* 一致すれば書き込み要求を設定して確認終了 */
					if( gEepromWriteReq2 & msk )
					{
						gEepromReqNo = cnt+1;	/* 書き込み要求番号設定 */
						break;
					}
					msk <<= 1;		/* 次ビットチェック */
				}
			}
/* A200_02,A200_04<E> */
			else
			{
				/* EEPROMサム値が正規に変更されていないならエラー */
				sumbuf = pEepromDataSum();
				if( gEepromRamSum != sumbuf )
				{
					gfEepromTrbl = 1;	/* 設定エラー(EEPROMサム値異常) */
				}
			}
		}
		/* 書き込み要求番号があればEEPROM書き込み */
		else
		{
			/* EEPROM書き込み処理 */
			switch( gEepromReqNo )
			{
				case cNO_CHANGE:		/* 両替回数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gChangeCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gChangeCounter & 0x00ff);
					
					gEepromTotalPtr[cNO_CHANGE] += 2;	/* トータルカウンタ書き込み位置更新 */
					
					/* トータルカウンタ書き込み位置一周ならクリア */
					if( gEepromTotalPtr[cNO_CHANGE] > 31 )
					{
						gEepromTotalPtr[cNO_CHANGE] = 0;	/* トータルカウンタ書き込み位置クリア */
					}
					
					pEepromWrite(cERM_CHANGE+gEepromTotalPtr[cNO_CHANGE], 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmChange = 0;			/* 両替トータル回数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_SALE1:		/* 商品1販売回数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gSale1Counter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gSale1Counter & 0x00ff);
					
					gEepromTotalPtr[cNO_SALE1] += 2;	/* トータルカウンタ書き込み位置更新 */
					
					/* トータルカウンタ書き込み位置一周ならクリア */
					if( gEepromTotalPtr[cNO_SALE1] > 31 )
					{
						gEepromTotalPtr[cNO_SALE1] = 0;	/* トータルカウンタ書き込み位置クリア */
					}
					
					pEepromWrite(cERM_SALE1+gEepromTotalPtr[cNO_SALE1], 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmSale1 = 0;				/* 商品1販売トータル回数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_SALE2:		/* 商品2販売回数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gSale2Counter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gSale2Counter & 0x00ff);
					
					gEepromTotalPtr[cNO_SALE2] += 2;	/* トータルカウンタ書き込み位置更新 */
					
					/* トータルカウンタ書き込み位置一周ならクリア */
					if( gEepromTotalPtr[cNO_SALE2] > 31 )
					{
						gEepromTotalPtr[cNO_SALE2] = 0;	/* トータルカウンタ書き込み位置クリア */
					}
					
					pEepromWrite(cERM_SALE2+gEepromTotalPtr[cNO_SALE2], 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmSale2 = 0;				/* 商品2販売トータル回数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_ITEM1OUT:		/* 商品1販売個数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gItem1OutCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gItem1OutCounter & 0x00ff);
					
					gEepromTotalPtr[cNO_ITEM1OUT] += 2;	/* トータルカウンタ書き込み位置更新 */
					
					/* トータルカウンタ書き込み位置一周ならクリア */
					if( gEepromTotalPtr[cNO_ITEM1OUT] > 31 )
					{
						gEepromTotalPtr[cNO_ITEM1OUT] = 0;	/* トータルカウンタ書き込み位置クリア */
					}
					
					pEepromWrite(cERM_ITEM1OUT+gEepromTotalPtr[cNO_ITEM1OUT], 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmItem1Out = 0;			/* 商品1販売トータル個数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_ITEM2OUT:		/* 商品2販売個数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gItem2OutCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gItem2OutCounter & 0x00ff);
					
					gEepromTotalPtr[cNO_ITEM2OUT] += 2;	/* トータルカウンタ書き込み位置更新 */
					
					/* トータルカウンタ書き込み位置一周ならクリア */
					if( gEepromTotalPtr[cNO_ITEM2OUT] > 31 )
					{
						gEepromTotalPtr[cNO_ITEM2OUT] = 0;	/* トータルカウンタ書き込み位置クリア */
					}
					
					pEepromWrite(cERM_ITEM2OUT+gEepromTotalPtr[cNO_ITEM2OUT], 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmItem2Out = 0;			/* 商品2販売トータル個数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_RETURN:		/* つり銭返却回数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gReturnCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gReturnCounter & 0x00ff);
					
					gEepromTotalPtr[cNO_RETURN] += 2;	/* トータルカウンタ書き込み位置更新 */
					
					/* トータルカウンタ書き込み位置一周ならクリア */
					if( gEepromTotalPtr[cNO_RETURN] > 31 )
					{
						gEepromTotalPtr[cNO_RETURN] = 0;	/* トータルカウンタ書き込み位置クリア */
					}
					
					pEepromWrite(cERM_RETURN+gEepromTotalPtr[cNO_RETURN], 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmReturn = 0;			/* つり銭返却トータル回数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_100IN:		/* 100円入金枚数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gCoin100Counter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gCoin100Counter & 0x00ff);
					
					gEepromTotalPtr[cNO_100IN] += 2;	/* トータルカウンタ書き込み位置更新 */
					
					/* トータルカウンタ書き込み位置一周ならクリア */
					if( gEepromTotalPtr[cNO_100IN] > 31 )
					{
						gEepromTotalPtr[cNO_100IN] = 0;	/* トータルカウンタ書き込み位置クリア */
					}
					
					pEepromWrite(cERM_100IN+gEepromTotalPtr[cNO_100IN], 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErm100In = 0;				/* 100円入金トータル枚数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_500IN:		/* 500円入金枚数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gCoin500Counter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gCoin500Counter & 0x00ff);
					
					gEepromTotalPtr[cNO_500IN] += 2;	/* トータルカウンタ書き込み位置更新 */
					
					/* トータルカウンタ書き込み位置一周ならクリア */
					if( gEepromTotalPtr[cNO_500IN] > 31 )
					{
						gEepromTotalPtr[cNO_500IN] = 0;	/* トータルカウンタ書き込み位置クリア */
					}
					
					pEepromWrite(cERM_500IN+gEepromTotalPtr[cNO_500IN], 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErm500In = 0;				/* 500円入金トータル枚数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_1000IN:		/* 1000円入金枚数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gBill1000Counter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gBill1000Counter & 0x00ff);
					
					gEepromTotalPtr[cNO_1000IN] += 2;	/* トータルカウンタ書き込み位置更新 */
					
					/* トータルカウンタ書き込み位置一周ならクリア */
					if( gEepromTotalPtr[cNO_1000IN] > 31 )
					{
						gEepromTotalPtr[cNO_1000IN] = 0;	/* トータルカウンタ書き込み位置クリア */
					}
					
					pEepromWrite(cERM_1000IN+gEepromTotalPtr[cNO_1000IN], 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErm1000In = 0;			/* 1000円入金トータル枚数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_100OUT:		/* 100円払い出し枚数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gCoin100OutCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gCoin100OutCounter & 0x00ff);
					
					gEepromTotalPtr[cNO_100OUT] += 2;	/* トータルカウンタ書き込み位置更新 */
					
					/* トータルカウンタ書き込み位置一周ならクリア */
					if( gEepromTotalPtr[cNO_100OUT] > 31 )
					{
						gEepromTotalPtr[cNO_100OUT] = 0;	/* トータルカウンタ書き込み位置クリア */
					}
					
					pEepromWrite(cERM_100OUT+gEepromTotalPtr[cNO_100OUT], 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErm100Out = 0;			/* 100円払い出しトータル枚数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_PULSE:		/* 外部パルス回数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gPulseCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gPulseCounter & 0x00ff);
					
					gEepromTotalPtr[cNO_PULSE] += 2;	/* トータルカウンタ書き込み位置更新 */
					
					/* トータルカウンタ書き込み位置一周ならクリア */
					if( gEepromTotalPtr[cNO_PULSE] > 31 )
					{
						gEepromTotalPtr[cNO_PULSE] = 0;	/* トータルカウンタ書き込み位置クリア */
					}
					
					pEepromWrite(cERM_PULSE+gEepromTotalPtr[cNO_PULSE], 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmPulse = 0;				/* 外部パルストータル回数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_CL:	/* 出荷状態 */
					gEepromDataWork[0] = gSetClear;					/* 値更新 */
					pEepromWrite(cERM_CL, 1, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmCl = 0;				/* 出荷状態書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_UNO:	/* 機械№ */
					gEepromDataWork[0] = gUnitNo;					/* 値更新 */
					pEepromWrite(cERM_UNO, 1, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUno = 0;				/* 機械№書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_PRICE1:	/* 商品1販売金額 */
					gEepromDataWork[0] = gPrice1;							/* 値更新 */
					pEepromWrite(cERM_PRICE1, 1, &gEepromDataWork[0]);		/* 書き込み */
					
					gfErmPrice1 = 0;			/* 商品1販売金額書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_PRICE2:	/* 商品2販売金額 */
					gEepromDataWork[0] = gPrice2;							/* 値更新 */
					pEepromWrite(cERM_PRICE2, 1, &gEepromDataWork[0]);		/* 書き込み */
					
					gfErmPrice2 = 0;			/* 商品2販売金額書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_COUNT1:	/* 商品1販売個数 */
					gEepromDataWork[0] = gCount1;							/* 値更新 */
					pEepromWrite(cERM_COUNT1, 1, &gEepromDataWork[0]);		/* 書き込み */
					
					gfErmCount1 = 0;			/* 商品1販売個数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_COUNT2:	/* 商品2販売個数 */
					gEepromDataWork[0] = gCount2;							/* 値更新 */
					pEepromWrite(cERM_COUNT2, 1, &gEepromDataWork[0]);		/* 書き込み */
					
					gfErmCount2 = 0;			/* 商品2販売個数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_MONEYRTN:	/* 残金返却 */
					gEepromDataWork[0] = gMoneyRtn;							/* 値更新 */
					pEepromWrite(cERM_MONEYRTN, 1, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmMoneyRtn = 0;			/* 残金返却書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
/* A200_02<S> */
				case cNO_ERRDISP:	/* エラー表示 */
					gEepromDataWork[0] = gErrDisp;						/* 値更新 */
					pEepromWrite(cERM_ERRDISP, 1, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmErrDisp = 0;			/* エラー表示書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
/* A200_02<E> */
/* A200_04<S> */
				case cNO_SALEOUT:	/* 売上払い出し枚数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gSaleOut & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gSaleOut & 0x00ff);
					pEepromWrite(cERM_SALEOUT, 2, &gEepromDataWork[0]);		/* 書き込み */
					
					gfErmSaleOut = 0;			/* 売上払い出し枚数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
/* A200_04<E> */
/* A202_02<S> */
				case cNO_PRINMODE:	/* プリンタモード */
					gEepromDataWork[0] = gPrinterMode;						/* 値更新 */
					pEepromWrite(cERM_PRINMODE, 1, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmPrinMode = 0;			/* プリンタモード書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
/* A202_02<E> */
/* gA01_03<S> */
				case cNO_HOPPERCNT:		/* ホッパー動作回数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gHopperCounter & 0xff000000) >> 24);
					gEepromDataWork[1] = (unsigned char)((gHopperCounter & 0x00ff0000) >> 16);
					gEepromDataWork[2] = (unsigned char)((gHopperCounter & 0x0000ff00) >>  8);
					gEepromDataWork[3] = (unsigned char)(gHopperCounter & 0x000000ff);
					pEepromWrite(cERM_HOPPERCNT, 4 , &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmHopperCnt = 0;			/* ホッパー動作回数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_HOPPERMENT:	/* ホッパー劣化状態 */
					gEepromDataWork[0] = gHopperMente;						/* 値更新 */
					pEepromWrite(cERM_HOPPERMENT, 1 , &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmHopperMent = 0;		/* ホッパー劣化状態書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
/* gA01_03<E> */
				case cNO_UPCHANGE:		/* 更新時両替回数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gChangePrevCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gChangePrevCounter & 0x00ff);
					pEepromWrite(cERM_UPCHANGE, 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUpChange = 0;			/* 更新時両替回数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_UPSALE1:		/* 更新時商品1販売回数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gSale1PrevCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gSale1PrevCounter & 0x00ff);
					pEepromWrite(cERM_UPSALE1, 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUpSale1 = 0;			/* 更新時商品1販売回数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_UPSALE2:		/* 更新時商品2販売回数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gSale2PrevCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gSale2PrevCounter & 0x00ff);
					pEepromWrite(cERM_UPSALE2, 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUpSale2 = 0;			/* 更新時商品2販売回数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_UPITEM1OUT:	/* 更新時商品1販売個数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gItem1OutPrevCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gItem1OutPrevCounter & 0x00ff);
					pEepromWrite(cERM_UPITEM1OUT, 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUpItem1Out = 0;		/* 更新時商品1販売個数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_UPITEM2OUT:	/* 更新時商品2販売個数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gItem2OutPrevCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gItem2OutPrevCounter & 0x00ff);
					pEepromWrite(cERM_UPITEM2OUT, 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUpItem2Out = 0;		/* 更新時商品2販売個数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_UPRETURN:		/* 更新時つり銭返却回数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gReturnPrevCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gReturnPrevCounter & 0x00ff);
					pEepromWrite(cERM_UPRETURN, 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUpReturn = 0;			/* 更新時つり銭返却回数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_UP100IN:		/* 更新時100円入金枚数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gCoin100PrevCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gCoin100PrevCounter & 0x00ff);
					pEepromWrite(cERM_UP100IN, 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUp100In = 0;			/* 更新時100円入金枚数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_UP500IN:		/* 更新時500円入金枚数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gCoin500PrevCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gCoin500PrevCounter & 0x00ff);
					pEepromWrite(cERM_UP500IN, 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUp500In = 0;			/* 更新時500円入金枚数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_UP1000IN:		/* 更新時1000円入金枚数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gBill1000PrevCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gBill1000PrevCounter & 0x00ff);
					pEepromWrite(cERM_UP1000IN, 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUp1000In = 0;			/* 更新時1000円入金枚数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_UP100OUT:		/* 更新時100円払い出し枚数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gCoin100OutPrevCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gCoin100OutPrevCounter & 0x00ff);
					pEepromWrite(cERM_UP100OUT, 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUp100Out = 0;			/* 更新時100円払い出し枚数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_UPPULSE:		/* 更新時外部パルス回数 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)((gPulsePrevCounter & 0xff00) >> 8);
					gEepromDataWork[1] = (unsigned char)(gPulsePrevCounter & 0x00ff);
					pEepromWrite(cERM_UPPULSE, 2, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUpPulse = 0;			/* 更新時外部パルス回数書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_UPCLOCK:		/* 更新時刻 */
					/* 値更新 */
					gEepromDataWork[0] = (unsigned char)(gClockUpdate.Year);
					gEepromDataWork[1] = gClockUpdate.Month;
					gEepromDataWork[2] = gClockUpdate.Day;
					gEepromDataWork[3] = gClockUpdate.Hour;
					gEepromDataWork[4] = gClockUpdate.Minits;
					pEepromWrite(cERM_UPCLOCK, 5, &gEepromDataWork[0]);	/* 書き込み */
					
					gfErmUpClock = 0;			/* 更新時刻書き込み要求クリア */
					gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					break;
				
				case cNO_EROMTEST:		/* EEPROMテスト */
					/* EEPROMテストNGなら終了 */
					if( gfEepromTrbl == 1 )
					{
						gfErmTest = 0;				/* EEPROMテスト要求クリア */
						gEepromTestCnt = 0;			/* EEPROMテスト用カウントクリア */
						gEepromTestAdd = 0;			/* EEPROMテスト用アドレスクリア */
						gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					}
					else
					{
						/* 読み込み→反転値書き込み(値比較) */
						if( gEepromTestCnt == 0 )
						{
							gEepromTestCnt = 1;
							pEepromRead(gEepromTestAdd, 16, &gEepromDataWork[0]);	/* 読み込み */
						}
						else if( gEepromTestCnt == 1 )
						{
							gEepromTestCnt = 2;
							
							/* 読み込み値保存,反転 */
							for( i=0; i<16; i++ )
							{
								gEepromTestData[i] = gEepromDataWork[i];
								gEepromDataWork[i] = ~gEepromDataWork[i];
							}
							
							pEepromWrite(gEepromTestAdd, 16, &gEepromDataWork[0]);	/* 反転値書き込み */
						}
						else if( gEepromTestCnt == 2 )
						{
							gEepromTestCnt = 3;
							pEepromWrite(gEepromTestAdd, 16, &gEepromTestData[0]);	/* 元データ書き込み */
						}
						else if( gEepromTestCnt == 3 )
						{
							gEepromTestCnt = 0;
							gEepromTestAdd += 16;	/* 次アドレス */
							
							/* 最終アドレス超えなら完了 */
							if( gEepromTestAdd > cERM_END )
							{
								gfErmTest = 0;				/* EEPROMテスト要求クリア */
								gEepromTestAdd = 0;			/* EEPROMテスト用アドレスクリア */
								gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
							}
						}
						else
						{
							gEepromTestCnt = 0;		/* EEPROMテスト用カウントクリア */
						}
					}
					break;
				
				case cNO_EROMCL:		/* EEPROMクリア */
					/* EEPROM読み書き失敗なら終了 */
					if( gfEepromTrbl == 1 )
					{
						gfErmAllCl = 0;				/* EEPROMクリア要求クリア */
						gEepromTestCnt = 0;			/* EEPROMテスト用カウントクリア */
						gEepromTestAdd = 0;			/* EEPROMテスト用アドレスクリア */
						gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
					}
					else
					{
						if( gEepromTestCnt == 0 )
						{
							gEepromTestCnt = 1;
							
							/* 書き込み値設定 */
							for( i=0; i<16; i++ )
							{
								gEepromDataWork[i] = 0x00;
							}
							
							pEepromWrite(gEepromTestAdd, 16, &gEepromDataWork[0]);	/* 0x00書き込み */
						}
						else if( gEepromTestCnt == 1 )
						{
							gEepromTestCnt = 0;
							gEepromTestAdd += 16;	/* 次アドレス */
							
							/* 最終アドレス超えなら初期値設定 */
							if( gEepromTestAdd > cERM_END )
							{
								gEepromTestCnt = 2;
							}
						}
						else if( gEepromTestCnt == 2 )
						{
							/* トータルカウンタ書き込み位置クリア */
							gEepromTotalPtr[cNO_CHANGE] = 0;
							gEepromTotalPtr[cNO_SALE1] = 0;
							gEepromTotalPtr[cNO_SALE2] = 0;
							gEepromTotalPtr[cNO_ITEM1OUT] = 0;
							gEepromTotalPtr[cNO_ITEM2OUT] = 0;
							gEepromTotalPtr[cNO_RETURN] = 0;
							gEepromTotalPtr[cNO_100IN] = 0;
							gEepromTotalPtr[cNO_500IN] = 0;
							gEepromTotalPtr[cNO_1000IN] = 0;
							gEepromTotalPtr[cNO_100OUT] = 0;
							gEepromTotalPtr[cNO_PULSE] = 0;
							
							/* トータルカウンタクリア */
							gChangeCounter = 0;			/* 両替トータル回数 */
							gSale1Counter = 0;			/* 商品1販売トータル回数 */
							gSale2Counter = 0;			/* 商品2販売トータル回数 */
							gItem1OutCounter = 0;		/* 商品1販売トータル個数 */
							gItem2OutCounter = 0;		/* 商品2販売トータル個数 */
							gReturnCounter = 0;			/* つり銭返却トータル回数 */
							gCoin100Counter = 0;		/* 100円入金トータル枚数 */
							gCoin500Counter = 0;		/* 500円入金トータル枚数 */
							gBill1000Counter = 0;		/* 1000円入金トータル枚数 */
							gCoin100OutCounter = 0;		/* 100円払い出しトータル枚数 */
							gPulseCounter = 0;			/* 外部パルストータル回数 */
							
							gSetClear = 0;	/* 出荷状態クリア */
							gMoneyRtn = 0;	/* 残金返却クリア */
							gSaleOut = 0;	/* 売上払い出し枚数クリア */	/* A200_04 */
							gPrinterMode = 0;	/* プリンタモードクリア */	/* A202_02 */
/* gA01_03<S> */
							gHopperCounter = 0;			/* ホッパー動作回数クリア */
							gHopperMente = 0;			/* ホッパー劣化状態クリア */
/* gA01_03<E> */
							
							/* 更新時カウンタクリア */
							gChangePrevCounter = 0;			/* 更新時両替回数 */
							gSale1PrevCounter = 0;			/* 更新時商品1販売回数 */
							gSale2PrevCounter = 0;			/* 更新時商品2販売回数 */
							gItem1OutPrevCounter = 0;		/* 更新時商品1販売個数 */
							gItem2OutPrevCounter = 0;		/* 更新時商品2販売個数 */
							gReturnPrevCounter = 0;			/* 更新時つり銭返却回数 */
							gCoin100PrevCounter = 0;		/* 更新時100円入金枚数 */
							gCoin500PrevCounter = 0;		/* 更新時500円入金枚数 */
							gBill1000PrevCounter = 0;		/* 更新時1000円入金枚数 */
							gCoin100OutPrevCounter = 0;		/* 更新時100円払い出し枚数 */
							gPulsePrevCounter = 0;			/* 更新時外部パルス回数 */
							
							/* 更新時刻クリア */
							gClockUpdate.Year = 0;		/* 更新年 */
							gClockUpdate.Month = 0;		/* 更新月 */
							gClockUpdate.Day = 0;		/* 更新日 */
							gClockUpdate.Hour = 0;		/* 更新時 */
							gClockUpdate.Minits = 0;	/* 更新分 */
							
							/* EEPROM書き込み */
							gUnitNo = 1;	/* 機械№更新 */
							gfErmUno = 1;	/* 機械№書き込み要求 */
							
							gPrice1 = 1;		/* 商品1販売金額更新 */
							gfErmPrice1 = 1;	/* 商品1販売金額書き込み要求 */
							
							gPrice2 = 1;		/* 商品2販売金額更新 */
							gfErmPrice2 = 1;	/* 商品2販売金額書き込み要求 */
							
							gCount1 = 1;		/* 商品1販売個数更新 */
							gfErmCount1 = 1;	/* 商品1販売個数書き込み要求 */
							
							gCount2 = 1;		/* 商品2販売個数更新 */
							gfErmCount2 = 1;	/* 商品2販売個数書き込み要求 */
/* A200_02<S> */
							gErrDisp = 1;		/* エラー表示更新 */
							gfErmErrDisp = 1;	/* エラー表示書き込み要求 */
/* A200_02<E> */
							gfErmAllCl = 0;				/* EEPROMクリア要求クリア */
							gEepromTestCnt = 0;			/* EEPROMテスト用カウントクリア */
							gEepromTestAdd = 0;			/* EEPROMテスト用アドレスクリア */
							gEepromReqNo = cNO_IDLE;	/* 書き込み要求番号クリア */
						}
						else
						{
							gEepromTestCnt = 0;		/* EEPROMテスト用カウントクリア */
						}
					}
					break;
			}
			
			/* 処理完了ならサム値更新 */
			if( gEepromReqNo == cNO_IDLE )
			{
				gEepromRamSum = pEepromDataSum();		/* EEPROMサム値更新 */
			}
		}
	}
}


/************************************************************************
*	関数名		:	pEepromInit()										*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM初期確認処理									*
************************************************************************/
void pEepromInit( void )
{
	/* 最終データ読み込み */
	pEepromRead(cERM_END, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み反転値書き込み */
	gEepromDataWork[1] = gEepromDataWork[0];
	gEepromDataWork[0] = ~gEepromDataWork[1];
	pEepromWrite(cERM_END, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 元データ書き込み */
	gEepromDataWork[0] = gEepromDataWork[1];
	pEepromWrite(cERM_END, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
}


/************************************************************************
*	関数名		:	pEepromSetting()									*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM設定読み込み処理								*
************************************************************************/
void pEepromSetting( void )
{
	unsigned char	i;
	unsigned short	rddt;
	unsigned char	md;
	
	/* 両替トータル回数 */
	pEepromRead(cERM_CHANGE, 32, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 最大値確認 */
	gChangeCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gChangeCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	gEepromTotalPtr[cNO_CHANGE] = 0;	/* トータルカウンタ書き込み位置クリア */
	
	for( i=2; i<32; i+=2 )
	{
		rddt = (unsigned short)((gEepromDataWork[i] << 8) & 0xff00);
		rddt |= (unsigned short)(gEepromDataWork[i+1] & 0x00ff);
		
		/* 次データが大きければ更新 */
/* A203_02<S> */
//		if( gChangeCounter < rddt )
		if((( gChangeCounter < rddt ) && (( rddt - gChangeCounter ) <= 200 )) ||
		   (( gChangeCounter >= 9800 ) && ( rddt <= 200 )))
/* A203_02<E> */
		{
			gChangeCounter = rddt;
			gEepromTotalPtr[cNO_CHANGE] = i;	/* トータルカウンタ書き込み位置更新 */
		}
		else
		{
			break;
		}
	}
	
	/* 値確認 */
	if( gChangeCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 商品1販売トータル回数 */
	pEepromRead(cERM_SALE1, 32, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 最大値確認 */
	gSale1Counter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gSale1Counter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	gEepromTotalPtr[cNO_SALE1] = 0;		/* トータルカウンタ書き込み位置クリア */
	
	for( i=2; i<32; i+=2 )
	{
		rddt = (unsigned short)((gEepromDataWork[i] << 8) & 0xff00);
		rddt |= (unsigned short)(gEepromDataWork[i+1] & 0x00ff);
		
		/* 次データが大きければ更新 */
/* A203_02<S> */
//		if( gSale1Counter < rddt )
		if((( gSale1Counter < rddt ) && (( rddt - gSale1Counter ) <= 200 )) ||
		   (( gSale1Counter >= 9800 ) && ( rddt <= 200 )))
/* A203_02<E> */
		{
			gSale1Counter = rddt;
			gEepromTotalPtr[cNO_SALE1] = i;		/* トータルカウンタ書き込み位置更新 */
		}
		else
		{
			break;
		}
	}
	
	/* 値確認 */
	if( gSale1Counter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 商品2販売トータル回数 */
	pEepromRead(cERM_SALE2, 32, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 最大値確認 */
	gSale2Counter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gSale2Counter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	gEepromTotalPtr[cNO_SALE2] = 0;		/* トータルカウンタ書き込み位置クリア */
	
	for( i=2; i<32; i+=2 )
	{
		rddt = (unsigned short)((gEepromDataWork[i] << 8) & 0xff00);
		rddt |= (unsigned short)(gEepromDataWork[i+1] & 0x00ff);
		
		/* 次データが大きければ更新 */
/* A203_02<S> */
//		if( gSale2Counter < rddt )
		if((( gSale2Counter < rddt ) && (( rddt - gSale2Counter ) <= 200 )) ||
		   (( gSale2Counter >= 9800 ) && ( rddt <= 200 )))
/* A203_02<E> */
		{
			gSale2Counter = rddt;
			gEepromTotalPtr[cNO_SALE2] = i;		/* トータルカウンタ書き込み位置更新 */
		}
		else
		{
			break;
		}
	}
	
	/* 値確認 */
	if( gSale2Counter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 商品1販売トータル個数 */
	pEepromRead(cERM_ITEM1OUT, 32, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 最大値確認 */
	gItem1OutCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gItem1OutCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	gEepromTotalPtr[cNO_ITEM1OUT] = 0;		/* トータルカウンタ書き込み位置クリア */
	
	for( i=2; i<32; i+=2 )
	{
		rddt = (unsigned short)((gEepromDataWork[i] << 8) & 0xff00);
		rddt |= (unsigned short)(gEepromDataWork[i+1] & 0x00ff);
		
		/* 次データが大きければ更新 */
/* A203_02<S> */
//		if( gItem1OutCounter < rddt )
		if((( gItem1OutCounter < rddt ) && (( rddt - gItem1OutCounter ) <= 200 )) ||
		   (( gItem1OutCounter >= 9800 ) && ( rddt <= 200 )))
/* A203_02<E> */
		{
			gItem1OutCounter = rddt;
			gEepromTotalPtr[cNO_ITEM1OUT] = i;		/* トータルカウンタ書き込み位置更新 */
		}
		else
		{
			break;
		}
	}
	
	/* 値確認 */
	if( gItem1OutCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 商品2販売トータル個数 */
	pEepromRead(cERM_ITEM2OUT, 32, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 最大値確認 */
	gItem2OutCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gItem2OutCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	gEepromTotalPtr[cNO_ITEM2OUT] = 0;		/* トータルカウンタ書き込み位置クリア */
	
	for( i=2; i<32; i+=2 )
	{
		rddt = (unsigned short)((gEepromDataWork[i] << 8) & 0xff00);
		rddt |= (unsigned short)(gEepromDataWork[i+1] & 0x00ff);
		
		/* 次データが大きければ更新 */
/* A203_02<S> */
//		if( gItem2OutCounter < rddt )
		if((( gItem2OutCounter < rddt ) && (( rddt - gItem2OutCounter ) <= 200 )) ||
		   (( gItem2OutCounter >= 9800 ) && ( rddt <= 200 )))
/* A203_02<E> */
		{
			gItem2OutCounter = rddt;
			gEepromTotalPtr[cNO_ITEM2OUT] = i;		/* トータルカウンタ書き込み位置更新 */
		}
		else
		{
			break;
		}
	}
	
	/* 値確認 */
	if( gItem2OutCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* つり銭返却トータル回数 */
	pEepromRead(cERM_RETURN, 32, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 最大値確認 */
	gReturnCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gReturnCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	gEepromTotalPtr[cNO_RETURN] = 0;	/* トータルカウンタ書き込み位置クリア */
	
	for( i=2; i<32; i+=2 )
	{
		rddt = (unsigned short)((gEepromDataWork[i] << 8) & 0xff00);
		rddt |= (unsigned short)(gEepromDataWork[i+1] & 0x00ff);
		
		/* 次データが大きければ更新 */
/* A203_02<S> */
//		if( gReturnCounter < rddt )
		if((( gReturnCounter < rddt ) && (( rddt - gReturnCounter ) <= 200 )) ||
		   (( gReturnCounter >= 9800 ) && ( rddt <= 200 )))
/* A203_02<E> */
		{
			gReturnCounter = rddt;
			gEepromTotalPtr[cNO_RETURN] = i;	/* トータルカウンタ書き込み位置更新 */
		}
		else
		{
			break;
		}
	}
	
	/* 値確認 */
	if( gReturnCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 100円入金トータル枚数 */
	pEepromRead(cERM_100IN, 32, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 最大値確認 */
	gCoin100Counter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gCoin100Counter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	gEepromTotalPtr[cNO_100IN] = 0;		/* トータルカウンタ書き込み位置クリア */
	
	for( i=2; i<32; i+=2 )
	{
		rddt = (unsigned short)((gEepromDataWork[i] << 8) & 0xff00);
		rddt |= (unsigned short)(gEepromDataWork[i+1] & 0x00ff);
		
		/* 次データが大きければ更新 */
/* A203_02<S> */
//		if( gCoin100Counter < rddt )
		if((( gCoin100Counter < rddt ) && (( rddt - gCoin100Counter ) <= 200 )) ||
		   (( gCoin100Counter >= 9800 ) && ( rddt <= 200 )))
/* A203_02<E> */
		{
			gCoin100Counter = rddt;
			gEepromTotalPtr[cNO_100IN] = i;		/* トータルカウンタ書き込み位置更新 */
		}
		else
		{
			break;
		}
	}
	
	/* 値確認 */
	if( gCoin100Counter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 500円入金トータル枚数 */
	pEepromRead(cERM_500IN, 32, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 最大値確認 */
	gCoin500Counter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gCoin500Counter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	gEepromTotalPtr[cNO_500IN] = 0;		/* トータルカウンタ書き込み位置クリア */
	
	for( i=2; i<32; i+=2 )
	{
		rddt = (unsigned short)((gEepromDataWork[i] << 8) & 0xff00);
		rddt |= (unsigned short)(gEepromDataWork[i+1] & 0x00ff);
		
		/* 次データが大きければ更新 */
/* A203_02<S> */
//		if( gCoin500Counter < rddt )
		if((( gCoin500Counter < rddt ) && (( rddt - gCoin500Counter ) <= 200 )) ||
		   (( gCoin500Counter >= 9800 ) && ( rddt <= 200 )))
/* A203_02<E> */
		{
			gCoin500Counter = rddt;
			gEepromTotalPtr[cNO_500IN] = i;		/* トータルカウンタ書き込み位置更新 */
		}
		else
		{
			break;
		}
	}
	
	/* 値確認 */
	if( gCoin500Counter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 1000円入金トータル枚数 */
	pEepromRead(cERM_1000IN, 32, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 最大値確認 */
	gBill1000Counter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gBill1000Counter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	gEepromTotalPtr[cNO_1000IN] = 0;	/* トータルカウンタ書き込み位置クリア */
	
	for( i=2; i<32; i+=2 )
	{
		rddt = (unsigned short)((gEepromDataWork[i] << 8) & 0xff00);
		rddt |= (unsigned short)(gEepromDataWork[i+1] & 0x00ff);
		
		/* 次データが大きければ更新 */
/* A203_02<S> */
//		if( gBill1000Counter < rddt )
		if((( gBill1000Counter < rddt ) && (( rddt - gBill1000Counter ) <= 200 )) ||
		   (( gBill1000Counter >= 9800 ) && ( rddt <= 200 )))
/* A203_02<E> */
		{
			gBill1000Counter = rddt;
			gEepromTotalPtr[cNO_1000IN] = i;	/* トータルカウンタ書き込み位置更新 */
		}
		else
		{
			break;
		}
	}
	
	/* 値確認 */
	if( gBill1000Counter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 100円払い出しトータル枚数 */
	pEepromRead(cERM_100OUT, 32, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 最大値確認 */
	gCoin100OutCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gCoin100OutCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	gEepromTotalPtr[cNO_100OUT] = 0;	/* トータルカウンタ書き込み位置クリア */
	
	for( i=2; i<32; i+=2 )
	{
		rddt = (unsigned short)((gEepromDataWork[i] << 8) & 0xff00);
		rddt |= (unsigned short)(gEepromDataWork[i+1] & 0x00ff);
		
		/* 次データが大きければ更新 */
/* A203_02<S> */
//		if( gCoin100OutCounter < rddt )
		if((( gCoin100OutCounter < rddt ) && (( rddt - gCoin100OutCounter ) <= 200 )) ||
		   (( gCoin100OutCounter >= 9800 ) && ( rddt <= 200 )))
/* A203_02<E> */
		{
			gCoin100OutCounter = rddt;
			gEepromTotalPtr[cNO_100OUT] = i;	/* トータルカウンタ書き込み位置更新 */
		}
		else
		{
			break;
		}
	}
	
	/* 値確認 */
	if( gCoin100OutCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 外部パルストータル回数 */
	pEepromRead(cERM_PULSE, 32, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 最大値確認 */
	gPulseCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gPulseCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	gEepromTotalPtr[cNO_PULSE] = 0;		/* トータルカウンタ書き込み位置クリア */
	
	for( i=2; i<32; i+=2 )
	{
		rddt = (unsigned short)((gEepromDataWork[i] << 8) & 0xff00);
		rddt |= (unsigned short)(gEepromDataWork[i+1] & 0x00ff);
		
		/* 次データが大きければ更新 */
/* A203_02<S> */
//		if( gPulseCounter < rddt )
		if((( gPulseCounter < rddt ) && (( rddt - gPulseCounter ) <= 200 )) ||
		   (( gPulseCounter >= 9800 ) && ( rddt <= 200 )))
/* A203_02<E> */
		{
			gPulseCounter = rddt;
			gEepromTotalPtr[cNO_PULSE] = i;		/* トータルカウンタ書き込み位置更新 */
		}
		else
		{
			break;
		}
	}
	
	/* 値確認 */
	if( gPulseCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 出荷状態 */
	pEepromRead(cERM_CL, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gSetClear = gEepromDataWork[0];
	
	/* 値確認 */
	if( gSetClear > 1 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 機械№ */
	pEepromRead(cERM_UNO, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gUnitNo = gEepromDataWork[0];
	
	/* 値確認 */
	if( gUnitNo < 1 && gUnitNo > 99 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 商品1販売金額 */
	pEepromRead(cERM_PRICE1, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gPrice1 = gEepromDataWork[0];
	
	/* 値確認 */
	if( gPrice1 < 1 && gPrice1 > cMONEY_MAX )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 商品2販売金額 */
	pEepromRead(cERM_PRICE2, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gPrice2 = gEepromDataWork[0];
	
	/* 値確認 */
	if( gPrice2 < 1 && gPrice2 > cMONEY_MAX )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 商品1販売個数 */
	pEepromRead(cERM_COUNT1, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gCount1 = gEepromDataWork[0];
	
	/* 値確認 */
	if( gCount1 < 1 && gCount1 > 2 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 商品2販売個数 */
	pEepromRead(cERM_COUNT2, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gCount2 = gEepromDataWork[0];
	
	/* 値確認 */
	if( gCount2 < 1 && gCount2 > 2 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 残金返却 */
	pEepromRead(cERM_MONEYRTN, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gMoneyRtn = gEepromDataWork[0];
	
	/* 値確認 */
	if( gMoneyRtn > 1 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
/* A200_02<S> */
	/* エラー表示 */
	pEepromRead(cERM_ERRDISP, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gErrDisp = gEepromDataWork[0];
	
	/* 値確認 */
	if( gErrDisp > 1 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
/* A200_02<E> */
	
/* A200_04<S> */
	/* 売上払い出し枚数 */
	pEepromRead(cERM_SALEOUT, 2, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gSaleOut = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gSaleOut |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	
	/* 値確認 */
	if( gSaleOut > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
/* A200_04<E> */
	
/* A202_02<S> */
	/* プリンタモード */
	pEepromRead(cERM_PRINMODE, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gPrinterMode = gEepromDataWork[0];
	
	/* 値確認 */
	if( gPrinterMode > 2 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
/* A202_02<E> */
/* gA01_03<S> */
	/* ホッパー動作回数 */
	pEepromRead(cERM_HOPPERCNT, 4, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	/* 読み込み値設定 */
	gHopperCounter  = (unsigned long)((gEepromDataWork[0] << 24) & 0xff000000);
	gHopperCounter |= (unsigned long)((gEepromDataWork[1] << 16) & 0x00ff0000);
	gHopperCounter |= (unsigned long)((gEepromDataWork[2] << 8) & 0x0000ff00);
	gHopperCounter |= (unsigned long)(gEepromDataWork[3] & 0x000000ff);
	
	/* 値確認 */
	if( gHopperCounter > 9999999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* ホッパー劣化状態 */
	pEepromRead(cERM_HOPPERMENT, 1, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	/* 読み込み値設定 */
	gHopperMente = gEepromDataWork[0];
	
	/* 値確認 */
	if( gHopperMente > 4 || gHopperMente == 3 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
/* gA01_03<E> */
/* A205_02<S> */
	/* ホッパー劣化状態に応じて青LEDの点滅周期をセット */
	else
	{
		/* HPL2 */
		if( gHopperMente == cHOPPER_HPL2 )
		{
			gHopperSwitchCntMax = cTM_LED_HPL2;
		}
		/* HPL3 */
		else if( gHopperMente == cHOPPER_HPL3 )
		{
			gHopperSwitchCntMax = cTM_LED_HPL3;
		}
	}
/* A205_02<E> */

	/* 更新時両替回数 */
	pEepromRead(cERM_UPCHANGE, 2, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gChangePrevCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gChangePrevCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	
	/* 値確認 */
	if( gChangePrevCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 更新時商品1販売回数 */
	pEepromRead(cERM_UPSALE1, 2, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gSale1PrevCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gSale1PrevCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	
	/* 値確認 */
	if( gSale1PrevCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 更新時商品2販売回数 */
	pEepromRead(cERM_UPSALE2, 2, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gSale2PrevCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gSale2PrevCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	
	/* 値確認 */
	if( gSale2PrevCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 更新時商品1販売個数 */
	pEepromRead(cERM_UPITEM1OUT, 2, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gItem1OutPrevCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gItem1OutPrevCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	
	/* 値確認 */
	if( gItem1OutPrevCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 更新時商品2販売個数 */
	pEepromRead(cERM_UPITEM2OUT, 2, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gItem2OutPrevCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gItem2OutPrevCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	
	/* 値確認 */
	if( gItem2OutPrevCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 更新時つり銭返却回数 */
	pEepromRead(cERM_UPRETURN, 2, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gReturnPrevCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gReturnPrevCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	
	/* 値確認 */
	if( gReturnPrevCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 更新時100円入金枚数 */
	pEepromRead(cERM_UP100IN, 2, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gCoin100PrevCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gCoin100PrevCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	
	/* 値確認 */
	if( gCoin100PrevCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 更新時500円入金枚数 */
	pEepromRead(cERM_UP500IN, 2, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gCoin500PrevCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gCoin500PrevCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	
	/* 値確認 */
	if( gCoin500PrevCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 更新時1000円入金枚数 */
	pEepromRead(cERM_UP1000IN, 2, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gBill1000PrevCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gBill1000PrevCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	
	/* 値確認 */
	if( gBill1000PrevCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 更新時100円払い出し枚数 */
	pEepromRead(cERM_UP100OUT, 2, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gCoin100OutPrevCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gCoin100OutPrevCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	
	/* 値確認 */
	if( gCoin100OutPrevCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 更新時外部パルス回数 */
	pEepromRead(cERM_UPPULSE, 2, &gEepromDataWork[0]);
	while( gEepromCtrl != 0 )
	{
		gEepromCtrl();
	}
	
	/* 読み込み値設定 */
	gPulsePrevCounter = (unsigned short)((gEepromDataWork[0] << 8) & 0xff00);
	gPulsePrevCounter |= (unsigned short)(gEepromDataWork[1] & 0x00ff);
	
	/* 値確認 */
	if( gPulsePrevCounter > 9999 )
	{
		gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
	}
	
	/* 更新時刻 */
	/* 更新済みなら読み込み */
	if( gSetClear == 1 )
	{
		pEepromRead(cERM_UPCLOCK, 5, &gEepromDataWork[0]);
		while( gEepromCtrl != 0 )
		{
			gEepromCtrl();
		}
		
		/* 読み込み値設定 */
		gClockUpdate.Year = (unsigned short)(gEepromDataWork[0]);
		gClockUpdate.Month = gEepromDataWork[1];
		gClockUpdate.Day = gEepromDataWork[2];
		gClockUpdate.Hour = gEepromDataWork[3];
		gClockUpdate.Minits = gEepromDataWork[4];
		
		/* 値確認 */
		md = pGetMaxDay(gClockUpdate.Year, gClockUpdate.Month);
		if( (gClockUpdate.Minits & 0xf0) > 0x50 ||		/* 分 0x00～0x59 */
			(gClockUpdate.Minits & 0x0f) > 0x09 ||
			(gClockUpdate.Hour & 0xf0) > 0x20 ||		/* 時 0x00～0x23 */
			((gClockUpdate.Hour & 0xf0) < 0x20 && (gClockUpdate.Hour & 0x0f) > 0x09) ||
			((gClockUpdate.Hour & 0xf0) == 0x20 && (gClockUpdate.Hour & 0x0f) > 0x03) ||
			(gClockUpdate.Day & 0xf0) > (md & 0xf0) ||	/* 日 0x01～0x28,0x29,0x30,0x31(暦による) */
			((gClockUpdate.Day & 0xf0) < (md & 0xf0) && (gClockUpdate.Day & 0x0f) > 0x09) ||
			((gClockUpdate.Day & 0xf0) == (md & 0xf0) && (gClockUpdate.Day & 0x0f) > (md & 0x0f)) ||
			gClockUpdate.Day < 0x01 ||
			(gClockUpdate.Month & 0xf0) > 0x10 ||		/* 月 0x01～0x12 */
			((gClockUpdate.Month & 0xf0) < 0x10 && (gClockUpdate.Month & 0x0f) > 0x09) ||
			((gClockUpdate.Month & 0xf0) == 0x10 && (gClockUpdate.Month & 0x0f) > 0x02) ||
			gClockUpdate.Month < 0x01 ||
			(gClockUpdate.Year & 0x00f0) > 0x0090 ||	/* 年 0x0000～0x0099 */
			(gClockUpdate.Year & 0x000f) > 0x0009 )
		{
			gfEepromTrbl = 1;	/* 設定エラー(範囲外) */
		}
	}
	
	/* 設定エラーなら初期値設定 */
	if( gfEepromTrbl == 1 )
	{
		/* トータルカウンタクリア */
		gChangeCounter = 0;			/* 両替トータル回数 */
		gSale1Counter = 0;			/* 商品1販売トータル回数 */
		gSale2Counter = 0;			/* 商品2販売トータル回数 */
		gItem1OutCounter = 0;		/* 商品1販売トータル個数 */
		gItem2OutCounter = 0;		/* 商品2販売トータル個数 */
		gReturnCounter = 0;			/* つり銭返却トータル回数 */
		gCoin100Counter = 0;		/* 100円入金トータル枚数 */
		gCoin500Counter = 0;		/* 500円入金トータル枚数 */
		gBill1000Counter = 0;		/* 1000円入金トータル枚数 */
		gCoin100OutCounter = 0;		/* 100円払い出しトータル枚数 */
		gPulseCounter = 0;			/* 外部パルストータル回数 */
		
		gSetClear = 1;		/* 出荷状態(設定エラーなら出荷状態解除) */
		gUnitNo = 1;		/* 機械№更新 */
		gPrice1 = 1;		/* 商品1販売金額更新 */
		gPrice2 = 1;		/* 商品2販売金額更新 */
		gCount1 = 1;		/* 商品1販売個数更新 */
		gCount2 = 1;		/* 商品2販売個数更新 */
		gMoneyRtn = 0;		/* 残金返却更新 */
		gErrDisp = 1;		/* エラー表示更新 */	/* A200_02 */
		gSaleOut = 0;		/* 売上払い出し枚数更新 */	/* A200_04 */
		gPrinterMode = 0;	/* プリンタモード更新 */	/* A202_02 */
/* gA01_03<S> */
		gHopperCounter = 0;				/* ホッパー動作回数クリア */
		gHopperMente = 0;				/* ホッパー劣化状態クリア */
/* gA01_03<E> */
		
		/* 更新時カウンタクリア */
		gChangePrevCounter = 0;			/* 更新時両替回数 */
		gSale1PrevCounter = 0;			/* 更新時商品1販売回数 */
		gSale2PrevCounter = 0;			/* 更新時商品2販売回数 */
		gItem1OutPrevCounter = 0;		/* 更新時商品1販売個数 */
		gItem2OutPrevCounter = 0;		/* 更新時商品2販売個数 */
		gReturnPrevCounter = 0;			/* 更新時つり銭返却回数 */
		gCoin100PrevCounter = 0;		/* 更新時100円入金枚数 */
		gCoin500PrevCounter = 0;		/* 更新時500円入金枚数 */
		gBill1000PrevCounter = 0;		/* 更新時1000円入金枚数 */
		gCoin100OutPrevCounter = 0;		/* 更新時100円払い出し枚数 */
		gPulsePrevCounter = 0;			/* 更新時外部パルス回数 */
		
		/* 更新時刻クリア */
		gClockUpdate.Year = 0;		/* 更新年 */
		gClockUpdate.Month = 0;		/* 更新月 */
		gClockUpdate.Day = 0;		/* 更新日 */
		gClockUpdate.Hour = 0;		/* 更新時 */
		gClockUpdate.Minits = 0;	/* 更新分 */
		
		gMoneyMax = 10;		/* 入金上限金額 */
	}
	else
	{
		/* エラー未発生なら入金上限金額設定 */
		/* 販売金額1,2が1000円以下なら入金上限金額1000円 */
		if( gPrice1 <= 10 && gPrice2 <= 10 )
		{
			gMoneyMax = 10;
		}
		else
		{
			/* 販売金額1,2の大きい側を入金上限金額に設定 */
			if( gPrice1 >= gPrice2 )
			{
				gMoneyMax = gPrice1;
			}
			else
			{
				gMoneyMax = gPrice2;
			}
		}
	}
	
	gEepromRamSum = pEepromDataSum();	/* EEPROMサム値更新 */
}


/************************************************************************
*	関数名		:	pEepromRead()										*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM読み込み処理									*
************************************************************************/
void pEepromRead( unsigned short add, unsigned char cnt, unsigned char *dat )
{
	/* IICバスがビジーではないなら処理 */
	if( RIIC0.ICCR2.BIT.BBSY == 0 )
	{
		/* 送信データ設定 */
		gEepromTxBuf[0] = 0xa0;	/* dummy write */
		
		gEepromTxBuf[0] |= (unsigned char)((add >> 7) & 0x000e);	/* Device address */
		gEepromTxBuf[1] = (unsigned char)(add & 0x00ff);			/* Memory address */
		
		gEepromTxPtr = 0;		/* 送信位置クリア */
		gEepromSize = 2;		/* 送信バイト数設定 */
		gEepromReadSize = cnt;	/* 受信データバイト数設定 */
		gEepromReadPtr = dat;	/* 受信データ格納ポインタ設定 */
		gfEepromTx = 0;			/* 送信完了クリア */
		
		gTmEeprom = cTM_EEPROM_TIMEOUT;		/* タイムアウト時間設定 */
		
		RIIC0.ICCR2.BIT.ST = 1;		/* スタートコンディション発行 */
		
		gEepromCtrl = pEepromRead_0;
	}
	else
	{
		gfEepromTrbl = 1;		/* 設定エラー(EEPROM読み書き失敗) */
		
		RIIC0.ICSR2.BIT.STOP = 0;   /* ストップコンディション検出クリア */
		RIIC0.ICCR2.BIT.SP = 1;		/* ストップコンディション発行 */
	}
}


/************************************************************************
*	関数名		:	pEepromRead_0()										*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM読み込み処理0									*
************************************************************************/
void pEepromRead_0( void )
{
	/* 50ms未経過なら処理 */
	if( gTmEeprom != 0 )
	{
		/* dummy write送信完了,アクノリッジACK受信でread開始 */
		if( gfEepromTx == 1 && RIIC0.ICMR3.BIT.ACKBR == 0 )
		{
			gfEepromTx = 0;		/* 送信完了 */
			
			RIIC0.ICIER.BIT.TIE = 1;	/* 送信割り込み許可 */
			IEN(RIIC0, TXI0) = 1;
			
			/* 送信データ設定 */
			gEepromTxBuf[0] = 0xa1;	/* read */
			
			gEepromTxPtr = 0;	/* 送信位置クリア */
			gEepromSize = 1;	/* 送信バイト数設定 */
			gEepromRxPtr = 0;	/* 受信位置クリア */
			gfEepromDummy = 0;	/* 空読み完了クリア */
			gfEepromSP = 0;		/* ストップコンディション完了クリア */
			
			gTmEeprom = cTM_EEPROM_TIMEOUT;		/* タイムアウト時間設定 */
			
			RIIC0.ICCR2.BIT.RS = 1;		/* リスタートコンディション発行 */
			
			gEepromCtrl = pEepromRead_1;
		}
	}
	/* 50ms経過でエラー */
	else
	{
		gfEepromTrbl = 1;		/* 設定エラー(EEPROM読み書き失敗) */
		gEepromCtrl = 0;
	}
}


/************************************************************************
*	関数名		:	pEepromRead_1()										*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM読み込み処理1									*
************************************************************************/
void pEepromRead_1( void )
{
	unsigned char	i;
	
	/* 50ms未経過なら処理 */
	if( gTmEeprom != 0 )
	{
		/* ストップコンディション検知で受信完了 */
		if( gfEepromSP == 1 )
		{
			gfEepromSP = 0;		/* ストップコンディション完了クリア */
			gEepromCtrl = 0;
			
			/* 受信データコピー */
			for( i=0; i<gEepromRxPtr; i++ )
			{
				*gEepromReadPtr = gEepromRxBuf[i];
				gEepromReadPtr++;
			}
		}
	}
	/* 50ms経過でエラー */
	else
	{
		gfEepromTrbl = 1;		/* 設定エラー(EEPROM読み書き失敗) */
		gEepromCtrl = 0;
	}
}


/************************************************************************
*	関数名		:	pEepromWrite()										*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM書き込み処理									*
************************************************************************/
void pEepromWrite( unsigned short add, unsigned char cnt, unsigned char *dat )
{
	unsigned char	i;
	
	/* IICバスがビジーではないなら処理 */
	if( RIIC0.ICCR2.BIT.BBSY == 0 )
	{
		/* 送信データ設定 */
		gEepromTxBuf[0] = 0xa0;	/* write */
		
		gEepromTxBuf[0] |= (unsigned char)((add >> 7) & 0x000e);	/* Device address */
		gEepromTxBuf[1] = (unsigned char)(add & 0x00ff);			/* Memory address */
		
		/* 書き込みデータ設定 */
		for( i=0; i<cnt; i++ )
		{
			gEepromTxBuf[2+i] = *dat;
			gEepromChkDat[i] = *dat;	/* 書き込み確認データ設定 */
			dat++;
		}
		
		gEepromTxPtr = 0;		/* 送信位置クリア */
		gEepromSize = 2+cnt;	/* 送信バイト数設定 */
		
		gEepromChkAdd = add;	/* 書き込み確認アドレス設定 */
		gEepromChkCnt = cnt;	/* 書き込み確認数設定 */
		
		gfEepromTx = 0;			/* 送信完了クリア */
		goEEPROM_WP = 0;		/* ライトプロテクト書き込み設定 */
		
		gEepromRetry = 3;					/* リトライ回数設定 */
		gTmEeprom = cTM_EEPROM_TIMEOUT;		/* タイムアウト時間設定 */
		
		RIIC0.ICCR2.BIT.ST = 1;		/* スタートコンディション発行 */
		
		gEepromCtrl = pEepromWrite_0;
	}
	else
	{
		gfEepromTrbl = 1;		/* 設定エラー(EEPROM読み書き失敗) */
		
		RIIC0.ICSR2.BIT.STOP = 0;   /* ストップコンディション検出クリア */
		RIIC0.ICCR2.BIT.SP = 1;		/* ストップコンディション発行 */
	}
}


/************************************************************************
*	関数名		:	pEepromWrite_0()									*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM書き込み処理0									*
************************************************************************/
void pEepromWrite_0( void )
{
	/* 50ms未経過なら処理 */
	if( gTmEeprom != 0 )
	{
		/* ストップコンディション検知,書き込み待ち時間経過で送信完了 */
		if( gfEepromSP == 1 && gTmEepromWait == 0 )
		{
			gfEepromSP = 0;		/* ストップコンディション検出クリア */
			goEEPROM_WP = 1;	/* ライトプロテクト書き込み設定クリア */
			
			gTmEepromWait = cTM_EEPROM_WAIT;	/* EEPROM書き込み待ちタイマー設定 */
			gEepromCtrl = pEepromWrite_1;
		}
	}
	/* 50ms経過でエラー */
	else
	{
		gfEepromTrbl = 1;		/* 設定エラー(EEPROM読み書き失敗) */
		gEepromCtrl = 0;
	}
}


/************************************************************************
*	関数名		:	pEepromWrite_1()									*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM書き込み処理1									*
************************************************************************/
void pEepromWrite_1( void )
{
	/* 書き込みデータ確認 */
	/* IICバスがビジーではないなら処理 */
	if( RIIC0.ICCR2.BIT.BBSY == 0 )
	{
		/* 書き込み待ち時間経過で送信開始 */
		if( gTmEepromWait == 0 )
		{
			/* 送信データ設定 */
			gEepromTxBuf[0] = 0xa0;	/* dummy write */
			
			gEepromTxBuf[0] |= (unsigned char)((gEepromChkAdd >> 7) & 0x000e);	/* Device address */
			gEepromTxBuf[1] = (unsigned char)(gEepromChkAdd & 0x00ff);			/* Memory address */
			
			gEepromTxPtr = 0;					/* 送信位置クリア */
			gEepromSize = 2;					/* 送信バイト数設定 */
			gEepromReadSize = gEepromChkCnt;	/* 受信データバイト数設定 */
			gfEepromTx = 0;						/* 送信完了クリア */
			
			gTmEeprom = cTM_EEPROM_TIMEOUT;		/* タイムアウト時間設定 */
			
			RIIC0.ICCR2.BIT.ST = 1;		/* スタートコンディション発行 */
			
			gEepromCtrl = pEepromWrite_2;
		}
	}
	else
	{
		gfEepromTrbl = 1;		/* 設定エラー(EEPROM読み書き失敗) */
		
		RIIC0.ICSR2.BIT.STOP = 0;   /* ストップコンディション検出クリア */
		RIIC0.ICCR2.BIT.SP = 1;		/* ストップコンディション発行 */
	}
}


/************************************************************************
*	関数名		:	pEepromWrite_2()									*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM書き込み処理2									*
************************************************************************/
void pEepromWrite_2( void )
{
	/* 50ms未経過なら処理 */
	if( gTmEeprom != 0 )
	{
		/* dummy write送信完了,アクノリッジACK受信でread開始 */
		if( gfEepromTx == 1 && RIIC0.ICMR3.BIT.ACKBR == 0 )
		{
			gfEepromTx = 0;		/* 送信完了 */
			
			RIIC0.ICIER.BIT.TIE = 1;	/* 送信割り込み許可 */
			IEN(RIIC0, TXI0) = 1;
			
			/* 送信データ設定 */
			gEepromTxBuf[0] = 0xa1;	/* read */
			
			gEepromTxPtr = 0;	/* 送信位置クリア */
			gEepromSize = 1;	/* 送信バイト数設定 */
			gEepromRxPtr = 0;	/* 受信位置クリア */
			gfEepromDummy = 0;	/* 空読み完了クリア */
			gfEepromSP = 0;		/* ストップコンディション完了クリア */
			
			gTmEeprom = cTM_EEPROM_TIMEOUT;		/* タイムアウト時間設定 */
			
			RIIC0.ICCR2.BIT.RS = 1;		/* リスタートコンディション発行 */
			
			gEepromCtrl = pEepromWrite_3;
		}
	}
	/* 50ms経過でエラー */
	else
	{
		gfEepromTrbl = 1;		/* 設定エラー(EEPROM読み書き失敗) */
		gEepromCtrl = 0;
	}
}


/************************************************************************
*	関数名		:	pEepromWrite_3()									*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM書き込み処理3									*
************************************************************************/
void pEepromWrite_3( void )
{
	unsigned char	i;
	
	/* 50ms未経過なら処理 */
	if( gTmEeprom != 0 )
	{
		/* ストップコンディション検知で受信完了 */
		if( gfEepromSP == 1 )
		{
			gfEepromSP = 0;		/* ストップコンディション完了クリア */
			gEepromCtrl = 0;
			
			/* 受信データ確認 */
			for( i=0; i<gEepromRxPtr; i++ )
			{
				if( gEepromChkDat[i] != gEepromRxBuf[i] )
				{
					/* リトライ回数があれば再書き込み */
					gEepromRetry--;
					if( gEepromRetry > 0 )
					{
						/* 再送信データ設定 */
						gEepromTxBuf[0] = 0xa0;	/* write */
						
						gEepromTxBuf[0] |= (unsigned char)((gEepromChkAdd >> 7) & 0x000e);	/* Device address */
						gEepromTxBuf[1] = (unsigned char)(gEepromChkAdd & 0x00ff);			/* Memory address */
						
						/* 書き込みデータ設定 */
						for( i=0; i<gEepromChkCnt; i++ )
						{
							gEepromTxBuf[2+i] = gEepromChkDat[i];
						}
						
						gEepromTxPtr = 0;				/* 送信位置クリア */
						gEepromSize = 2+gEepromChkCnt;	/* 送信バイト数設定 */
						
						gfEepromTx = 0;			/* 送信完了クリア */
						goEEPROM_WP = 0;		/* ライトプロテクト書き込み設定 */
						
						gTmEeprom = cTM_EEPROM_TIMEOUT;		/* タイムアウト時間設定 */
						
						RIIC0.ICCR2.BIT.ST = 1;		/* スタートコンディション発行 */
						
						gEepromCtrl = pEepromWrite_0;
					}
					else
					{
						gfEepromTrbl = 1;		/* 設定エラー(EEPROM読み書き失敗) */
					}
					break;
				}
			}
		}
	}
	/* 50ms経過でエラー */
	else
	{
		gfEepromTrbl = 1;		/* 設定エラー(EEPROM読み書き失敗) */
		gEepromCtrl = 0;
	}
}


/************************************************************************
*	関数名	:	pEepromDataSum											*
*-----------:-----------------------------------------------------------*
*	備考	:	EEPROMデータRAMエリアサム算出処理						*
************************************************************************/
unsigned char pEepromDataSum( void )
{
	unsigned char	sum;
	
	sum = 0;
	
	/* EEPROMサム算出 */
	sum += (unsigned char)gChangeCounter;		/* 両替トータル回数 */
	sum += (unsigned char)gSale1Counter;		/* 商品1販売トータル回数 */
	sum += (unsigned char)gSale2Counter;		/* 商品2販売トータル回数 */
	sum += (unsigned char)gItem1OutCounter;		/* 商品1販売トータル個数 */
	sum += (unsigned char)gItem2OutCounter;		/* 商品2販売トータル個数 */
	sum += (unsigned char)gReturnCounter;		/* つり銭返却トータル回数 */
	sum += (unsigned char)gCoin100Counter;		/* 100円入金トータル枚数 */
	sum += (unsigned char)gCoin500Counter;		/* 500円入金トータル枚数 */
	sum += (unsigned char)gBill1000Counter;		/* 1000円入金トータル枚数 */
	sum += (unsigned char)gCoin100OutCounter;	/* 100円払い出しトータル枚数 */
	sum += (unsigned char)gPulseCounter;		/* 外部パルストータル回数 */
	
	sum += gSetClear;	/* 出荷状態 */
	sum += gUnitNo;		/* 機械№ */
	sum += gPrice1;		/* 商品1販売金額(上2桁) */
	sum += gPrice2;		/* 商品2販売金額(上2桁) */
	sum += gCount1;		/* 商品1販売個数 */
	sum += gCount2;		/* 商品1販売個数 */
	sum += gMoneyRtn;	/* 残金返却 */
	sum += gErrDisp;	/* エラー表示 */	/* A200_02 */
	sum += (unsigned char)gSaleOut;		/* 売上払い出し枚数 */	/* A200_04 */
	sum += (unsigned char)gPrinterMode;	/* プリンタモード */	/* A202_02 */
/* gA01_03<S> */
	sum += (unsigned char)gHopperCounter;			/* ホッパー動作回数 */
	sum += (unsigned char)gHopperMente;				/* ホッパー劣化状態 */
/* gA01_03<E> */
	
	sum += (unsigned char)gChangePrevCounter;		/* 更新時両替回数 */
	sum += (unsigned char)gSale1PrevCounter;		/* 更新時商品1販売回数 */
	sum += (unsigned char)gSale2PrevCounter;		/* 更新時商品2販売回数 */
	sum += (unsigned char)gItem1OutPrevCounter;		/* 更新時商品1販売個数 */
	sum += (unsigned char)gItem2OutPrevCounter;		/* 更新時商品2販売個数 */
	sum += (unsigned char)gReturnPrevCounter;		/* 更新時つり銭返却回数 */
	sum += (unsigned char)gCoin100PrevCounter;		/* 更新時100円入金枚数 */
	sum += (unsigned char)gCoin500PrevCounter;		/* 更新時500円入金枚数 */
	sum += (unsigned char)gBill1000PrevCounter;		/* 更新時1000円入金枚数 */
	sum += (unsigned char)gCoin100OutPrevCounter;	/* 更新時100円払い出し枚数 */
	sum += (unsigned char)gPulsePrevCounter;		/* 更新時外部パルス回数 */
	
	sum += (unsigned char)gClockUpdate.Year;	/* 更新年 */
	sum += gClockUpdate.Month;					/* 更新月 */
	sum += gClockUpdate.Day;					/* 更新日 */
	sum += gClockUpdate.Hour;					/* 更新時 */
	sum += gClockUpdate.Minits;					/* 更新分 */
	
	return sum;
}
