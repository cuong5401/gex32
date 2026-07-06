/************************************************************************
*	ファイル名	:	eeprom.h											*
*---------------:-------------------------------------------------------*
*	機能		:	EEPROM処理ヘッダーファイル							*
************************************************************************/
#ifndef _EEPROM
#define _EEPROM

/* EEPROM書き込みアドレス */
#define cERM_TOP		0		/* EEPROM最初アドレス */

#define cERM_CHANGE		0		/* 0～31:両替回数(2バイト*16=32バイト) */
#define cERM_SALE1		32		/* 32～63:商品1販売回数(2バイト*16=32バイト) */
#define cERM_SALE2		64		/* 64～95:商品2販売回数(2バイト*16=32バイト) */
#define cERM_ITEM1OUT	96		/* 96～127:商品1販売個数(2バイト*16=32バイト) */
#define cERM_ITEM2OUT	128		/* 128～159:商品2販売個数(2バイト*16=32バイト) */
#define cERM_RETURN		160		/* 160～191:つり銭返却回数(2バイト*16=32バイト) */
#define cERM_100IN		192		/* 192～223:100円入金枚数(2バイト*16=32バイト) */
#define cERM_500IN		224		/* 224～255:500円入金枚数(2バイト*16=32バイト) */
#define cERM_1000IN		256		/* 256～287:1000円入金枚数(2バイト*16=32バイト) */
#define cERM_100OUT		288		/* 288～319:100円払い出し枚数(2バイト*16=32バイト) */
#define cERM_PULSE		320		/* 320～351:外部パルス回数(2バイト*16=32バイト) */

#define cERM_CL			1024	/* 1024:出荷状態(1バイト) */
#define cERM_UNO		1025	/* 1025:機械№(1バイト) */
#define cERM_PRICE1		1026	/* 1026:商品1販売金額(1バイト) */
#define cERM_PRICE2		1027	/* 1027:商品2販売金額(1バイト) */
#define cERM_COUNT1		1028	/* 1028:商品2販売個数(1バイト) */
#define cERM_COUNT2		1029	/* 1029:商品2販売個数(1バイト) */
#define cERM_MONEYRTN	1030	/* 1030:残金返却(1バイト) */
#define cERM_ERRDISP	1031	/* 1031:エラー表示(1バイト) */	/* A200_02 */
#define cERM_SALEOUT	1032	/* 1032:売上払い出し枚数(2バイト) */	/* A200_04 */
#define cERM_PRINMODE	1034	/* 1034:プリンタモード(1バイト) */	/* A202_02 */

#define cERM_UPCHANGE	1040	/* 1040～1041:更新時両替回数(2バイト) ※PageWriteの仕様上、B0～B3が0のアドレスから開始する。EEPROMデータシート参照 */
#define cERM_UPSALE1	1042	/* 1042～1043:更新時商品1販売回数(2バイト) */
#define cERM_UPSALE2	1044	/* 1044～1045:更新時商品2販売回数(2バイト) */
#define cERM_UPITEM1OUT	1046	/* 1046～1047:更新時商品1販売個数(2バイト) */
#define cERM_UPITEM2OUT	1048	/* 1048～1049:更新時商品2販売個数(2バイト) */
#define cERM_UPRETURN	1050	/* 1050～1051:更新時つり銭返却回数(2バイト) */
#define cERM_UP100IN	1052	/* 1052～1053:更新時100円入金枚数(2バイト) */
#define cERM_UP500IN	1054	/* 1054～1055:更新時500円入金枚数(2バイト) */
#define cERM_UP1000IN	1056	/* 1056～1057:更新時1000円入金枚数(2バイト) */
#define cERM_UP100OUT	1058	/* 1058～1059:更新時100円払い出し枚数(2バイト) */
#define cERM_UPPULSE	1060	/* 1060～1061:更新時外部パルス回数(2バイト) */

#define cERM_UPCLOCK	1072	/* 1072～1076:更新時刻(5バイト) ※PageWriteの仕様上、B0～B3が0のアドレスから開始する。EEPROMデータシート参照 */

/* gA01_03<S> */
#define cERM_HOPPERCNT	1088	/* 1088～1091:ホッパー動作回数(4バイト) */
#define cERM_HOPPERMENT	1092	/* 1092:ホッパー劣化状態(1バイト) */
/* gA01_03<E> */
#define cERM_END		2047	/* EEPROM最終アドレス */


void mEeprom( void );
void pEepromInit( void );
void pEepromSetting( void );
void pEepromRead( unsigned short add, unsigned char cnt, unsigned char *dat );
void pEepromRead_0( void );
void pEepromRead_1( void );
void pEepromWrite( unsigned short add, unsigned char cnt, unsigned char *dat );
void pEepromWrite_0( void );
void pEepromWrite_1( void );
void pEepromWrite_2( void );
void pEepromWrite_3( void );
unsigned char pEepromDataSum( void );
unsigned char pBcdDataChk( unsigned short Num, unsigned short Min, unsigned short Max );

#endif
