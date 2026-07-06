/************************************************************************
*	ファイル名	:	bill.c												*
*---------------:-------------------------------------------------------*
*	機能		:	紙幣識別機処理ソースファイル						*
************************************************************************/
#include "allinc.h"

const unsigned char tBillCommand[cBILL_RCMD_MAX][2] = {
	{cBDC_BILL,			4},
	{cBDC_REPAY_CAPA,	4},
	{cBDC_OUT,			4},
	{cBDC_STATE,		3},
	{cBDC_ERR_STATE,	2},
	{cBDC_CODE,			2},
	{cBDC_GIFT,			5}
};


/************************************************************************
*	関数名		:	mBill()												*
*---------------:-------------------------------------------------------*
*	機能		:	紙幣識別機処理メイン処理							*
************************************************************************/
void mBill( void )
{
	unsigned char	bdc;
	
	/* 紙幣満タン確認 */
	if( (gBillErrState & 0x80) != 0x00 )
	{
		gfBillFull = 1;
	}
	else
	{
		gfBillFull = 0;
	}
	
	/* 異常確認 */
	if( (gBillErrState & 0x7e) != 0x00 ||
		(gBillState1 & 0x02) != 0x00 ||
		(gBillState2 & 0x80) != 0x00 ||
		gfBillNakErr == 1 )
	{
		gfBillTrbl = 1;
	}
	else
	{
		gfBillTrbl = 0;
	}
	
	/* 紙幣投入確認 */
	if( gBillInCnt == 1 && gBillInCntMem == 0 )
	{
		gfBill1000In = 1;	/* 紙幣入金 */
		gfReserve = 1;		/* エスクロ状態 */
		
		/* 入金テストなら表示用入金枚数加算 */
		if( gMode == cMD_MONEY_TEST )
		{
			gfBill1000In = 0;
			gfReserve = 0;		/* エスクロ状態クリア */
			gfBillInReq1 = 1;	/* 紙幣取り込み要求 */
			
			gMoneyDisp += 1000;
			if( gMoneyDisp > 9999 )
			{
				gMoneyDisp -= 10000;
			}
		}
	}
	
	/* エスクロ中に紙幣入金があればエスクロ中紙幣取り込み */
	if( (gBillState1 & 0x20) != 0x00 && (gBillState1Mem & 0x20) == 0x00 && gBillInCnt == 1 )
	{
		gfReserve = 0;		/* エスクロ状態クリア */
		
		gfBillInReq2 = 1;	/* 紙幣取り込み要求(後続金あり) */
		
		gBill1000Counter++;	/* 1000円入金トータル枚数更新 */
		/* 9999超えなら10000減算 */
		if( gBill1000Counter > 9999 )
		{
			gBill1000Counter -= 10000;
		}
		gfErm1000In = 1;	/* 1000円入金トータル枚数書き込み要求 */
	}
	
	/* 値保存 */
	gBillState1Mem = gBillState1;
	gBillInCntMem = gBillInCnt;
	
	/* 紙幣受付要求 */
	if( gfBillInh != gfBillInhMem )
	{
		if( gfBillInh == 1 )
		{
			gfBillInhOnReq = 1;
			gfBillInhOffReq = 0;
		}
		else
		{
			gfBillInhOnReq = 0;
			gfBillInhOffReq = 1;
		}
		gfBillInhMem = gfBillInh;
	}
	
	/* 紙幣返却確認(硬貨返却済み) */
	if( gfReturn == 1 && gHopperCtrl == 0 )
	{
		/* エスクロ中なら排出開始 */
		if( gfReserve == 1 )
		{
			gfReserve = 0;		/* エスクロ状態クリア */
			
			gMoneyIn = 0;		/* 入金金額クリア */
			gfBillOutReq = 1;	/* 紙幣排出要求 */
		}
		else
		{
			/* 紙幣排出要求なし,紙幣識別機識別動作,返金中ではない(返金完了)ならつり銭返却回数更新 */
			if( gfBillOutReq == 0 && (gBillState1 & 0xa0) == 0 )
			{
				gfReturn = 0;	/* つり銭返却動作クリア */
				
				gReturnCounter++;	/* つり銭返却トータル回数更新 */
				/* 9999超えなら10000減算 */
				if( gReturnCounter > 9999 )
				{
					gReturnCounter -= 10000;
				}
				gfErmReturn = 1;	/* つり銭返却トータル回数書き込み要求 */
			}
		}
	}
	
	/****************************/
	/* 紙幣識別機データ入力処理 */
	/****************************/
	if( gMoneyCommState == cMCS_BILL_IN )
	{
		/* 紙幣識別機受信待機なら通信処理 */
		if( gfBillWait == 0 )
		{
			if( gfBillInit == 0 )	/* 紙幣識別機初期処理未完? */
			{
				/* スタンバイ送信 */
				gBillCom.RetryCnt = cRETRY_CNT;
				gBillCom.Cmd_TX_ptr = 0;
				gBillCom.Cmd_TX_buf[0] = cBC_STB;
				gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_STB);
				gBillCom.CommState = cCS_TX_STB;
				pSendBillCom();
				
				gfBillWait = 1;		/* 紙幣識別機受信待機 */
			}
			else if( gfBillAllRx == 1 )
			{
				/* 一括入力要求送信 */
				gBillCom.RetryCnt = cRETRY_CNT;
				gBillCom.Cmd_TX_ptr = 0;
				gBillCom.Cmd_TX_buf[0] = cBC_ARX;
				gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_ARX);
				gBillCom.CommState = cCS_ARX_CMD;
				pSendBillCom();
				
				gfBillWait = 1;		/* 紙幣識別機受信待機 */
			}
			else
			{
				/* 入力要求送信 */
				gBillCom.RetryCnt = cRETRY_CNT;
				gBillCom.Cmd_TX_ptr = 0;
				gBillCom.Cmd_TX_buf[0] = cBC_RX;
				gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_RX);
				gBillCom.CommState = cCS_RX_CMD;
				pSendBillCom();
				
				gfBillWait = 1;		/* 紙幣識別機受信待機 */
			}
		}
		else	/* 紙幣識別機受信待機? */
		{
			if( gfBillInit == 0 )	/* 紙幣識別機初期処理未完? */
			{
				if( gBillCom.CommState == cCS_IDLE )
				{
					gfBillInit = 1;		/* 紙幣識別機初期処理完了 */
					gfBillAllRx = 1;	/* 初期化後データ受信ON */
					gfBillNak = 0;		/* NAK異常クリア */
					gfBillNakErr = 0;
					gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
					gfBillCon = 0;		/* コネクタ抜けクリア */
					gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
				}
				else if( gBillCom.CommState == cCS_INIT )
				{
					gfBillNak = 0;		/* NAK異常クリア */
					gfBillNakErr = 0;
					gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
					gfBillCon = 0;		/* コネクタ抜けクリア */
					
					gBillCom.RetryCnt--;
					if( gBillCom.RetryCnt > 0 )
					{
						/* スタンバイ送信 */
						gBillCom.Cmd_TX_ptr = 0;
						gBillCom.Cmd_TX_buf[0] = cBC_STB;
						gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_STB);
						gBillCom.CommState = cCS_TX_STB;
						pSendBillCom();
					}
					else
					{
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
				}
				else if( gBillCom.CommState == cCS_FAIL )
				{
					gfBillNak = 1;		/* NAK異常 */
					gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
					gfBillCon = 0;		/* コネクタ抜けクリア */
					
					gBillCom.RetryCnt--;
					if( gBillCom.RetryCnt > 0 )
					{
						/* スタンバイ送信 */
						gBillCom.Cmd_TX_ptr = 0;
						gBillCom.Cmd_TX_buf[0] = cBC_STB;
						gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_STB);
						gBillCom.CommState = cCS_TX_STB;
						pSendBillCom();
					}
					else
					{
						gfBillNakErr = gfBillNak;
						gfBillNak = 0;		/* NAK異常クリア */
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
				}
				else if( gBillCom.Timer == 0 )
				{
					if( gTmBillConet == 0 )
					{
						gTmBillConet = cTM_BILL_CONET;	/* コネクタ抜けタイマー設定 */
					}
					
					gBillCom.RetryCnt--;
					if( gBillCom.RetryCnt > 0 )
					{
						/* スタンバイ送信 */
						gBillCom.Cmd_TX_ptr = 0;
						gBillCom.Cmd_TX_buf[0] = cBC_STB;
						gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_STB);
						gBillCom.CommState = cCS_TX_STB;
						pSendBillCom();
					}
					else
					{
						gfBillNakErr = gfBillNak;
						gfBillNak = 0;		/* NAK異常クリア */
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
				}
			}
			else if( gfBillAllRx == 1 )
			{
				if( gBillCom.CommState == cCS_IDLE )
				{
					gfBillNak = 0;		/* NAK異常クリア */
					gfBillNakErr = 0;
					gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
					gfBillCon = 0;		/* コネクタ抜けクリア */
					
					bdc = pBillDataCheck(0);
					if( bdc != 0 )	/* 異常値受信? */
					{
						gBillCom.RetryCnt--;
						if( gBillCom.RetryCnt > 0 )
						{
							/* 一括入力再要求送信 */
							gBillCom.Cmd_TX_ptr = 0;
							gBillCom.Cmd_TX_buf[0] = cBC_RRX;
							gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_RRX);
							gBillCom.CommState = cCS_ARX_CMD;
							pSendBillCom();
						}
						else
						{
							gfBillNakErr = gfBillNak;
							gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
						}
					}
					else
					{
						gfBillAllRx = 0;	/* 初期化後データ受信OFF */
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
				}
				else if( gBillCom.CommState == cCS_INIT )
				{
					gfBillInit = 0;		/* 紙幣識別機初期処理未完了 */
					gfBillNak = 0;		/* NAK異常クリア */
					gfBillNakErr = 0;
					gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
					gfBillCon = 0;		/* コネクタ抜けクリア */
					gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
				}
				else if( gBillCom.CommState == cCS_FAIL )
				{
					gfBillNak = 1;		/* NAK異常 */
					gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
					gfBillCon = 0;		/* コネクタ抜けクリア */
					
					gBillCom.RetryCnt--;
					if( gBillCom.RetryCnt > 0 )
					{
						/* 一括入力再要求送信 */
						gBillCom.Cmd_TX_ptr = 0;
						gBillCom.Cmd_TX_buf[0] = cBC_ARX;
						gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_ARX);
						gBillCom.CommState = cCS_ARX_CMD;
						pSendBillCom();
					}
					else
					{
						gfBillNakErr = gfBillNak;
						gfBillNak = 0;		/* NAK異常クリア */
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
				}
				else if( gBillCom.Timer == 0 )
				{
					if( gTmBillConet == 0 )
					{
						gTmBillConet = cTM_BILL_CONET;	/* コネクタ抜けタイマー設定 */
					}
					
					gBillCom.RetryCnt--;
					if( gBillCom.RetryCnt > 0 )
					{
						/* 一括入力再要求送信 */
						gBillCom.Cmd_TX_ptr = 0;
						gBillCom.Cmd_TX_buf[0] = cBC_RRX;
						gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_RRX);
						gBillCom.CommState = cCS_RX_CMD;
						pSendBillCom();
					}
					else
					{
						gfBillNakErr = gfBillNak;
						gfBillNak = 0;		/* NAK異常クリア */
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
				}
			}
			else
			{
				if( gBillCom.CommState == cCS_IDLE )
				{
					gfBillNak = 0;		/* NAK異常クリア */
					gfBillNakErr = 0;
					gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
					gfBillCon = 0;		/* コネクタ抜けクリア */
					
					bdc = pBillDataCheck(1);
					if( bdc != 0 )		/* 異常値受信? */
					{
						gBillCom.RetryCnt--;
						if( gBillCom.RetryCnt > 0 )
						{
							/* 入力再要求送信 */
							gBillCom.Cmd_TX_ptr = 0;
							gBillCom.Cmd_TX_buf[0] = cBC_RRX;
							gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_RRX);
							gBillCom.CommState = cCS_RX_CMD;
							pSendBillCom();
						}
						else
						{
							gfBillNakErr = gfBillNak;
							gfBillNak = 0;		/* NAK異常クリア */
							gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
						}
					}
					else
					{
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
				}
				else if( gBillCom.CommState == cCS_INIT )
				{
					gfBillInit = 0;		/* 紙幣識別機初期処理未完了 */
					gfBillNak = 0;		/* NAK異常クリア */
					gfBillNakErr = 0;
					gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
					gfBillCon = 0;		/* コネクタ抜けクリア */
					gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
				}
				else if( gBillCom.CommState == cCS_FAIL )
				{
					gfBillNak = 1;		/* NAK異常 */
					gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
					gfBillCon = 0;		/* コネクタ抜けクリア */
					
					gBillCom.RetryCnt--;
					if( gBillCom.RetryCnt > 0 )
					{
						/* 入力再要求送信 */
						gBillCom.Cmd_TX_ptr = 0;
						gBillCom.Cmd_TX_buf[0] = cBC_RX;
						gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_RX);
						gBillCom.CommState = cCS_RX_CMD;
						pSendBillCom();
					}
					else
					{
						gfBillNakErr = gfBillNak;
						gfBillNak = 0;		/* NAK異常クリア */
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
				}
				else if( gBillCom.Timer == 0 )
				{
					if( gTmBillConet == 0 )
					{
						gTmBillConet = cTM_BILL_CONET;	/* コネクタ抜けタイマー設定 */
					}
					
					gBillCom.RetryCnt--;
					if( gBillCom.RetryCnt > 0 )
					{
						/* 入力再要求送信 */
						gBillCom.Cmd_TX_ptr = 0;
						gBillCom.Cmd_TX_buf[0] = cBC_RRX;
						gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_RRX);
						gBillCom.CommState = cCS_RX_CMD;
						pSendBillCom();
					}
					else
					{
						gfBillNakErr = gfBillNak;
						gfBillNak = 0;		/* NAK異常クリア */
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
				}
			}
		}
		
		/* 紙幣識別機受信完了で次の処理 */
		if( gfBillWait == 0 )
		{
			gMoneyCommState = cMCS_BILL_OUT;	/* 紙幣識別機出力処理 */
		}
	}
	
	/****************************/
	/* 紙幣識別機データ出力処理 */
	/****************************/
	if( gMoneyCommState == cMCS_BILL_OUT )
	{
		/* 紙幣識別機受信待機なら通信処理 */
		if( gfBillWait == 0 )
		{
			if( gfBillInit == 1 && gfBillAllRx == 0 )	/* 紙幣識別機初期処理完了? */
			{
				if( gBillDispState == cBDS_IDLE )	/* 処理中でない? */
				{
					if( gfBillOutReq == 1 )		/* 出力要求確認 */
					{
						gBillDispState = cBDS_OUT;
						gTmBillDisp = cTM_BILL_DISP;
						gBillDispSeq = cSEQ00;
					}
					else if( gfBillInReq1 == 1 )
					{
						gBillDispState = cBDS_IN1;
						gTmBillDisp = cTM_BILL_DISP;
						gBillDispSeq = cSEQ00;
					}
					else if( gfBillInReq2 == 1 )
					{
						gBillDispState = cBDS_IN2;
						gTmBillDisp = cTM_BILL_DISP;
						gBillDispSeq = cSEQ00;
					}
					else if( (gBillReq & 0x07) == 0x00 )
					{
						if( gfBillInhOnReq == 1 )
						{
							gBillCtrlData = 0;
							gfBill1Receive = 1;
							gfBillReceive = 1;
							gfBillCtrlReq = 1;
							
							pBillDataMake();
							gBillCom.RetryCnt = cRETRY_CNT;
							gBillCom.Cmd_TX_ptr = 0;
							gBillCom.Cmd_TX_buf[0] = cBC_TX;
							gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_TX);
							gBillCom.CommState = cCS_TX_CMD;
							pSendBillCom();		/* 送信要求送信 */
							
							gfBillWait = 1;		/* 紙幣識別機受信待機 */
						}
						else if( gfBillInhOffReq == 1 )
						{
							gBillCtrlData = 0;
							gfBill1Receive = 1;
							gfBillReceive = 0;
							gfBillCtrlReq = 1;
							
							pBillDataMake();
							gBillCom.RetryCnt = cRETRY_CNT;
							gBillCom.Cmd_TX_ptr = 0;
							gBillCom.Cmd_TX_buf[0] = cBC_TX;
							gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_TX);
							gBillCom.CommState = cCS_TX_CMD;
							pSendBillCom();		/* 送信要求送信 */
							
							gfBillWait = 1;		/* 紙幣識別機受信待機 */
						}
					}
				}
				else
				{
					if( gBillDispState == cBDS_OUT )
					{
						if( gTmBillDisp == 0 )
						{
							gfBillOutReq = 0;
							gBillDispState = cBDS_IDLE;
							
							if( gfBillInh == 1 )
							{
								gfBillInhOnReq = 1;
							}
							else
							{
								gfBillInhOffReq = 1;
							}
						}
						
						switch( gBillDispSeq )
						{
							case cSEQ00:
								gBillCtrlData = 0;
								gfBillCtrlReq = 1;
								
								pBillDataMake();
								gBillCom.RetryCnt = cRETRY_CNT;
								gBillCom.Cmd_TX_ptr = 0;
								gBillCom.Cmd_TX_buf[0] = cBC_TX;
								gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_TX);
								gBillCom.CommState = cCS_TX_CMD;
								pSendBillCom();	/* 送信要求送信 */
								gBillCom.Error = 0;
								
								gfBillWait = 1;		/* 紙幣識別機受信待機 */
								break;
							
							case cSEQ01:
								if( gBillInCnt == 0 )	/* 入金なし? */
								{
									gfBillOutReq = 0;
									gBillDispState = cBDS_IDLE;
									
									if( gfBillInh == 1 )
									{
										gfBillInhOnReq = 1;
									}
									else
									{
										gfBillInhOffReq = 1;
									}
								}
								else if( (gBillState1 & 0x04) != 0x00 )	/* 後続金なし? */
								{
									gBillCtrlData = 0;
									gfBillRepayReq = 1;
									
									pBillDataMake();
									gBillCom.RetryCnt = cRETRY_CNT;
									gBillCom.Cmd_TX_ptr = 0;
									gBillCom.Cmd_TX_buf[0] = cBC_TX;
									gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_TX);
									gBillCom.CommState = cCS_TX_CMD;
									pSendBillCom();	/* 送信要求送信 */
									gBillCom.Error = 0;
									
									gfBillWait = 1;		/* 紙幣識別機受信待機 */
								}
								break;
							
							case cSEQ02:
								if( (gBillState1 & 0x08) != 0x00 )		/* 払出終了? */
								{
									gBillCtrlData = 0;
									gfBillClear = 1;
									gfBillCtrlReq = 1;
									
									pBillDataMake();
									gBillCom.RetryCnt = cRETRY_CNT;
									gBillCom.Cmd_TX_ptr = 0;
									gBillCom.Cmd_TX_buf[0] = cBC_TX;
									gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_TX);
									gBillCom.CommState = cCS_TX_CMD;
									pSendBillCom();	/* 送信要求送信 */
									gBillCom.Error = 0;
									
									gfBillWait = 1;		/* 紙幣識別機受信待機 */
								}
								break;
							
							case cSEQ03:
								if( (gBillState1 & 0x10) != 0x00 )		/* クリア済み状態? */
								{
									if( gfBillInh == 1 )
									{
										gfBillInhOnReq = 1;
									}
									else
									{
										gfBillInhOffReq = 1;
									}
									gfBillOutReq = 0;
									gBillDispState = cBDS_IDLE;
								}
								break;
						}
					}
					else if( gBillDispState == cBDS_IN1 )
					{
						if( gTmBillDisp == 0 )
						{
							gfBillInReq1 = 0;
							gBillDispState = cBDS_IDLE;
							
							if( gfBillInh == 1 )
							{
								gfBillInhOnReq = 1;
							}
							else
							{
								gfBillInhOffReq = 1;
							}
						}
						
						switch( gBillDispSeq )
						{
							case cSEQ00:
								gBillCtrlData = 0;
								gfBillClear = 1;
								gfBillCtrlReq = 1;
								
								pBillDataMake();
								gBillCom.RetryCnt = cRETRY_CNT;
								gBillCom.Cmd_TX_ptr = 0;
								gBillCom.Cmd_TX_buf[0] = cBC_TX;
								gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_TX);
								gBillCom.CommState = cCS_TX_CMD;
								pSendBillCom();	/* 送信要求送信 */
								gBillCom.Error = 0;
								
								gfBillWait = 1;		/* 紙幣識別機受信待機 */
								break;
							
							case cSEQ01:
								if( (gBillState1 & 0x10) != 0x00 )		/* クリア済み状態? */
								{
									if( gfBillInh == 1 )
									{
										gfBillInhOnReq = 1;
									}
									else
									{
										gfBillInhOffReq = 1;
									}
									gfBillInReq1 = 0;
									gBillDispState = cBDS_IDLE;
								}
								break;
						}
					}
					else if( gBillDispState == cBDS_IN2 )
					{
						if( gTmBillDisp == 0 )
						{
							gfBillInReq2 = 0;
							gBillDispState = cBDS_IDLE;
							
							if( gfBillInh == 1 )
							{
								gfBillInhOnReq = 1;
							}
							else
							{
								gfBillInhOffReq = 1;
							}
						}
						
						switch( gBillDispSeq )
						{
							case cSEQ00:
								gBillCtrlData = 0;
								gfBillClear = 1;
								gfBillCtrlReq = 1;
								
								pBillDataMake();
								gBillCom.RetryCnt = cRETRY_CNT;
								gBillCom.Cmd_TX_ptr = 0;
								gBillCom.Cmd_TX_buf[0] = cBC_TX;
								gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_TX);
								gBillCom.CommState = cCS_TX_CMD;
								pSendBillCom();	/* 送信要求送信 */
								gBillCom.Error = 0;
								
								gfBillWait = 1;		/* 紙幣識別機受信待機 */
								break;
							
							case cSEQ01:
								if( (gBillState1 & 0x10) != 0x00 )		/* クリア済み状態? */
								{
									gBillCtrlData = 0;
									gfBill1Receive = 1;
									gfBillReceive = 1;
									gfBillCtrlReq = 1;
									
									pBillDataMake();
									gBillCom.RetryCnt = cRETRY_CNT;
									gBillCom.Cmd_TX_ptr = 0;
									gBillCom.Cmd_TX_buf[0] = cBC_TX;
									gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_TX);
									gBillCom.CommState = cCS_TX_CMD;
									pSendBillCom();	/* 送信要求送信 */
									gBillCom.Error = 0;
									
									gfBillWait = 1;		/* 紙幣識別機受信待機 */
								}
								break;
						}
					}
				}
			}
		}
		else
		{
			if( gfBillInhOnReq == 1 || gfBillInhOffReq == 1 )
			{
				if( gBillCom.CommState == cCS_IDLE )
				{
					gfBillNak = 0;		/* NAK異常クリア */
					gfBillNakErr = 0;
					gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
					gfBillCon = 0;		/* コネクタ抜けクリア */
					gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
				}
				else if( gBillCom.CommState == cCS_INIT )
				{
					gfBillInit = 0;		/* 紙幣識別機初期処理未完了 */
					gfBillNak = 0;		/* NAK異常クリア */
					gfBillNakErr = 0;
					gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
					gfBillCon = 0;		/* コネクタ抜けクリア */
					gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
				}
				else if( gBillCom.CommState == cCS_FAIL )
				{
					gfBillNak = 1;		/* NAK異常 */
					gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
					gfBillCon = 0;		/* コネクタ抜けクリア */
					
					gBillCom.RetryCnt--;
					if( gBillCom.RetryCnt > 0 )
					{
						/* スタンバイ送信 */
						gBillCom.Cmd_TX_ptr = 0;
						gBillCom.Cmd_TX_buf[0] = cBC_TX;
						gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_TX);
						gBillCom.CommState = cCS_TX_CMD;
						pSendBillCom();
					}
					else
					{
						gfBillNakErr = gfBillNak;
						gfBillNak = 0;		/* NAK異常クリア */
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
				}
				else if( gBillCom.Timer == 0 )
				{
					if( gTmBillConet == 0 )
					{
						gTmBillConet = cTM_BILL_CONET;	/* コネクタ抜けタイマー設定 */
					}
					
					gBillCom.RetryCnt--;
					if( gBillCom.RetryCnt > 0 )
					{
						/* スタンバイ送信 */
						if( gBillCom.CommState == cCS_TX_CMD )
						{
							gBillCom.Cmd_TX_ptr = 0;
							gBillCom.Cmd_TX_buf[0] = cBC_TX;
							gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_TX);
							gBillCom.CommState = cCS_TX_CMD;
						}
						else
						{
							gBillCom.Cmd_TX_ptr = 0;
							gBillCom.Cmd_TX_buf[0] = cBC_RTX;
							gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_RTX);
							gBillCom.CommState = cCS_TX_CMD;
						}
						pSendBillCom();
					}
					else
					{
						gfBillNakErr = gfBillNak;
						gfBillNak = 0;		/* NAK異常クリア */
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
				}
				
				/* 紙幣識別機受信完了で次の処理 */
				if( gfBillWait == 0 )
				{
					if( gfBillInhOnReq == 1 )
					{
						gfBillInhOnReq = 0;
					}
					else if( gfBillInhOffReq == 1 )
					{
						gfBillInhOffReq = 0;
					}
				}
			}
			else
			{
				if( (gBillDispState == cBDS_OUT && (gBillDispSeq == cSEQ00 || gBillDispSeq == cSEQ01 || gBillDispSeq == cSEQ02)) ||
					(gBillDispState == cBDS_IN1 && (gBillDispSeq == cSEQ00)) ||
					(gBillDispState == cBDS_IN2 && (gBillDispSeq == cSEQ00 || gBillDispSeq == cSEQ01)) )
				{
					if( gBillCom.CommState == cCS_IDLE )
					{
						gfBillNak = 0;		/* NAK異常クリア */
						gfBillNakErr = 0;
						gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
						gfBillCon = 0;		/* コネクタ抜けクリア */
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
					else if( gBillCom.CommState == cCS_INIT )
					{
						gfBillInit = 0;		/* 紙幣識別機初期処理未完了 */
						gfBillNak = 0;		/* NAK異常クリア */
						gfBillNakErr = 0;
						gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
						gfBillCon = 0;		/* コネクタ抜けクリア */
						gBillCom.Error = 1;
						
						gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
					}
					else if( gBillCom.CommState == cCS_FAIL )
					{
						gfBillNak = 1;		/* NAK異常 */
						gTmBillConet = 0;	/* コネクタ抜けタイマークリア */
						gfBillCon = 0;		/* コネクタ抜けクリア */
						
						gBillCom.RetryCnt--;
						if( gBillCom.RetryCnt > 0 )
						{
							/* スタンバイ送信 */
							gBillCom.Cmd_TX_ptr = 0;
							gBillCom.Cmd_TX_buf[0] = cBC_TX;
							gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_TX);
							gBillCom.CommState = cCS_TX_CMD;
							pSendBillCom();
						}
						else
						{
							gfBillNakErr = gfBillNak;
							gfBillNak = 0;		/* NAK異常クリア */
							gBillCom.Error = 1;
							gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
						}
					}else if( gBillCom.Timer == 0 )
					{
						if( gTmBillConet == 0 )
						{
							gTmBillConet = cTM_BILL_CONET;	/* コネクタ抜けタイマー設定 */
						}
						
						gBillCom.RetryCnt--;
						if( gBillCom.RetryCnt > 0 )
						{
							/* スタンバイ送信 */
							if( gBillCom.CommState == cCS_TX_CMD )
							{
								gBillCom.Cmd_TX_ptr = 0;
								gBillCom.Cmd_TX_buf[0] = cBC_TX;
								gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_TX);
								gBillCom.CommState = cCS_TX_CMD;
							}
							else
							{
								gBillCom.Cmd_TX_ptr = 0;
								gBillCom.Cmd_TX_buf[0] = cBC_RTX;
								gBillCom.Cmd_TX_buf[1] = (unsigned char)(~cBC_RTX);
								gBillCom.CommState = cCS_TX_CMD;
							}
							pSendBillCom();
						}
						else
						{
							gfBillNakErr = gfBillNak;
							gfBillNak = 0;		/* NAK異常クリア */
							gBillCom.Error = 1;
							gfBillWait = 0;		/* 紙幣識別機受信待機クリア */
						}
					}
					
					/* 紙幣識別機受信完了で次の処理 */
					if( gfBillWait == 0 )
					{
						if( gBillDispState == cBDS_OUT )
						{
							if( gBillDispSeq == cSEQ00 )
							{
								if( gBillCom.Error == 0 )
								{
									gBillDispSeq = cSEQ01;
								}
								else
								{
									gfBillOutReq = 0;
									gBillDispState = cBDS_IDLE;
									
									if( gfBillInh == 1 )
									{
										gfBillInhOnReq = 1;
									}
									else
									{
										gfBillInhOffReq = 1;
									}
								}
							}
							else if( gBillDispSeq == cSEQ01 )
							{
								if( gBillCom.Error == 0 )
								{
									gBillDispSeq = cSEQ02;
								}
								else
								{
									gfBillOutReq = 0;
									gBillDispState = cBDS_IDLE;
									
									if( gfBillInh == 1 )
									{
										gfBillInhOnReq = 1;
									}
									else
									{
										gfBillInhOffReq = 1;
									}
								}
							}
							else if( gBillDispSeq == cSEQ02 )
							{
								if( gBillCom.Error == 0 )
								{
									gBillDispSeq = cSEQ03;
								}
								else
								{
									gfBillOutReq = 0;
									gBillDispState = cBDS_IDLE;
									
									if( gfBillInh == 1 )
									{
										gfBillInhOnReq = 1;
									}
									else
									{
										gfBillInhOffReq = 1;
									}
								}
							}
						}
						else if( gBillDispState == cBDS_IN1 )
						{
							if( gBillDispSeq == cSEQ00 )
							{
								if( gBillCom.Error == 0 )
								{
									gBillDispSeq = cSEQ01;
								}
								else
								{
									gfBillInReq1 = 0;
									gBillDispState = cBDS_IDLE;
									
									if( gfBillInh == 1 )
									{
										gfBillInhOnReq = 1;
									}
									else
									{
										gfBillInhOffReq = 1;
									}
								}
							}
						}
						else if( gBillDispState == cBDS_IN2 )
						{
							if( gBillDispSeq == cSEQ00 )
							{
								if( gBillCom.Error == 0 )
								{
									gBillDispSeq = cSEQ01;
								}
								else
								{
									gfBillInReq2 = 0;
									gBillDispState = cBDS_IDLE;
									
									if( gfBillInh == 1 )
									{
										gfBillInhOnReq = 1;
									}
									else
									{
										gfBillInhOffReq = 1;
									}
								}
							}
							else if( gBillDispSeq == cSEQ01 )
							{
								if( gBillCom.Error == 0 )
								{
									gfBillInReq2 = 0;
									gBillDispState = cBDS_IDLE;
								}
								else
								{
									gfBillInReq2 = 0;
									gBillDispState = cBDS_IDLE;
									
									if( gfBillInh == 1 )
									{
										gfBillInhOnReq = 1;
									}
									else
									{
										gfBillInhOffReq = 1;
									}
								}
							}
						}
					}
				}
			}
		}
		
		/* 紙幣識別機受信完了で次の処理 */
		if( gfBillWait == 0 )
		{
			gMoneyCommState = cMCS_BILL_IN;								/* 紙幣識別機入力処理 */
		}
	}
}


/************************************************************************
*	関数名	:	pSendBillCom()											*
*-----------:-----------------------------------------------------------*
*	機能	:	紙幣識別機送信処理										*
************************************************************************/
void pSendBillCom( void )
{
	goBILL_SYN = 0;		/* 紙幣識別機 SYN信号 Low */
	gfTXWait = 1;		/* 紙幣識別機通信データ送信待ち */
	
	/* SYN信号タイマー設定 */
	SYSTEM.PRCR.WORD = 0xA502;	/* レジスタ書き込み許可 */
	
	MSTP(CMT1) = 0;				/* モジュール停止 */
	CMT.CMSTR0.BIT.STR1 = 0;	/* カウント停止 */
	
	CMT1.CMCR.WORD = 0x00C0;	/* コンペアマッチ許可,PCLK(50MHzの2分周)/8 */
	
	CMT1.CMCNT = 0x0000;		/* カウントクリア */
	CMT1.CMCOR = 488-1;			/* コンペアカウント設定(約156us/0.32us=488) */
	
	/* 割り込み要求クリア */
	while( 1 == IR(CMT1, CMI1) )
	{
		IR(CMT1, CMI1) = 0;
	}
	
	/* 割り込み優先度設定 */
	IPR(CMT1, CMI1) = 2;
	IEN(CMT1, CMI1) = 1;
	
	CMT.CMSTR0.BIT.STR1 = 1;	/* カウント開始 */
	
	SYSTEM.PRCR.WORD = 0xA500;	/* レジスタ書き込み禁止 */
	
	gBillCom.Timer = cTM_BILLCOM_TIME;	/* 通信タイマー開始 */
	
	gBillCom.TX_idle = 1;	/* 送信中 */
}


/************************************************************************
*	関数名		:	pBillDataCheck()									*
*---------------:-------------------------------------------------------*
*	機能		:	紙幣識別機受信データ確認処理						*
*	備考		:														*
************************************************************************/
unsigned char pBillDataCheck( unsigned char type )
{
	unsigned char	ret;
	unsigned char	i;
	unsigned char	fcc;
	unsigned char	datasize;
	unsigned char	count;
	
	ret = 0;
	datasize = 0;
	
	if( type == 0 && gBillCom.RetryCnt != cRETRY_CNT )	/* 再要求によるタイプ変化 */
	{
		type = 1;
	}
	
	if( gBillCom.AckState == cBILLCOM_ACK2 )	/* 1バイト受信? */
	{
		fcc = gBILLCOM_RX_BUF[0];		/* fcc確認 */
		for( i=1; i<gBILLCOM_RX_SIZE; i++ )
		{
			fcc ^= gBILLCOM_RX_BUF[i];
		}
		for( i=0; i<cBILL_RCMD_MAX; i++ )
		{
			if( gBILLCOM_RX_BUF[1] == tBillCommand[i][0] )
			{
				datasize = tBillCommand[i][1];
				break;
			}
		}
		
		if( gBILLCOM_RX_SIZE != (datasize + 3) ||		/* データ数,コマンド確認 */
			gBILLCOM_RX_BUF[0] != (datasize + 1) ||
			fcc != 0 ||
			gBILLCOM_RX_BUF[1] < cBDC_BILL ||
			gBILLCOM_RX_BUF[1] > cBDC_GIFT )
		{
			ret = 1;
		}
		else
		{
			gfBillRx = 1;	/* 正常受信処理 */
			if( gBILLCOM_RX_BUF[1] == cBDC_BILL )
			{
				gBillInCnt = ((gBILLCOM_RX_BUF[2] >> 4) * 10) + (gBILLCOM_RX_BUF[2] & 0x0f);
			}
			else if( gBILLCOM_RX_BUF[1] == cBDC_STATE )
			{
				gBillState1 = gBILLCOM_RX_BUF[2];
				gBillState2 = gBILLCOM_RX_BUF[3];
			}
			else if( gBILLCOM_RX_BUF[1] == cBDC_ERR_STATE )
			{
				gBillErrState = gBILLCOM_RX_BUF[2];
			}
		}
	}
	else if( gBillCom.AckState == cBILLCOM_ACK3 || (gBillCom.AckState == cBILLCOM_ACK1 && type == 0) )	/* 2バイト以上受信? */
	{
		fcc = gBILLCOM_RX_BUF[0];
		for( i=1; i<gBILLCOM_RX_SIZE; i++ )
		{
			fcc ^= gBILLCOM_RX_BUF[i];
		}
		
		if( gBILLCOM_RX_SIZE != (gBILLCOM_RX_BUF[0] + 2) || fcc != 0 )	/* fcc,データ数確認 */
		{
			ret = 1;
		}
		
		count = 2;
		while( 1 )	/* 各コマンド確認 */
		{
			for( i=0; i<cBILL_RCMD_MAX; i++ )
			{
				if( gBILLCOM_RX_BUF[count] == tBillCommand[i][0] )
				{
					if( (tBillCommand[i][1] + 1) != gBILLCOM_RX_BUF[count - 1] ||
						gBILLCOM_RX_BUF[count] < cBDC_BILL ||
						gBILLCOM_RX_BUF[count] > cBDC_GIFT )
					{
						ret = 1;
					}
					break;
				}
			}
			
			if( i == cBILL_RCMD_MAX || (count >= gBILLCOM_RX_SIZE) )
			{
				ret = 1;
				break;
			}
			else
			{
				count += (tBillCommand[i][1] + 2);
				if( count == gBILLCOM_RX_SIZE )
				{
					break;
				}
			}
		}
		
		if( ret == 0 )
		{
			gfBillRx = 1;	/* 正常受信処理 */
			count = 2;
			while( 1 )
			{
				if( gBILLCOM_RX_BUF[count] == cBDC_BILL )
				{
					gBillInCnt = ((gBILLCOM_RX_BUF[count + 1] >> 4) * 10) + (gBILLCOM_RX_BUF[count + 1] & 0x0f);
				}
				else if( gBILLCOM_RX_BUF[count] == cBDC_STATE )
				{
					gBillState1 = gBILLCOM_RX_BUF[count + 1];
					gBillState2 = gBILLCOM_RX_BUF[count + 2];
				}
				else if( gBILLCOM_RX_BUF[count] == cBDC_ERR_STATE )
				{
					gBillErrState = gBILLCOM_RX_BUF[count + 1];
				}
				
				for( i=0; i<cBILL_RCMD_MAX; i++ )
				{
					if( gBILLCOM_RX_BUF[count] == tBillCommand[i][0] )
					{
						break;
					}
				}
				count += (tBillCommand[i][1] + 2);
				if( count == gBILLCOM_RX_SIZE )
				{
					break;
				}
			}
		}
	}
	return ret;
}


/************************************************************************
*	関数名		:	pBillDataMake()										*
*---------------:-------------------------------------------------------*
*	機能		:	ビルバリ送信データ作成処理							*
************************************************************************/
void pBillDataMake( void )
{
	unsigned char	i,fcc;
	
	if( gfBillCtrlReq == 1 )
	{
		gBillCom.Data_TX_buf[0] = 3;
		gBillCom.Data_TX_buf[1] = cBDC_CTRL;
		gBillCom.Data_TX_buf[2] = gBillCtrlData;
		gBillCom.Data_TX_buf[3] = 0x00;
		
		fcc = gBillCom.Data_TX_buf[0];
		for( i=1; i<4; i++ )
		{
			fcc ^= gBillCom.Data_TX_buf[i];
		}
		gBillCom.Data_TX_buf[4] = fcc;
		gBillCom.TX_size = 5;
		
		gfBillCtrlReq = 0;
	}
	else if( gfBillRepayReq == 1 )
	{
		gBillCom.Data_TX_buf[0] = 5;
		gBillCom.Data_TX_buf[1] = cBDC_REPAY;
		gBillCom.Data_TX_buf[2] = 0x00;
		gBillCom.Data_TX_buf[3] = 0x10;
		gBillCom.Data_TX_buf[4] = 0x00;
		gBillCom.Data_TX_buf[5] = 0x00;
		
		fcc = gBillCom.Data_TX_buf[0];
		for( i=1; i<6; i++ )
		{
			fcc ^= gBillCom.Data_TX_buf[i];
		}
		gBillCom.Data_TX_buf[6] = fcc;
		gBillCom.TX_size = 7;
		
		gfBillRepayReq = 0;
	}
}
