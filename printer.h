/************************************************************************
*	ファイル名	:	printer.h											*
*---------------:-------------------------------------------------------*
*	機能		:	プリンター処理ヘッダーファイル						*
************************************************************************/
#ifndef _PRINTER
#define _PRINTER

#define Nul			0x00			/* Null・コード */
#define Stx			0x02			/* テキストの開始・コード */
#define Etx			0x03			/* テキストの終了・コード */
#define Enq			0x05			/* プリンタのステータス出力・コード */
#define Ht			0x09			/* 水平タブ移動・コード */
#define Lf			0x0a			/* ラインフィード・コード */
#define Hm			0x0b			/* 終了・コード */
#define Ff			0x0c			/* 改ページ・コード */
#define Cr			0x0d			/* キャリッジリターン・コード */
#define So			0x0e			/* 自動解除付き横倍拡大指定・コード */
#define Dc2			0x12			/* コマンド・コード */
#define Dc3			0x13			/* コマンド・コード */
#define Dc4			0x14			/* 自動解除付き横倍解除・コード */
#define Can			0x18			/* キャンセル・コード */
#define Esc			0x1b			/* エスケープ・コード */
#define Fs			0x1c			/* コマンド・コード */
#define Ki			0x26			/* 漢字モード */
#define Ko			0x2e			/* 漢字解除 */


void mPrinter( void );
void pPrinterCtrl0( void );
void pPrinterCtrl1( void );
void pPrinterBaudRate( void );      /* A202_02 */

void pEditPrintData( void );
void pEditData( unsigned char *p, unsigned char dt );
void pEditNum( unsigned char *p, unsigned char Num, unsigned short dt );
void pEditNum2( unsigned char *p, unsigned char Num, unsigned short dt );
void pZeroSupress( unsigned char *p, unsigned char Num );

#endif
