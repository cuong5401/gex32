/************************************************************************
*	ファイル名	:	pc.h												*
*---------------:-------------------------------------------------------*
*	機能		:	外部通信処理ヘッダーファイル						*
************************************************************************/
#ifndef _PC
#define _PC

void mPc( void );
unsigned char pBCCCheck( unsigned char *p, unsigned char len );
void pBCCMake( unsigned char *p, unsigned char len );
unsigned char pHex2Dec( unsigned char *p );

#endif
