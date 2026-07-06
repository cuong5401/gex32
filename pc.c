/************************************************************************
*	ファイル名	:	pc.c												*
*---------------:-------------------------------------------------------*
*	機能		:	外部通信処理ソースファイル							*
************************************************************************/
#include "allinc.h"


/************************************************************************
*	関数名		:	mPc()												*
*---------------:-------------------------------------------------------*
*	機能		:	外部通信メイン処理									*
************************************************************************/
void mPc( void )
{
	unsigned char	i;
	unsigned char	ret;
	unsigned char	dat;	/* A200_05 */
	
	/* 外部通信払い出し完了ならクリア */
	if( gfPcCom == 1 && gHopperCtrl == 0 )
	{
		gfPcCom = 0;
	}
	
	/* 出荷状態,メンテナンスモードではないなら通信 */
	if( gSetClear == 1 && gfMode == 0 )
	{
		/* 受信データあり? */
		if( gPcCom.RX_size > 0 )
		{
			/* 受信データサイズが未確定ならコマンド確認 */
			if( gPCCOM_RX_SIZE == 0 )
			{
				/* STX */
				if( gPcCom.RX_buf[0] == 0x02 )
				{
					/* ステータス要求 */
					if( gPcCom.RX_buf[1] == 'S' && gPcCom.RX_buf[2] == 'T' )
					{
						gPCCOM_RX_SIZE = 5;
						gPcComCmdType = 1;	/* コマンド種別更新 */
					}
					/* 販売情報要求:期間データ */
					else if( gPcCom.RX_buf[1] == 'Q' && gPcCom.RX_buf[2] == '1' )
					{
						gPCCOM_RX_SIZE = 5;
						gPcComCmdType = 2;	/* コマンド種別更新 */
					}
					/* 販売情報要求:累計データ */
					else if( gPcCom.RX_buf[1] == 'Q' && gPcCom.RX_buf[2] == '2' )
					{
						gPCCOM_RX_SIZE = 5;
						gPcComCmdType = 3;	/* コマンド種別更新 */
					}
					/* 硬貨払い出し要求 */
					else if( gPcCom.RX_buf[1] == 'R' && gPcCom.RX_buf[2] == 'F' )
					{
						gPCCOM_RX_SIZE = 7;
						gPcComCmdType = 4;	/* コマンド種別更新 */
					}
/* A200_05<S> */
					/* エラー確認要求 */
					else if( gPcCom.RX_buf[1] == 'E' && gPcCom.RX_buf[2] == 'C' )
					{
						gPCCOM_RX_SIZE = 5;
						gPcComCmdType = 5;	/* コマンド種別更新 */
					}
					/* エラー表示設定要求 */
					else if( gPcCom.RX_buf[1] == 'E' && gPcCom.RX_buf[2] == 'D' )
					{
						gPCCOM_RX_SIZE = 6;
						gPcComCmdType = 6;	/* コマンド種別更新 */
					}
/* A200_05<E> */
				}
				else
				{
					gPcComCmdType = 0;	/* コマンド種別クリア */
				}
			}
			
			/* 外部通信待機中に全データ受信確認 */
			if( gfPcComIdle == 0 && gPCCOM_RX_SIZE == gPcCom.RX_size )
			{
				gfPcComIdle = 1;	/* 外部通信中 */
				
				/* 受信データを保存,クリア */
				for( i=0; i<gPCCOM_RX_SIZE; i++ )
				{
					gPCCOM_RX_BUF[i] = gPcCom.RX_buf[i];
					gPcCom.RX_buf[i] = 0x00;
				}
				
				gPcCom.RX_size = 0;
				
				/* BCCチェック */
				ret = pBCCCheck(gPCCOM_RX_BUF,gPCCOM_RX_SIZE);
				gPCCOM_RX_SIZE = 0;
				
				/* BCC一致ならコマンド作成 */
				if( ret == 1 )
				{
					/* 送信データ作成 */
					switch( gPcComCmdType )
					{
						case 1:		/* ステータス応答 */
							/* エラーがなければACK送信 */
							if( gErrStatus == 0 )
							{
								/* 送信データ設定 */
								gPcCom.TX_buf[0] = 0x06;	/* ACK */
								gPcCom.TX_buf[1] = 0x06;
								gPcCom.TX_size = 2;			/* 送信データサイズ設定 */
							}
							/* エラーがあればエラー番号送信 */
							else
							{
								/* 送信データ設定 */
								gPcCom.TX_buf[0] = 0x02;	/* STX */
								
								gPcCom.TX_buf[1] = 'E';		/* エラー番号 */
								gPcCom.TX_buf[2] = 0x30 | ((gError & 0xf0) >> 4);
								gPcCom.TX_buf[3] = 0x30 | (gError & 0x0f);
								
								gPcCom.TX_buf[4] = 0x03;	/* ETX */
								
								pBCCMake(gPcCom.TX_buf,6);	/* BCC付加 */
								
								gPcCom.TX_size = 6;			/* 送信データサイズ設定 */
							}
							
							gPcCom.TX_ptr = 0;		/* 送信データ位置クリア */
							
							SCI6.SCR.BIT.TIE = 1;	/* 送信割り込み許可 */
							SCI6.SCR.BIT.TE = 1;
							PORTB.PMR.BIT.B1 = 1;
							IEN(SCI6, TXI6) = 1;
							break;
						
						case 2:		/* 販売情報応答:期間データ */
							/* 送信データ設定 */
							gPcCom.TX_buf[0] = 0x02;	/* STX */
							
							gPcCom.TX_buf[1] = 'Q';		/* コマンド */
							gPcCom.TX_buf[2] = '1';
							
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
							
							gPcCom.TX_buf[3] = (unsigned char)((gChangeKikanCounter & 0xff00) >> 8);	/* 両替期間回数 */
							gPcCom.TX_buf[4] = (unsigned char)(gChangeKikanCounter & 0x00ff);
							
							gPcCom.TX_buf[5] = (unsigned char)((gSale1KikanCounter & 0xff00) >> 8);		/* 商品1販売期間回数 */
							gPcCom.TX_buf[6] = (unsigned char)(gSale1KikanCounter & 0x00ff);
							
							gPcCom.TX_buf[7] = (unsigned char)((gSale2KikanCounter & 0xff00) >> 8);		/* 商品2販売期間回数 */
							gPcCom.TX_buf[8] = (unsigned char)(gSale2KikanCounter & 0x00ff);
							
							gPcCom.TX_buf[9] = (unsigned char)((gItem1OutKikanCounter & 0xff00) >> 8);	/* 商品1販売期間個数 */
							gPcCom.TX_buf[10] = (unsigned char)(gItem1OutKikanCounter & 0x00ff);
							
							gPcCom.TX_buf[11] = (unsigned char)((gItem2OutKikanCounter & 0xff00) >> 8);	/* 商品2販売期間個数 */
							gPcCom.TX_buf[12] = (unsigned char)(gItem2OutKikanCounter & 0x00ff);
							
							gPcCom.TX_buf[13] = (unsigned char)((gReturnKikanCounter & 0xff00) >> 8);	/* つり銭返却期間回数 */
							gPcCom.TX_buf[14] = (unsigned char)(gReturnKikanCounter & 0x00ff);
							
							gPcCom.TX_buf[15] = (unsigned char)((gCoin100KikanCounter & 0xff00) >> 8);	/* 100円入金期間枚数 */
							gPcCom.TX_buf[16] = (unsigned char)(gCoin100KikanCounter & 0x00ff);
							
							gPcCom.TX_buf[17] = (unsigned char)((gCoin500KikanCounter & 0xff00) >> 8);	/* 500円入金期間枚数 */
							gPcCom.TX_buf[18] = (unsigned char)(gCoin500KikanCounter & 0x00ff);
							
							gPcCom.TX_buf[19] = (unsigned char)((gBill1000KikanCounter & 0xff00) >> 8);	/* 1000円入金期間枚数 */
							gPcCom.TX_buf[20] = (unsigned char)(gBill1000KikanCounter & 0x00ff);
							
							gPcCom.TX_buf[21] = (unsigned char)((gCoin100OutKikanCounter & 0xff00) >> 8);	/* 100円払い出し期間枚数 */
							gPcCom.TX_buf[22] = (unsigned char)(gCoin100OutKikanCounter & 0x00ff);
							
							gPcCom.TX_buf[23] = (unsigned char)((gPulseKikanCounter & 0xff00) >> 8);	/* 外部パルス期間回数 */
							gPcCom.TX_buf[24] = (unsigned char)(gPulseKikanCounter & 0x00ff);
							
							gPcCom.TX_buf[25] = 0x03;	/* ETX */
							
							pBCCMake(gPcCom.TX_buf,27);	/* BCC付加 */
							
							gPcCom.TX_size = 27;		/* 送信データサイズ設定 */
							
							gPcCom.TX_ptr = 0;		/* 送信データ位置クリア */
							
							SCI6.SCR.BIT.TIE = 1;	/* 送信割り込み許可 */
							SCI6.SCR.BIT.TE = 1;
							PORTB.PMR.BIT.B1 = 1;
							IEN(SCI6, TXI6) = 1;
							break;
						
						case 3:		/* 販売情報応答:累計データ */
							/* 送信データ設定 */
							gPcCom.TX_buf[0] = 0x02;	/* STX */
							
							gPcCom.TX_buf[1] = 'Q';		/* コマンド */
							gPcCom.TX_buf[2] = '2';
							
							gPcCom.TX_buf[3] = (unsigned char)((gChangeCounter & 0xff00) >> 8);		/* 両替トータル回数 */
							gPcCom.TX_buf[4] = (unsigned char)(gChangeCounter & 0x00ff);
							
							gPcCom.TX_buf[5] = (unsigned char)((gSale1Counter & 0xff00) >> 8);		/* 商品1販売トータル回数 */
							gPcCom.TX_buf[6] = (unsigned char)(gSale1Counter & 0x00ff);
							
							gPcCom.TX_buf[7] = (unsigned char)((gSale2Counter & 0xff00) >> 8);		/* 商品2販売トータル回数 */
							gPcCom.TX_buf[8] = (unsigned char)(gSale2Counter & 0x00ff);
							
							gPcCom.TX_buf[9] = (unsigned char)((gItem1OutCounter & 0xff00) >> 8);	/* 商品1販売トータル個数 */
							gPcCom.TX_buf[10] = (unsigned char)(gItem1OutCounter & 0x00ff);
							
							gPcCom.TX_buf[11] = (unsigned char)((gItem2OutCounter & 0xff00) >> 8);	/* 商品2販売トータル個数 */
							gPcCom.TX_buf[12] = (unsigned char)(gItem2OutCounter & 0x00ff);
							
							gPcCom.TX_buf[13] = (unsigned char)((gReturnCounter & 0xff00) >> 8);	/* つり銭返却トータル回数 */
							gPcCom.TX_buf[14] = (unsigned char)(gReturnCounter & 0x00ff);
							
							gPcCom.TX_buf[15] = (unsigned char)((gCoin100Counter & 0xff00) >> 8);	/* 100円入金トータル枚数 */
							gPcCom.TX_buf[16] = (unsigned char)(gCoin100Counter & 0x00ff);
							
							gPcCom.TX_buf[17] = (unsigned char)((gCoin500Counter & 0xff00) >> 8);	/* 500円入金トータル枚数 */
							gPcCom.TX_buf[18] = (unsigned char)(gCoin500Counter & 0x00ff);
							
							gPcCom.TX_buf[19] = (unsigned char)((gBill1000Counter & 0xff00) >> 8);	/* 1000円入金トータル枚数 */
							gPcCom.TX_buf[20] = (unsigned char)(gBill1000Counter & 0x00ff);
							
							gPcCom.TX_buf[21] = (unsigned char)((gCoin100OutCounter & 0xff00) >> 8);	/* 100円払い出しトータル枚数 */
							gPcCom.TX_buf[22] = (unsigned char)(gCoin100OutCounter & 0x00ff);
							
							gPcCom.TX_buf[23] = (unsigned char)((gPulseCounter & 0xff00) >> 8);		/* 外部パルストータル回数 */
							gPcCom.TX_buf[24] = (unsigned char)(gPulseCounter & 0x00ff);
							
							gPcCom.TX_buf[25] = 0x03;	/* ETX */
							
							pBCCMake(gPcCom.TX_buf,27);	/* BCC付加 */
							
							gPcCom.TX_size = 27;		/* 送信データサイズ設定 */
							
							gPcCom.TX_ptr = 0;		/* 送信データ位置クリア */
							
							SCI6.SCR.BIT.TIE = 1;	/* 送信割り込み許可 */
							SCI6.SCR.BIT.TE = 1;
							PORTB.PMR.BIT.B1 = 1;
							IEN(SCI6, TXI6) = 1;
							break;
						
						case 4:		/* 硬貨払い出し応答 */
							ret = pHex2Dec(&gPCCOM_RX_BUF[3]);		/* 払い出し要求枚数格納 */
							
							/* 払い出し条件確認 */
							if( (ret >= 1 && ret <= 10) &&			/* 払い出し枚数範囲内 */
								gMoneyIn == 0 &&					/* 入金中ではない */
								gfChange == 0 &&					/* 両替動作停止中 */
								gfSale == 0 &&						/* 販売動作停止中 */
								gfReturn == 0 &&					/* つり銭返却停止中 */
								gfPulse == 0 &&						/* 外部パルス停止中 */
								gfPcCom == 0 &&						/* 外部通信払い出し停止中 */
								gfEepromTrbl == 0 &&				/* 設定エラーなし */
								(gErrStatus & cERR_HOPPER) == 0 )	/* 硬貨払い出し機関連エラーなし */
							{
								/* 要求枚数払い出し */
								gCoinOut = ret;
								gHopperCtrl = pHopperCtrl0;
								
								gfPcCom = 1;	/* 外部通信払い出し中 */
								
								/* 送信データ設定 */
								gPcCom.TX_buf[0] = 0x06;	/* ACK */
								gPcCom.TX_buf[1] = 0x06;
								gPcCom.TX_size = 2;			/* 送信データサイズ設定 */
							}
							else
							{
								/* 送信データ設定 */
								gPcCom.TX_buf[0] = 0x15;	/* NAK */
								gPcCom.TX_buf[1] = 0x15;
								gPcCom.TX_size = 2;			/* 送信データサイズ設定 */
							}
							
							gPcCom.TX_ptr = 0;		/* 送信データ位置クリア */
							
							SCI6.SCR.BIT.TIE = 1;	/* 送信割り込み許可 */
							SCI6.SCR.BIT.TE = 1;
							PORTB.PMR.BIT.B1 = 1;
							IEN(SCI6, TXI6) = 1;
							break;
/* A200_05<S> */
						case 5:		/* エラー確認応答 */
							/* 送信データ設定 */
							gPcCom.TX_buf[0] = 0x02;	/* STX */
							
							gPcCom.TX_buf[1] = 'E';		/* コマンド */
							gPcCom.TX_buf[2] = 'C';
							
							/* 動作中判断 */
							if( gActSts == 1 )
							{
								gPcCom.TX_buf[3] = '1';	/* 動作中設定 */
							}
							else
							{
								gPcCom.TX_buf[3] = '0';	/* 停止中設定 */
							}
							
							gPcCom.TX_buf[4] = (unsigned char)(gErrStatus & 0x00ff);		/* エラー格納(商品送り出し機関連以外) */
							gPcCom.TX_buf[5] = (unsigned char)((gErrStatus & 0xe700) >> 8);
							
							/* 商品1売り切れのbitON */
							if( gfITEM1_ON == 1 )
							{
								gPcCom.TX_buf[5] |= 0x08;	/* bitON */
							}
							
							/* 商品2売り切れのbitON */
							if( gfITEM2_ON == 1 )
							{
								gPcCom.TX_buf[5] |= 0x10;	/* bitON */
							}
							
							/* 商品送り出し機エラーのbitON(格納位置を1bitずらす) */
							if( gfItemTrbl == 1 )
							{
								gPcCom.TX_buf[5] |= 0x20;	/* bitON */
							}
							
							gPcCom.TX_buf[6] = 0x03;	/* ETX */
							
							pBCCMake(gPcCom.TX_buf,8);	/* BCC付加 */
							
							gPcCom.TX_size = 8;			/* 送信データサイズ設定 */
							
							gPcCom.TX_ptr = 0;			/* 送信データ位置クリア */
							
							SCI6.SCR.BIT.TIE = 1;		/* 送信割り込み許可 */
							SCI6.SCR.BIT.TE = 1;
							PORTB.PMR.BIT.B1 = 1;
							IEN(SCI6, TXI6) = 1;
							break;
						
						case 6:		/* エラー表示設定応答 */
							dat = 1;	/* 送信データ NAK */
							
							if( gMoneyIn == 0 &&	/* 入金中ではない */
								gfEepromTrbl == 0 )	/* 設定エラーなし */
							{
								/* エラー表示設定 */
								if( gPCCOM_RX_BUF[3] == '0' )
								{
									/* 設定値が異なるなら書き込み */
									if( gErrDisp != 0 )
									{
										gErrDisp = 0;		/* エラー表示設定更新 */
										gfErmErrDisp = 1;	/* エラー表示書き込み要求 */
										
										/* エラーありなら記憶値更新 */
										if( gErrStatus != 0 )
										{
											gErrStatusMem = (gErrStatus & ~cERR_ITEM);	/* エラー記憶値更新 */
										}
										
										dat = 0;	/* 送信データ ACK */
									}
								}
								else if( gPCCOM_RX_BUF[3] == '1' )
								{
									/* 設定値が異なるなら書き込み */
									if( gErrDisp != 1 )
									{
										gErrDisp = 1;		/* エラー表示設定更新 */
										gfErmErrDisp = 1;	/* エラー表示書き込み要求 */
										
										dat = 0;	/* 送信データ ACK */
									}
								}
							}
							
							/* 送信データ設定 */
							if( dat == 0 )
							{
								gPcCom.TX_buf[0] = 0x06;	/* ACK */
								gPcCom.TX_buf[1] = 0x06;
								gPcCom.TX_size = 2;			/* 送信データサイズ設定 */
							}
							else
							{
								gPcCom.TX_buf[0] = 0x15;	/* NAK */
								gPcCom.TX_buf[1] = 0x15;
								gPcCom.TX_size = 2;			/* 送信データサイズ設定 */
							}
							
							gPcCom.TX_ptr = 0;		/* 送信データ位置クリア */
							
							SCI6.SCR.BIT.TIE = 1;	/* 送信割り込み許可 */
							SCI6.SCR.BIT.TE = 1;
							PORTB.PMR.BIT.B1 = 1;
							IEN(SCI6, TXI6) = 1;
							break;
/* A200_05<E> */
						default:
							break;
					}
				}
				/* BCC不一致ならNAK送信 */
				else
				{
					/* 送信データ設定 */
					gPcCom.TX_buf[0] = 0x15;	/* NAK */
					gPcCom.TX_buf[1] = 0x15;
					gPcCom.TX_size = 2;			/* 送信データサイズ設定 */
					gPcCom.TX_ptr = 0;			/* 送信データ位置クリア */
					
					SCI6.SCR.BIT.TIE = 1;		/* 送信割り込み許可 */
					SCI6.SCR.BIT.TE = 1;
					PORTB.PMR.BIT.B1 = 1;
					IEN(SCI6, TXI6) = 1;
				}
			}
			/* 全データ未受信ならタイムアウト */
			else
			{
				if( gPcCom.RX_Timer == 0 )
				{
					/* 受信データをクリア */
					for( i=0; i<gPCCOM_RX_SIZE; i++ )
					{
						gPCCOM_RX_BUF[i] = gPcCom.RX_buf[i];
						gPcCom.RX_buf[i] = 0x00;
					}
					
					gPcCom.RX_size = 0;
					gPCCOM_RX_SIZE = 0;
				}
			}
		}
	}
	else
	{
		/* 受信サイズクリア(受信データを保存しない) */
		gPcCom.RX_size = 0;
	}
}


/************************************************************************
*	関数名	:	pBCCCheck()												*
*-----------:-----------------------------------------------------------*
*	機能	:	BCCチェック処理											*
*	入力	:	*p:受信データポインタ,len:受信データサイズ				*
*	出力	:	1:BCC一致,0:BCC不一致									*
************************************************************************/
unsigned char pBCCCheck( unsigned char *p, unsigned char len )
{
	unsigned char	i;
	unsigned char	bcc_rx;
	unsigned char	bcc;
	
	/* チェックサムの計算 */
	bcc_rx = 0;
	for( i=1; i<len-1; i++ )
	{
		bcc_rx ^= p[i];
	}
	
	/* 比較 */
	bcc = p[len-1];
	if( bcc_rx == bcc )
	{
		return 1;
	}
	else
	{
		return 0;
	}
}


/************************************************************************
*	関数名	:	pBCCMake()												*
*-----------:-----------------------------------------------------------*
*	機能	:	BCC値付加処理											*
*	入力	:	*p:送信データポインタ,len:送信データサイズ				*
************************************************************************/
void pBCCMake( unsigned char *p, unsigned char len )
{
	unsigned char	i;
	unsigned char	bcc;
	
	/* BCCの計算 */
	bcc = 0;
	for( i=1; i<len-1; i++ )
	{
		bcc ^= p[i];
	}
	
	/* BCC付加 */
	p[len-1] = bcc;
}


/************************************************************************
* 	関数名	:	pHex2Dec												*
*-----------:-----------------------------------------------------------*
*	機能	:	2桁16進文字列(数字)Bin(10進数)変換処理					*
*	入力	:	*p:ASCII文字列データポインタ(数値のASCIIデータ)			*
*	出力	:	data:ASCII文字データから変換した10進数データ			*
*	備考	:															*
************************************************************************/
unsigned char pHex2Dec( unsigned char *p )
{
	unsigned char	data;
	
	data = (*p & 0x0f);
	
	if( data > 0 )
	{
		data *= 10;
	}
	else
	{
		data = 0;
	}
	
	p++;
	data += (*p & 0x0f);
	
	return(data);
}
