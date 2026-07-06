/************************************************************************
*	ファイル名	:	input.h												*
*---------------:-------------------------------------------------------*
*	機能		:	入力処理ヘッダーファイル							*
************************************************************************/
#ifndef _INPUT
#define _INPUT

#define cKEY_NUM	4		/* スイッチ入力数 */
#define cKEY_CHAT	3		/* スイッチ入力チャタリング回数 */
#define cSW2		0x08	/* SW2スイッチマスク値 */
#define cSW3		0x04	/* SW3スイッチマスク値 */
#define cSW4		0x02	/* SW4スイッチマスク値 */
#define cSW5		0x01	/* SW5スイッチマスク値 */

#define cCHAT		3		/* ポート入力チャタリング回数 */

void mInput( void );
void pKeyIn( unsigned char mask );
void pPortIn( unsigned char port, unsigned char no );

#endif
