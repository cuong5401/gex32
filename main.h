/************************************************************************
*	ファイル名	:	main.h												*
*---------------:-------------------------------------------------------*
*	機能		:	メイン処理ヘッダーファイル							*
************************************************************************/
#ifndef _MAIN
#define _MAIN

/* ポート定義 */
/* P03,P05,P07 */
//#define gi				PORT0.PIDR.BIT.B3
#define giSTANDBY			PORT0.PIDR.BIT.B5	/* 停電検出(負論理) */
#define giITEM_ERR			PORT0.PIDR.BIT.B7	/* 商品送り出し機 エラー入力 */

//#define go				PORT0.PODR.BIT.B3
//#define go				PORT0.PODR.BIT.B5
//#define go				PORT0.PODR.BIT.B7

/* P12～P17 */
#define giEEPROM_SCL		PORT1.PIDR.BIT.B2	/* EEPROM SCL入出力(I2C) */
#define giEEPROM_SDA		PORT1.PIDR.BIT.B3	/* EEPROM SDA入出力(I2C) */
//#define gi				PORT1.PIDR.BIT.B4
//#define gi				PORT1.PIDR.BIT.B5
//#define gi				PORT1.PIDR.BIT.B6
//#define gi				PORT1.PIDR.BIT.B7

#define goEEPROM_SCL		PORT1.PODR.BIT.B2	/* EEPROM SCL入出力(I2C) */
#define goEEPROM_SDA		PORT1.PODR.BIT.B3	/* EEPROM SDA入出力(I2C) */
#define goDISP_ENABLE		PORT1.PODR.BIT.B4	/* 表示 ENABLE出力 */
#define goHOPPER_TURN		PORT1.PODR.BIT.B5	/* 硬貨払い出し機 正転出力 */	/* A102_04 */
#define goDISP_LATCH		PORT1.PODR.BIT.B6	/* 表示 LATCH出力 */
#define goDISP_DATA			PORT1.PODR.BIT.B7	/* 表示 DATA出力 */

/* P20～P27 */
//#define gi				PORT2.PIDR.BIT.B0
//#define gi				PORT2.PIDR.BIT.B1
//#define gi				PORT2.PIDR.BIT.B2
#define giDISP_KEY			PORT2.PIDR.BIT.B3	/* 表示 KEY入力 */
#define giHOPPER_CNT		PORT2.PIDR.BIT.B4	/* 硬貨払い出し機 払い出しセンサー入力 */
//#define gi				PORT2.PIDR.BIT.B5
//#define gi				PORT2.PIDR.BIT.B6
//#define gi				PORT2.PIDR.BIT.B7

#define goCHANGE_SW_SDO		PORT2.PODR.BIT.B0	/* 両替スイッチ 売り切れ出力(未使用) */
#define goCHANGE_SW_SEL		PORT2.PODR.BIT.B1	/* 両替スイッチ 選択出力 */
#define goDISP_CLOCK		PORT2.PODR.BIT.B2	/* 表示 CLOCK出力 */
//#define go				PORT2.PODR.BIT.B3
//#define go				PORT2.PODR.BIT.B4
//#define go				PORT2.PODR.BIT.B5
//#define go				PORT2.PODR.BIT.B6
//#define go				PORT2.PODR.BIT.B7

/* P30～P37(P35は入力専用) */
//#define gi				PORT3.PIDR.BIT.B0
//#define gi				PORT3.PIDR.BIT.B1
//#define gi				PORT3.PIDR.BIT.B2
//#define gi				PORT3.PIDR.BIT.B3
//#define gi				PORT3.PIDR.BIT.B4
//#define gi				PORT3.PIDR.BIT.B5
//#define gi				PORT3.PIDR.BIT.B6
//#define gi				PORT3.PIDR.BIT.B7

//#define goHOPPER_TURN		PORT3.PODR.BIT.B0	/* 硬貨払い出し機 正転出力 */	/* A102_04 */
#define goHOPPER_RETURN		PORT3.PODR.BIT.B1	/* 硬貨払い出し機 逆転出力 */
//#define go				PORT3.PODR.BIT.B2
//#define go				PORT3.PODR.BIT.B3
//#define go				PORT3.PODR.BIT.B4
//#define go				PORT3.PODR.BIT.B6
//#define go				PORT3.PODR.BIT.B7

/* P40～P47 */
//#define gi				PORT4.PIDR.BIT.B0
//#define gi				PORT4.PIDR.BIT.B1
//#define gi				PORT4.PIDR.BIT.B2
//#define gi				PORT4.PIDR.BIT.B3
//#define gi				PORT4.PIDR.BIT.B4
//#define gi				PORT4.PIDR.BIT.B5
#define giCOIN_500_FULL		PORT4.PIDR.BIT.B6	/* 500円硬貨満タンセンサー入力(負論理) */
#define giRETURN_SW			PORT4.PIDR.BIT.B7	/* 返却スイッチ入力(負論理) */

//#define go				PORT4.PODR.BIT.B0
//#define go				PORT4.PODR.BIT.B1
//#define go				PORT4.PODR.BIT.B2
//#define go				PORT4.PODR.BIT.B3
//#define go				PORT4.PODR.BIT.B4
#define goCOIN_500_FULL		PORT4.PODR.BIT.B5	/* 500円硬貨満タンセンサー出力 */
//#define go				PORT4.PODR.BIT.B6
//#define go				PORT4.PODR.BIT.B7

/* P50～P55 */
//#define gi				PORT5.PIDR.BIT.B0
#define giSALE_SW1			PORT5.PIDR.BIT.B1	/* 販売スイッチ1入力(負論理) */
//#define gi				PORT5.PIDR.BIT.B2
//#define gi				PORT5.PIDR.BIT.B3
#define giHOPPER_NEND		PORT5.PIDR.BIT.B4	/* 硬貨払い出し機 ニアエンドセンサー入力 */
#define giCHANGE_SW			PORT5.PIDR.BIT.B5	/* 両替スイッチ入力(負論理) */

#define goSALE_SW2_SEL		PORT5.PODR.BIT.B0	/* 販売スイッチ2 選択出力 */
//#define go				PORT5.PODR.BIT.B1
#define goSALE_SW1_SDO		PORT5.PODR.BIT.B2	/* 販売スイッチ1 売り切れ出力 */
#define goSALE_SW1_SEL		PORT5.PODR.BIT.B3	/* 販売スイッチ1 選択出力 */
//#define go				PORT5.PODR.BIT.B4
//#define go				PORT5.PODR.BIT.B5

/* PA0～PA7 */
//#define gi				PORTA.PIDR.BIT.B0
//#define gi				PORTA.PIDR.BIT.B1
//#define gi				PORTA.PIDR.BIT.B2
#define giPRIN_RXD			PORTA.PIDR.BIT.B3	/* プリンター RXD入力(SCI) */
//#define gi				PORTA.PIDR.BIT.B4
//#define gi				PORTA.PIDR.BIT.B5
//#define gi				PORTA.PIDR.BIT.B6
//#define gi				PORTA.PIDR.BIT.B7

//#define go				PORTA.PODR.BIT.B0
//#define go				PORTA.PODR.BIT.B1
//#define go				PORTA.PODR.BIT.B2
//#define go				PORTA.PODR.BIT.B3
#define goPRIN_TXD			PORTA.PODR.BIT.B4	/* プリンター TXD出力(SCI) */
#define goBILL_SYN			PORTA.PODR.BIT.B5	/* 紙幣識別機 SYN信号出力 */
#define goPRIN_RTS			PORTA.PODR.BIT.B6	/* プリンター RTS出力 */
#define goITEM2_SEL			PORTA.PODR.BIT.B7	/* 商品送り出し機 商品2選択出力(負論理) */

/* PB0～PB7 */
#define giPC_RXD			PORTB.PIDR.BIT.B0	/* 外部通信 RXD入力(SCI) */
//#define gi				PORTB.PIDR.BIT.B1
//#define gi				PORTB.PIDR.BIT.B2
//#define gi				PORTB.PIDR.BIT.B3
//#define gi				PORTB.PIDR.BIT.B4
#define giITEM_ON			PORTB.PIDR.BIT.B5	/* 商品送り出し機 在庫検出入力(負論理) */
//#define gi				PORTB.PIDR.BIT.B6
//#define gi				PORTB.PIDR.BIT.B7

//#define go				PORTB.PODR.BIT.B0
#define goPC_TXD			PORTB.PODR.BIT.B1	/* 外部通信 TXD出力(SCI) */
#define goPC_RTS			PORTB.PODR.BIT.B2	/* 外部通信 RTS出力 */
//#define go				PORTB.PODR.BIT.B3
#define goITEM1_SEL			PORTB.PODR.BIT.B4	/* 商品送り出し機 商品1選択出力(負論理) */
//#define go				PORTB.PODR.BIT.B5
#define goITEM_OUT			PORTB.PODR.BIT.B6	/* 商品送り出し機 送り出し出力 */
//#define go				PORTB.PODR.BIT.B7

/* PC0～PC7 */
#define giPRIN_CTS			PORTC.PIDR.BIT.B0	/* プリンター CTS入力 */
//#define gi				PORTC.PIDR.BIT.B1
#define giSALE_SW2			PORTC.PIDR.BIT.B2	/* 販売スイッチ2入力(負論理) */
//#define gi				PORTC.PIDR.BIT.B3
//#define gi				PORTC.PIDR.BIT.B4
//#define gi				PORTC.PIDR.BIT.B5
//#define gi				PORTC.PIDR.BIT.B6
//#define gi				PORTC.PIDR.BIT.B7

//#define go				PORTC.PODR.BIT.B0
//#define go				PORTC.PODR.BIT.B1
//#define go				PORTC.PODR.BIT.B2
#define goSALE_SW2_SDO		PORTC.PODR.BIT.B3	/* 販売スイッチ2 売り切れ出力 */
#define goEEPROM_WP			PORTC.PODR.BIT.B4	/* EEPROM WP出力 */
#define goCOIN_100_BLK		PORTC.PODR.BIT.B5	/* 硬貨選別機 100円禁止出力(負論理) */
#define goCOIN_500_BLK		PORTC.PODR.BIT.B6	/* 硬貨選別機 500円禁止出力(負論理) */
//#define go				PORTC.PODR.BIT.B7

/* PD0～PD7 */
//#define gi				PORTD.PIDR.BIT.B0
//#define gi				PORTD.PIDR.BIT.B1
//#define gi				PORTD.PIDR.BIT.B2
//#define gi				PORTD.PIDR.BIT.B3
#define giPULSE_A			PORTD.PIDR.BIT.B4	/* 外部パルス A接点入力(負論理) */
//#define gi				PORTD.PIDR.BIT.B5
//#define gi				PORTD.PIDR.BIT.B6
#define giPULSE_B			PORTD.PIDR.BIT.B7	/* 外部パルス B接点入力(負論理) */

//#define go				PORTD.PODR.BIT.B0
//#define go				PORTD.PODR.BIT.B1
//#define go				PORTD.PODR.BIT.B2
//#define go				PORTD.PODR.BIT.B3
//#define go				PORTD.PODR.BIT.B4
//#define go				PORTD.PODR.BIT.B5
//#define go				PORTD.PODR.BIT.B6
//#define go				PORTD.PODR.BIT.B7

/* PE0～PE7 */
//#define gi				PORTE.PIDR.BIT.B0
//#define gi				PORTE.PIDR.BIT.B1
#define giBILL_RXD			PORTE.PIDR.BIT.B2	/* 紙幣識別機 RXD入力(SCI) */
//#define gi				PORTE.PIDR.BIT.B3
#define giALARM				PORTE.PIDR.BIT.B4	/* 警報ブザー入力(負論理) */
//#define gi				PORTE.PIDR.BIT.B5
//#define gi				PORTE.PIDR.BIT.B6
//#define gi				PORTE.PIDR.BIT.B7

//#define go				PORTE.PODR.BIT.B0
#define goBILL_TXD			PORTE.PODR.BIT.B1	/* 紙幣識別機 TXD出力(SCI) */
//#define go				PORTE.PODR.BIT.B2
//#define go				PORTE.PODR.BIT.B3
//#define go				PORTE.PODR.BIT.B4
//#define go				PORTE.PODR.BIT.B5
//#define go				PORTE.PODR.BIT.B6
//#define go				PORTE.PODR.BIT.B7

/* PH0～PH3 */
#define giCOIN_CON			PORTH.PIDR.BIT.B0	/* 硬貨選別機 コネクタ抜け入力 */
#define giCOIN_100			PORTH.PIDR.BIT.B1	/* 硬貨選別機 100円入金入力(負論理) */
#define giCOIN_500			PORTH.PIDR.BIT.B2	/* 硬貨選別機 500円入金入力(負論理) */
#define giCOIN_ERR			PORTH.PIDR.BIT.B3	/* 硬貨選別機 エラー入力 */

//#define go				PORTH.PODR.BIT.B0
//#define go				PORTH.PODR.BIT.B1
//#define go				PORTH.PODR.BIT.B2
//#define go				PORTH.PODR.BIT.B3

/* PJ1,PJ3 */
//#define gi				PORTJ.PIDR.BIT.B1
//#define giPC_CTS			PORTJ.PIDR.BIT.B3	/* 外部通信 CTS入力 */

//#define go				PORTJ.PODR.BIT.B1
//#define go				PORTJ.PODR.BIT.B3


void main( void );
void port_init( void );
void clock_init( void );
void CMT0_init( void );
void SCI5_init( void );
void SCI6_init( void );
void SCI12_init( void );
void RIIC0_init( void );

#endif
