/************************************************************************
*	ファイル名	:	display.h											*
*---------------:-------------------------------------------------------*
*	機能		:	表示処理ヘッダーファイル							*
************************************************************************/
#ifndef _DISPLAY
#define _DISPLAY

/* セグメント表示データ */
#define cSG_0		0x3f	/* 表示 0 データ */
#define cSG_1		0x06	/* 表示 1 データ */
#define cSG_2		0x5b	/* 表示 2 データ */
#define cSG_3		0x4f	/* 表示 3 データ */
#define cSG_4		0x66	/* 表示 4 データ */
#define cSG_5		0x6d	/* 表示 5 データ */
#define cSG_6		0x7d	/* 表示 6 データ */
#define cSG_7		0x27	/* 表示 7 データ */
#define cSG_8		0x7f	/* 表示 8 データ */
#define cSG_9		0x67	/* 表示 9 データ */

#define cSG_A		0x77	/* 表示 A データ */
#define cSG_B		0x7c	/* 表示 B データ */
#define cSG_C		0x39	/* 表示 C データ */
#define cSG_D		0x5e	/* 表示 D データ */
#define cSG_E		0x79	/* 表示 E データ */
#define cSG_F		0x71	/* 表示 F データ */
#define cSG_G		0x6f	/* 表示 G データ */
#define cSG_H		0x76	/* 表示 H データ */
#define cSG_I		0x04	/* 表示 I データ */
/*#define cSG_J		0x*/	/* 表示 J データ */
/*#define cSG_K		0x*/	/* 表示 K データ */
#define cSG_L		0x38	/* 表示 L データ */
/*#define cSG_M		0x*/	/* 表示 M データ */
#define cSG_N		0x54	/* 表示 N データ */
#define cSG_O		0x5c	/* 表示 O データ */
#define cSG_O2		0x63	/* 表示 O(上) データ  */
#define cSG_P		0x73	/* 表示 P データ */
/*#define cSG_Q		0x*/	/* 表示 Q データ */
#define cSG_R		0x50	/* 表示 R データ */
#define cSG_S		0x64	/* 表示 S データ */
#define cSG_T		0x78	/* 表示 T データ */
#define cSG_U		0x3e	/* 表示 U データ */
/*#define cSG_V		0x*/	/* 表示 V データ */
/*#define cSG_W		0x*/	/* 表示 W データ */
#define cSG_X		0x76	/* 表示 X データ */
#define cSG_Y		0x6e	/* 表示 Y データ */
/*#define cSG_Z		0x*/	/* 表示 Z データ */

#define cSG_a		0x01	/* セグメント a */
#define cSG_b		0x02	/* セグメント b */
#define cSG_c		0x04	/* セグメント c */
#define cSG_d		0x08	/* セグメント d */
#define cSG_e		0x10	/* セグメント e */
#define cSG_f		0x20	/* セグメント f */
#define cSG_BAR		0x40	/* セグメント g */
#define cSG_DOT		0x80	/* セグメント . */

#define cSG_SPS		0x00	/* 全消灯 */
#define cSG_ALL		0xff	/* 全点灯 */

#define cLD8		0x01	/* 1個目 */
#define cLD9		0x02	/* 2個目 */
#define cLD10		0x04	/* 3個目 */


void mDisplay( void );
void pDspNormal( void );
void pDspClockSet( void );
void pDspUnitNoSet( void );
void pDspItemPrcSet( void );
void pDspItemCntSet( void );
void pDspMoneyRtnSet( void );
void pDspMoneyTest( void );
void pDspCoinOutTest( void );
void pDspItemOutTest( void );
void pDspChangeChk( void );
void pDspSaleChk( void );
void pDspItemOutChk( void );
void pDspReturnChk( void );
void pDspMoneyChk( void );
void pDspCoinOutChk( void );
void pDspPulseChk( void );
void pDspErrDispSet( void );	/* A200_02 */
void pDspCoinCol( void );	/* A200_03 */
void pDspSaleOut( void );	/* A200_04 */
void pDspPrinSet( void );	/* A202_02 */
/* gA01_03<S> */
void pDspHopperMent( void );
void pDspHopperChk( void );
/* gA01_03<E> */

void pDspLedTest( void );
void pDspSwTest( void );
void pDspPrinTest( void );
void pDspPcTest( void );
void pDspEepromTest( void );

void pDspTableSet( unsigned char *table, unsigned char num );
void pDspSet( unsigned char data1, unsigned char data2, unsigned char data3, unsigned char data4, unsigned char num );
void pDspErr( unsigned char err );
void pDspNoZeroSupSet( unsigned short num );
void pDspZeroSupSet( unsigned short num, unsigned char num2, unsigned char num3 );

#endif
