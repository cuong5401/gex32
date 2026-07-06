/************************************************************************
*	ファイル名	:	error.c												*
*---------------:-------------------------------------------------------*
*	機能		:	エラー処理ソースファイル							*
************************************************************************/
#include "allinc.h"

/* エラー番号テーブル */
const unsigned char tErrorCode[16] = {
	cERR_EEPROM_TRBL,	/* 設定エラー */
	cERR_RTC_TRBL,		/* 時計エラー */
	cERR_DOOR_OPEN,		/* 扉こじ開け */
	cERR_BILL_CON,		/* 紙幣識別機コネクタ抜け */
	cERR_COIN_CON,		/* 硬貨選別機コネクタ抜け */
	cERR_BILL_FULL,		/* 紙幣満タン */
	cERR_BILL_TRBL,		/* 紙幣識別機エラー */
	cERR_500_FULL,		/* 500円硬貨満タン */
	cERR_COIN_TRBL,		/* 硬貨選別機エラー */
	cERR_100_EMP,		/* 100円硬貨切れ */
	cERR_HOPPER_TRBL,	/* 硬貨払い出し機エラー */
	cERR_ITEM_EMP,		/* 商品売り切れ */
	cERR_ITEM_TRBL,		/* 商品送り出し機エラー */
	cERR_IDLE,
	cERR_IDLE,
	cERR_IDLE
};


/************************************************************************
*	関数名		:	mError()											*
*---------------:-------------------------------------------------------*
*	機能		:	エラーメイン処理									*
************************************************************************/
void mError( void )
{
	unsigned short	msk;
	unsigned char	cnt;
	unsigned short	err_change;		/* A200_02 */
	
	/* エラー発生なら表示するエラー番号を設定 */
	if( gErrStatus != 0 )
	{
		/* 全エラー(16ビット)確認 */
		msk = 0x0001;
		for( cnt=0; cnt<16; cnt++ )
		{
			/* 一致すればエラー番号を設定して確認終了 */
			if( gErrStatus & msk )
			{
				gError = tErrorCode[cnt];	/* エラー番号設定 */
				break;
			}
			msk <<= 1;		/* 次ビットチェック */
			gError = 0;		/* エラーがなければエラー番号クリア */
		}
	}
	
/* A200_02<S> */
	/* エラー表示なし(仕様追加分) */
	if( gErrDisp == 0 )
	{
		/* 新規エラーなら記憶値更新(商品送り出し機関連以外) */
		err_change = (gErrStatus & ~cERR_ITEM) ^ gErrStatusMem;	/* 前回との変化を取得 */
		if( err_change != 0 )
		{
			/* 全エラー(16ビット)確認 */
			msk = 0x0001;
			for( cnt=0; cnt<16; cnt++ )
			{
				/* ビット変化あり? */
				if( err_change & msk )
				{
					/* OFF→ON変化? */
					if( gErrStatus & msk )
					{
						gErrorMem = tErrorCode[cnt];	/* エラー番号記憶値更新 */
						gErrStatusMem |= msk;			/* 保存データ更新 */
						
						/* 入金中ではないならエラー表示タイマー再設定(新規エラー発生からタイマー開始) */
						if( gMoneyIn == 0 )
						{
							gTmErrDisp = cTM_ERR_DISP;	/* エラー表示タイマー設定 */
						}
					}
					else
					{
						gErrStatusMem &= ~msk;	/* 保存データ更新 */
					}
					break;
				}
				msk <<= 1;	/* 次ビットチェック */
			}
		}
	}
/* A200_02<E> */
}
