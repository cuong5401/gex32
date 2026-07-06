/************************************************************************
*	ファイル名	:	mode.h												*
*---------------:-------------------------------------------------------*
*	機能		:	動作処理ヘッダーファイル							*
************************************************************************/
#ifndef _MODE
#define _MODE

#define cMD_STEP00		0		/* モード処理ステップ00 */
#define cMD_STEP01		1		/* モード処理ステップ01 */
#define cMD_STEP02		2		/* モード処理ステップ02 */
#define cMD_STEP03		3		/* モード処理ステップ03 */
#define cMD_STEP04		4		/* モード処理ステップ04 */
#define cMD_STEP05		5		/* モード処理ステップ05 */
#define cMD_STEP06		6		/* モード処理ステップ06 */
#define cMD_STEP07		7		/* モード処理ステップ07 */
#define cMD_STEP08		8		/* モード処理ステップ08 */
#define cMD_STEP09		9		/* モード処理ステップ09 */
#define cMD_STEP10		10		/* モード処理ステップ10 */
#define cMD_STEP11		11		/* モード処理ステップ11 */
#define cMD_STEP12		12		/* モード処理ステップ12 */	/* A102_02 */

#define cMD_OVER		0xff	/* モードRAM異常時設定値 */
#define cMD_STEP_OVER	0xff	/* モード処理ステップRAM異常時設定値 */

#define cMD_TOP		cMD_CLOCK_SET	/* メンテナンスモード先頭 */
#define cHMD_TOP	cMD_LED_TEST	/* ハードテスト先頭 */


void mMode( void );
void pMdNormal( void );
void pMdClockSet( void );
void pMdUnitNoSet( void );
void pMdItemPrcSet( void );
void pMdItemCntSet( void );
void pMdMoneyRtnSet( void );
void pMdMoneyTest( void );
void pMdCoinOutTest( void );
void pMdItemOutTest( void );
void pMdChangeChk( void );
void pMdSaleChk( void );
void pMdItemOutChk( void );
void pMdReturnChk( void );
void pMdMoneyChk( void );
void pMdCoinOutChk( void );
void pMdPulseChk( void );
void pMdErrDispSet( void );	/* A200_02 */
void pMdCoinCol( void );	/* A200_03 */
void pMdSaleOut( void );	/* A200_04 */
void pMdPrinSet( void );	/* A202_02 */
/* gA01_03<S> */
void pMdHopperMent( void );
void pMdHopperChk( void );
/* gA01_03<E> */

void pMdLedTest( void );
void pMdSwTest( void );
void pMdPrinTest( void );
void pMdPcTest( void );
void pMdEepromTest( void );

void pToReset( void );

unsigned char pGetMaxDay( unsigned short year, unsigned char month );
void pRtcRead( ST_CLOCK *clock );

#endif
