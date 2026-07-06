/************************************************************************
*	ファイル名	:	ram.h												*
*---------------:-------------------------------------------------------*
*	機能		:	RAMヘッダーファイル									*
************************************************************************/
#ifdef RAM_DEFINE
	#define EXT
#else
	#define EXT extern
#endif

/*------------------*/
/* ビットフィールド */
/*------------------*/
typedef struct {	/* バイト */
	unsigned char B0:1;
	unsigned char B1:1;
	unsigned char B2:1;
	unsigned char B3:1;
	unsigned char B4:1;
	unsigned char B5:1;
	unsigned char B6:1;
	unsigned char B7:1;
} BYTE_FIELD;

typedef struct {	/* ワード */
	unsigned short B0:1;
	unsigned short B1:1;
	unsigned short B2:1;
	unsigned short B3:1;
	unsigned short B4:1;
	unsigned short B5:1;
	unsigned short B6:1;
	unsigned short B7:1;
	unsigned short B8:1;
	unsigned short B9:1;
	unsigned short Ba:1;
	unsigned short Bb:1;
	unsigned short Bc:1;
	unsigned short Bd:1;
	unsigned short Be:1;
	unsigned short Bf:1;
} WORD_FIELD;

typedef union
{
	unsigned char	BYTE;
	BYTE_FIELD		BIT;
} TYPE_BYTE;

typedef union
{
	unsigned short	WORD;
	WORD_FIELD		BIT;
} TYPE_WORD;

typedef union
{
	unsigned long	DWORD;
	WORD_FIELD		DBIT[2];
} TYPE_DWORD;

/*--------------*/
/* タイマー関連 */
/*--------------*/
EXT TYPE_BYTE _gTimerStatus;	/* 処理状態 */
	#define gfMainTimer		_gTimerStatus.BIT.B1	/* メインタイマー状態 1:10ms経過 */
	#define gfScanTimer		_gTimerStatus.BIT.B2	/* 入力確認タイマー状態 1:10ms経過 */

EXT unsigned short	gTmVer;			/* バージョン表示タイマー */
	#define cTM_VER		1000		/* 表示時間 2s/2ms=1000 */

EXT unsigned char	gTm10ms;		/* 10msタイマー */
	#define cTM_10MS	5			/* 経過時間 10ms/2ms=5 */

EXT unsigned char	gTmSwitch;		/* 点滅表示タイマー */
	#define cTM_SWITCH	50			/* 点滅時間 500ms/10ms=50 */

EXT unsigned short	gTmMode;			/* 動作タイマー */
	#define cTM_UPDATE			200		/* 更新移行時間 2s/10ms=200 */
/* A201_02<S> */
	#define cTM_CNT_TITLE		100		/* 項目表示時間 1s/10ms=100 */
	#define cTM_IDLE_RE			1000	/* 待機状態復帰時間 10s/10ms=1000 */
/* A201_02<E> */
	#define cTM_RESULT			200		/* 結果表示時間 2s/10ms=200 */
	#define cTM_SW_INPUT		10		/* 連続加算時間 100ms/10ms=10 */
	#define cTM_SW_INPUT_START	100		/* 連続加算開始時間 1s/10ms=100 */
	#define cTM_COIN_COL_START	100		/* 硬貨回収開始時間 1s/10ms=100 */
	#define cTM_LED_TEST		50		/* LEDテスト切り替え時間 500ms/10ms=50 */
	#define cTM_SW_TEST_RET		200		/* スイッチテスト終了時間 2s/10ms=200 */
	#define cTM_SUBCLOCK		400		/* サブクロック発振安定待機時間 4s/10ms=400 */
/* gA01_03<S> */
	#define cTM_HOPPER_CLR		200		/* ホッパー劣化状態クリア開始時間 2s/10ms=200 */
	#define cTM_HOPPER_RET		300		/* ホッパー劣化状態クリア完了表示時間 3s/10ms=300 */
/* gA01_03<E> */

EXT unsigned short	gTmHopper;			/* 硬貨払い出し機タイマー */
	#define cTM_HOPPER_T1		1500	/* 正転時間 3s/2ms=1500  */
	#define cTM_HOPPER_T2		150		/* 待機時間 300ms/2ms=150 */
	#define cTM_HOPPER_T3		500		/* 逆転時間 1s/2ms=500 */
	#define cTM_HOPPER_T5		250		/* ニアエンドセンサー反応時逆転時間 500ms/2ms=250 */
	#define cTM_HOPPER_T6		15		/* ブレーキ時間 30ms/2ms=15 */
	#define cTM_HOPPER_WAIT		1		/* IFリセット時間 2ms(約100us以上)/2ms=1 */
	#define cTM_HOPPER_RE_WAIT	250		/* 逆転時ニアエンド確認時間 500ms/2ms=250 */

EXT unsigned short	gTmHopperOut;	/* 払い出しセンサータイマー */
	#define cTM_HOPPER_T8	5		/* 遮光時間 10ms/2ms=5 */
/* gA01_02<S> */
//	#define cTM_HOPPER_T10	35		/* 通過時間 70ms/2ms=35 */
	#define cTM_HOPPER_HPL1	28		/* 通過時間 56ms/2ms=28 */
	#define cTM_HOPPER_HPL2	35		/* 通過時間 70ms/2ms=35 */
	#define cTM_HOPPER_HPL3	43		/* 通過時間 86ms/2ms=43 */
	#define cTM_HOPPER_ERR	125		/* 通過時間 250ms/2ms=125 */
/* gA01_02<E> */

EXT unsigned char	gTmHopperNend;	/* 100円硬貨切れ確定タイマー */
	#define cTM_HOPPER_NEND	100		/* 確定時間 1s/10ms=100 */

EXT unsigned short	gTmBillConet;	/* 紙幣識別機コネクタ抜け検出タイマー */
	#define cTM_BILL_CONET	300		/* 検出時間 3s/10ms=300 */

EXT unsigned short	gTmBillDisp;	/* 紙幣識別機処理制限タイマー */
	#define cTM_BILL_DISP	30000	/* 制限時間 300s/10ms=30000 */

EXT unsigned char	gTmMoneyRun;	/* 入金待機タイマー */
	#define cTM_MONEY_RUN	150		/* 待機時間 1.5s/10ms=150 */

EXT unsigned char	gTmPrinWait;	/* プリンター通信テスト遅延タイマー */
	#define cTM_PRIN_WAIT	1		/* 遅延時間 2ms/2ms=1 */

EXT unsigned char	gTmPcWait;		/* 外部通信テスト遅延タイマー */
	#define cTM_PC_WAIT	1			/* 遅延時間 2ms/2ms=1 */

EXT unsigned short	gTmPulseA;		/* 外部パルスA接点入力タイマー */
EXT unsigned short	gTmPulseB;		/* 外部パルスB接点入力タイマー */
	#define cTM_PULSE_MIN	24		/* 最小値 50ms/2ms=25(マージン-2msで24) */
	#define cTM_PULSE_MAX	251		/* 最大値 500ms/2ms=250(マージン+2msで251) */
	#define cTM_PULSE_LIMIT	500		/* 限界値 1s/2ms=500 */

EXT unsigned char	gTmPulseWait;	/* 外部パルス禁止タイマー */
	#define cTM_PULSE_WAIT	4		/* 禁止時間 50ms/10ms=5(マージン-10msで4) */

EXT unsigned char	gTmItem;		/* 商品送り出し機タイマー */
	#define cTM_ITEM_OUT	200		/* 送り出し時間 2s/10ms=200 */

EXT unsigned char	gTmItemBoard;	/* 商品送り出し機搬送板タイマー */
	#define cTM_ITEM_BOARD	25		/* 搬出板移動時間 250ms/10ms=25 */

EXT unsigned char	gTmItemChk;		/* 商品売り切れチェックタイマー */
	#define cTM_ITEM_CHK	1		/* チェック時間 2ms/2ms=1 */

EXT unsigned char	gTmItemErr;		/* 商品送り出し機エラータイマー */
	#define cTM_ITEM_ERR_WAIT	30	/* 待ち時間 300ms/10ms=30 */
	#define cTM_ITEM_ERR		70	/* 確定時間 700ms/10ms=70 */

EXT unsigned short	gTmItemErrDisp;	/* 商品送り出し機エラー表示タイマー */
	#define cTM_ITEM_ERR_DISP	500	/* エラー表示時間 5s/10ms=500 */

/* A200_02<S> */
EXT unsigned short	gTmErrDisp;		/* エラー表示タイマー */
	#define cTM_ERR_DISP	500		/* エラー表示時間 5s/10ms=500 */
/* A200_02<E> */

EXT unsigned char	gTm500Chk;		/* 500円硬貨満タンセンサーチェックタイマー */
	#define cTM_500_CHK		1		/* チェック時間 2ms/2ms=1 */

EXT unsigned char	gTmEeprom;		/* EEPROMタイマー */
	#define cTM_EEPROM_TIMEOUT	25	/* 読み書きタイムアウト 50ms/2ms=25 */

EXT unsigned char	gTmEepromWait;	/* EEPROM書き込み待ちタイマー */
	#define cTM_EEPROM_WAIT	3		/* 待ち時間 6ms/2ms=3 */

EXT unsigned short	gTmReturn;		/* つり銭返却待ちタイマー */
	#define cTM_RETURN		1000	/* 待ち時間 10s/10ms=1000 */

/*--------------*/
/* 表示基板関連 */
/*--------------*/
EXT unsigned char	gSendCnt;		/* 表示転送カウンタ */
EXT unsigned char	gDispData[8];	/* 表示データ */
	#define gLD1	gDispData[3]	/* 1桁目 */
	#define gLD2	gDispData[2]	/* 2桁目 */
	#define gLD3	gDispData[1]	/* 3桁目 */
	#define gLD4	gDispData[0]	/* 4桁目 */
	#define gRedLED	gDispData[5]	/* 赤LED */

EXT unsigned char	gBlueLED;		/* 青LED表示データ */

EXT unsigned char	gBlueLEDBuf;	/* 青LED表示データ更新用 */
EXT unsigned char	gRedLEDBuf;		/* 赤LED表示データ更新用 */
EXT unsigned char	gLD1Buf;		/* 7セグメント表示データ更新用 */
EXT unsigned char	gLD2Buf;
EXT unsigned char	gLD3Buf;
EXT unsigned char	gLD4Buf;
EXT unsigned char	gChangeSWSelBuf;	/* 両替スイッチ選択表示データ更新用 */
EXT unsigned char	gSaleSW1SelBuf;		/* 販売スイッチ1選択表示データ更新用 */
EXT unsigned char	gSaleSW1SdoBuf;		/* 販売スイッチ1売り切れ表示データ更新用 */
EXT unsigned char	gSaleSW2SelBuf;		/* 販売スイッチ2選択表示データ更新用 */
EXT unsigned char	gSaleSW2SdoBuf;		/* 販売スイッチ2売り切れ表示データ更新用 */

EXT unsigned char	gKeyInput;		/* キー入力状態 */
EXT unsigned char	gKeyBuf;		/* キー入力前回値 */
EXT unsigned char	gKeyChat;		/* キー入力チャタリングカウント */

EXT TYPE_BYTE _gKey;		/* 有効キー */
	#define gKey		_gKey.BYTE
	#define gfKeySW2	_gKey.BIT.B3		/* SW2スイッチ */
	#define gfKeySW3	_gKey.BIT.B2		/* SW3スイッチ */
	#define gfKeySW4	_gKey.BIT.B1		/* SW4スイッチ */
	#define gfKeySW5	_gKey.BIT.B0		/* SW5スイッチ */

EXT TYPE_BYTE _gKeyFix;	/* 確定キー */
	#define gKeyFix		_gKeyFix.BYTE
	#define gfFKeySW2	_gKeyFix.BIT.B3		/* SW2スイッチ */
	#define gfFKeySW3	_gKeyFix.BIT.B2		/* SW3スイッチ */
	#define gfFKeySW4	_gKeyFix.BIT.B1		/* SW4スイッチ */
	#define gfFKeySW5	_gKeyFix.BIT.B0		/* SW5スイッチ */

EXT TYPE_BYTE _gKeyDisp;	/* 処理済みキー */
	#define gKeyDisp	_gKeyDisp.BYTE
	#define gfDKeySW2	_gKeyDisp.BIT.B3	/* SW2スイッチ */
	#define gfDKeySW3	_gKeyDisp.BIT.B2	/* SW3スイッチ */
	#define gfDKeySW4	_gKeyDisp.BIT.B1	/* SW4スイッチ */
	#define gfDKeySW5	_gKeyDisp.BIT.B0	/* SW5スイッチ */

/*----------*/
/* 入力関連 */
/*----------*/
EXT TYPE_WORD _gInput;	/* ポート入力値 */
	#define gInput			_gInput.WORD
	#define gfALARM			_gInput.BIT.B0	/* 警報ブザー入力 */
	#define gfCHANGE_SW		_gInput.BIT.B1	/* 両替スイッチ入力 */
	#define gfSALE_SW1		_gInput.BIT.B2	/* 販売スイッチ1入力 */
	#define gfSALE_SW2		_gInput.BIT.B3	/* 販売スイッチ2入力 */
	#define gfRETURN_SW		_gInput.BIT.B4	/* 返却スイッチ入力 */
	#define gfCOIN_100		_gInput.BIT.B5	/* 100円入金入力 */
	#define gfCOIN_500		_gInput.BIT.B6	/* 500円入金入力 */
	#define gfCOIN_ERR		_gInput.BIT.B7	/* 硬貨選別機エラー入力 */
	#define gfCOIN_CON		_gInput.BIT.B8	/* 硬貨選別機コネクタ抜け入力 */
	#define gfCOIN_500_FULL	_gInput.BIT.B9	/* 500円硬貨満タンセンサー入力 */
	#define gfHOPPER_NEND	_gInput.BIT.Ba	/* 硬貨払い出し機ニアエンドセンサー入力 */
	#define gfITEM1_ON		_gInput.BIT.Bb	/* 商品送り出し機1在庫検出センサー入力 */
	#define gfITEM2_ON		_gInput.BIT.Bc	/* 商品送り出し機2在庫検出センサー入力 */
	#define gfPRIN_CTS		_gInput.BIT.Bd	/* プリンターCTS入力 */
	#define gfITEM_ERR		_gInput.BIT.Be	/* 商品送り出し機エラー入力 */

EXT unsigned long	gInputBuf;		/* ポート前回値 */
EXT unsigned char	gInputChat[15];	/* ポートチャタリングカウント(_gInputの数) */

/*--------------*/
/* 本体状態関連 */
/*--------------*/
EXT TYPE_WORD _gMainStatus;	/* 処理状態 */
	#define gfMode			_gMainStatus.BIT.B0		/* 動作モード状態 1:メンテナンスモード */
	#define gfSwitch		_gMainStatus.BIT.B1		/* 点滅表示状態 500ms毎に0,1切り替え */
	#define gfReserve		_gMainStatus.BIT.B2		/* エスクロ状態 1:エスクロ中 */
	#define gfSaleCmp		_gMainStatus.BIT.B3		/* 販売動作完了状態 1:販売動作完了後 */
	#define gfChange		_gMainStatus.BIT.B4		/* 両替動作状態 1:両替動作中 */
	#define gfSale			_gMainStatus.BIT.B5		/* 販売動作状態 1:販売動作中 */
	#define gfReturn		_gMainStatus.BIT.B6		/* つり銭返却動作状態 1:つり銭返却動作中 */
	#define gfPulse			_gMainStatus.BIT.B7		/* 外部パルス動作状態 1:外部パルス動作中 */
	#define gfPcCom			_gMainStatus.BIT.B8		/* 外部通信払い出し動作状態 1:外部通信払い出し動作中 */
/* gA01_03<S> */
	#define gfHopperSwitch	_gMainStatus.BIT.B9		/* ホッパー劣化による点滅表示状態 */
/* gA01_03<E> */

EXT TYPE_BYTE _gInputSWStatus;	/* 入力スイッチ状態 */
	#define gfLastChangeSW	_gInputSWStatus.BIT.B0	/* 前回両替スイッチ入力 */
	#define gfLastSaleSW1	_gInputSWStatus.BIT.B1	/* 前回販売スイッチ1入力 */
	#define gfLastSaleSW2	_gInputSWStatus.BIT.B2	/* 前回販売スイッチ2入力 */
	#define gfLastReturnSW	_gInputSWStatus.BIT.B3	/* 前回返却スイッチ入力 */
	#define gfChangeSW		_gInputSWStatus.BIT.B4	/* 両替スイッチ入力確定 */
	#define gfSaleSW1		_gInputSWStatus.BIT.B5	/* 販売スイッチ1入力確定 */
	#define gfSaleSW2		_gInputSWStatus.BIT.B6	/* 販売スイッチ2入力確定 */
	#define gfReturnSW		_gInputSWStatus.BIT.B7	/* 返却スイッチ入力確定 */

EXT TYPE_BYTE _gStandbyInput;	/* ディープソフトウェアスタンバイ状態 */
	#define gfStandbyMode	_gStandbyInput.BIT.B0	/* ディープソフトウェアスタンバイ状態 1:処理中 */
	#define gfStandby		_gStandbyInput.BIT.B1	/* 停電検出信号確定値 0:停電検出 */
	#define gfStandbyBuf	_gStandbyInput.BIT.B2	/* 停電検出信号前回値 */

EXT unsigned char	gStandbyChat;					/* 停電検出信号確定チャタリングカウント */

/*---------*/
/* RTC関連 */
/*---------*/
typedef struct st_clock {
	unsigned char	Second;
	unsigned char	Minits;
	unsigned char	Hour;
	unsigned char	Week;
	unsigned char	Day;
	unsigned char	Month;
	unsigned short	Year;
} ST_CLOCK;
EXT ST_CLOCK gClockNow;		/* 現在時刻 */

EXT unsigned char	gSecondMem;	/* 秒カウンタ記憶値 */
EXT unsigned char	gSecondCnt;	/* 秒チェック回数 */

EXT TYPE_BYTE _gClock;	/* 時計設定状態 */
	#define gfClockSet		_gClock.BIT.B0		/* 時計設定状態 1:変更あり */
	#define gfSubClockWait	_gClock.BIT.B1		/* サブクロック発振安定待機状態 1:待機状態 */

/*------------*/
/* エラー関連 */
/*------------*/
EXT TYPE_WORD _gErrStatus;	/* エラー状態 */
	#define gErrStatus		_gErrStatus.WORD
	#define gfEepromTrbl	_gErrStatus.BIT.B0		/* 設定エラー */
	#define gfRtcTrbl		_gErrStatus.BIT.B1		/* 時計エラー */
	#define gfDoorOpen		_gErrStatus.BIT.B2		/* 扉こじ開け */
	#define gfBillCon		_gErrStatus.BIT.B3		/* 紙幣識別機コネクタ抜け */
	#define gfCoinCon		_gErrStatus.BIT.B4		/* 硬貨選別機コネクタ抜け */
	#define gfBillFull		_gErrStatus.BIT.B5		/* 紙幣満タン */
	#define gfBillTrbl		_gErrStatus.BIT.B6		/* 紙幣識別機エラー */
	#define gf500Full		_gErrStatus.BIT.B7		/* 500円硬貨満タン */
	#define gfCoinTrbl		_gErrStatus.BIT.B8		/* 硬貨選別機エラー */
	#define gf100Emp		_gErrStatus.BIT.B9		/* 100円硬貨切れ */
	#define gfHopperTrbl	_gErrStatus.BIT.Ba		/* 硬貨払い出し機エラー */
	#define gfItemEmp		_gErrStatus.BIT.Bb		/* 商品売り切れ */
	#define gfItemTrbl		_gErrStatus.BIT.Bc		/* 商品送り出し機エラー */

	#define cERR_BILL		0x0068	/* 紙幣識別機関連エラーマスク値 */
	#define cERR_COIN		0x0190	/* 硬貨選別機関連エラーマスク値 */
	#define cERR_COIN2		0x0110	/* 硬貨選別機関連エラー(500円硬貨満タン以外)マスク値 */	/* A200_02 */
	#define cERR_HOPPER		0x0600	/* 硬貨払い出し機関連エラーマスク値 */
	#define cERR_ITEM		0x1800	/* 商品送り出し機関連エラーマスク値 */
	#define cERR_ANOTER		0x0007	/* その他エラーマスク値 */

EXT unsigned char gError;		/* エラー番号 */
	#define cERR_IDLE			0x00	/* エラーなし */
	#define cERR_EEPROM_TRBL	0x01	/* 設定エラー */
	#define cERR_RTC_TRBL		0x02	/* 時計エラー */
	#define cERR_DOOR_OPEN		0x03	/* 扉こじ開け */
	#define cERR_BILL_CON		0x04	/* 紙幣識別機コネクタ抜け */
	#define cERR_COIN_CON		0x05	/* 硬貨選別機コネクタ抜け */
	#define cERR_BILL_FULL		0x06	/* 紙幣満タン */
	#define cERR_BILL_TRBL		0x07	/* 紙幣識別機エラー */
	#define cERR_500_FULL		0x08	/* 500円硬貨満タン */
	#define cERR_COIN_TRBL		0x09	/* 硬貨選別機エラー */
	#define cERR_100_EMP		0x10	/* 100円硬貨切れ */
	#define cERR_HOPPER_TRBL	0x11	/* 硬貨払い出し機エラー */
	#define cERR_ITEM_EMP		0x12	/* 商品売り切れ */
	#define cERR_ITEM_TRBL		0x13	/* 商品送り出し機エラー */

/* A200_02<S> */
EXT unsigned short	gErrStatusMem;	/* エラー状態記憶値 */
EXT unsigned char	gErrorMem;		/* エラー番号記憶値 */
EXT unsigned char	gAllMnyInh;		/* 全金種禁止 */
/* A200_02<E> */
EXT unsigned char	gActSts;		/* 動作中判断 1:動作中 */	/* A200_05 */

/*------------*/
/* モード関連 */
/*------------*/
EXT unsigned char gMode;	/* モード番号 */
	enum cMD_MENTE
	{
		cMD_CLOCK_SET = 0,	/* 時計設定 */
		cMD_UNITNO_SET,		/* 機械№設定 */
		cMD_ITEMPRC_SET,	/* 販売金額設定 */
		cMD_ITEMCNT_SET,	/* 販売個数設定 */
		cMD_MONEYRTN_SET,	/* 残金返却設定 */
		cMD_MONEY_TEST,		/* 入金テスト */
		cMD_COINOUT_TEST,	/* 硬貨払い出しテスト */
		cMD_ITEMOUT_TEST,	/* 商品送り出しテスト */
		cMD_CHANGE_CHK,		/* 両替回数 */
		cMD_SALE_CHK,		/* 販売回数 */
		cMD_ITEMOUT_CHK,	/* 販売個数 */
		cMD_RETURN_CHK,		/* つり銭返却回数 */
		cMD_MONEY_CHK,		/* 入金枚数 */
		cMD_COINOUT_CHK,	/* 硬貨払い出し枚数 */
		cMD_PULSE_CHK,		/* 外部パルス入力回数 */
		cMD_ERR_DISP_SET,	/* エラー表示設定 */	/* A200_02 */
		cMD_COIN_COL,		/* 硬貨回収 */	/* A200_03 */
		cMD_SALE_OUT,		/* 売上払い出し */	/* A200_04 */
		cMD_PRIN_SET,		/* プリンター設定 */	/* A202_02 */
/* gA01_03<S> */
		cMD_HOPPER_MENT,	/* ホッパーメンテナンス */
		cMD_HOPPER_CHK,		/* ホッパー動作回数 */
/* gA01_03<E> */
		
		cMD_LED_TEST,		/* LEDテスト */
		cMD_SW_TEST,		/* スイッチテスト */
		cMD_PRIN_TEST,		/* プリンター通信テスト */
		cMD_PC_TEST,		/* 外部通信テスト */
		cMD_EEPROM_TEST		/* EEPROMテスト */
	};

EXT unsigned char	gModeStep;			/* 各モード制御ステップ */
EXT unsigned char	gModeSubStep;		/* 各モード制御サブステップ */

EXT unsigned short	gsDataWork;			/* short型データワーク */
EXT unsigned char	gDataWork[4];		/* データワーク */

EXT unsigned char	gMoneyIn;			/* 入金金額(上2桁) */
EXT unsigned short	gMoneyDisp;			/* 入金金額,払い出し枚数表示 */
EXT unsigned char	gMoneyMax;			/* 入金上限金額(上2桁) */
	#define cMONEY_MAX		70			/* 入金上限値 */

EXT unsigned char	gBill;				/* 計算用1000円入金枚数 */
EXT unsigned char	gCoin5;				/* 計算用500円入金枚数 */
EXT unsigned char	gCoin1;				/* 計算用100円入金枚数 */

/*--------------------*/
/* 硬貨払い出し機関連 */
/*--------------------*/
EXT void (* gHopperCtrl)( void );	/* 硬貨払い出し機制御ポインタ */
EXT unsigned short	gCoinOut;		/* 払い出し枚数 */
EXT unsigned short	gCoinOutRam;	/* 実払い出し枚数 */
EXT unsigned char	gCoinOutRetry;	/* 払い出しリトライ回数 */
EXT unsigned char	gCoinNendRetry;	/* ニアエンドリトライ回数 */

EXT unsigned short	gSaleOutMem;	/* 売上払い出し枚数記憶値 */	/* A200_04 */

EXT TYPE_BYTE _gHopperStatus;	/* 硬貨払い出し機状態 */
	#define gfCoinCol		_gHopperStatus.BIT.B0	/* 硬貨回収状態 1:硬貨回収 */
	#define gfCoinStop		_gHopperStatus.BIT.B1	/* 硬貨払い出し停止要求 */

/* gA01_02<S> */
EXT TYPE_BYTE _gHopperMente;						/* ホッパー劣化状態 */
	#define gHopperMente	_gHopperMente.BYTE
	#define gfHopperHPL1	_gHopperMente.BIT.B0	/* ホッパー劣化 HPL1 */
	#define gfHopperHPL2	_gHopperMente.BIT.B1	/* ホッパー劣化 HPL2 */
	#define gfHopperHPL3	_gHopperMente.BIT.B2	/* ホッパー劣化 HPL3 */
	#define cHOPPER_HPL0	0x00					/* ホッパー劣化 HPL0 */
	#define cHOPPER_HPL1	0x01					/* ホッパー劣化 HPL1 */
	#define cHOPPER_HPL2	0x02					/* ホッパー劣化 HPL2 */
	#define cHOPPER_HPL3	0x04					/* ホッパー劣化 HPL3 */

EXT unsigned char	gHopperSwitchCnt;		/* 青LED 点滅タイマカウンタ */
EXT unsigned char	gHopperSwitchCntMax;	/* 青LED 点滅タイマ周期 */
	#define cTM_LED_HPL2	12				/* 点滅周期 6s/0.5s=12 */
	#define cTM_LED_HPL3	6				/* 点滅周期 3s/0.5s=6 */
/* gA01_02<E> */

/*----------------*/
/* 硬貨選別機関連 */
/*----------------*/
EXT TYPE_BYTE _gCoinStatus;	/* 硬貨選別機状態 */
	#define gfLastCoin100In	_gCoinStatus.BIT.B0		/* 前回100円入金確認 */
	#define gfLastCoin500In	_gCoinStatus.BIT.B1		/* 前回500円入金確認 */
	#define gfCoin100InMem	_gCoinStatus.BIT.B2		/* 100円入金記憶値 */
	#define gfCoin500InMem	_gCoinStatus.BIT.B3		/* 500円入金記憶値 */
	#define gfCoin100In		_gCoinStatus.BIT.B4		/* 100円入金確定 */
	#define gfCoin500In		_gCoinStatus.BIT.B5		/* 500円入金確定 */

/*----------------*/
/* 紙幣識別機関連 */
/*----------------*/
typedef struct st_billcom {
	unsigned char RX_size;			/* 受信データサイズ */
	unsigned char Timer;			/* タイマー */
	unsigned char TX_size;			/* 送信データサイズ */
	unsigned char Cmd_TX_ptr;		/* コマンド送信データ位置 */
	unsigned char TX_ptr;			/* 送信データ位置 */
	unsigned char Error;			/* エラー */
	unsigned char CommState;		/* 通信状態 */
	unsigned char RX_buf[75];		/* 受信バッファ */
	unsigned char AckState;			/* ACK状態 */
	unsigned char Cmd_TX_buf[2];	/* コマンド送信バッファ */
	unsigned char Data_TX_buf[53];	/* データ送信バッファ */
	unsigned char RetryCnt;			/* リトライ回数 */
	unsigned char TX_idle;			/* 送信中(停電検知用) */
} ST_BILLCOM;
	#define cTM_BILLCOM_TIME	10	/* 通信時間 20ms/2ms=10 */

EXT ST_BILLCOM		gBillCom;				/* 紙幣識別機通信データ */
EXT unsigned char	gBILLCOM_RX_BUF[75];	/* 受信データ保存値 */
EXT unsigned char	gBILLCOM_RX_SIZE;		/* 受信データサイズ保存値 */

EXT unsigned char	gBillInCnt;			/* 紙幣投入枚数 */
EXT unsigned char	gBillInCntMem;		/* 紙幣投入枚数記憶 */

EXT unsigned char	gMoneyCommState;	/* 通信処理状態 */
EXT unsigned char	gBillState1;		/* 紙幣識別機状態データ1(紙幣識別機通信仕様参照) */
EXT unsigned char	gBillState2;		/* 紙幣識別機状態データ2(紙幣識別機通信仕様参照) */
EXT unsigned char	gBillErrState;		/* 紙幣識別機異常データ(紙幣識別機通信仕様参照) */

EXT	unsigned char	gBillState1Mem;		/* ビルバリ状態データ1記憶 */

EXT unsigned char	gBillDispState;		/* 紙幣識別機処理状態 */
EXT unsigned char	gBillDispSeq;		/* 紙幣識別機処理シーケンス */

EXT TYPE_BYTE _gBillReq;	/* 紙幣識別機状態要求 */
	#define gBillReq		_gBillReq.BYTE
	#define gfBillInReq1	_gBillReq.BIT.B0	/* 紙幣取り込み要求 */
	#define gfBillInReq2	_gBillReq.BIT.B1	/* 紙幣取り込み要求(後続あり) */
	#define gfBillOutReq	_gBillReq.BIT.B2	/* 紙幣排出要求 */
	#define gfBillInhOnReq	_gBillReq.BIT.B3	/* 入金制御要求(許可) */
	#define gfBillInhOffReq	_gBillReq.BIT.B4	/* 入金制御要求(禁止) */
	#define gfBillCtrlReq	_gBillReq.BIT.B5	/* 紙幣識別機制御データ送信要求 */
	#define gfBillRepayReq	_gBillReq.BIT.B6	/* 紙幣識別機払出金データ送信要求 */

EXT TYPE_BYTE _gBillCtrlData;	/* 紙幣識別機動作要求(紙幣識別機通信仕様参照) */
	#define gBillCtrlData	_gBillCtrlData.BYTE
	#define gfBillReceive	_gBillCtrlData.BIT.B0	/* 紙幣受入命令 1:受入可 */
	#define gfBillClear		_gBillCtrlData.BIT.B1	/* 挿入金クリア命令 1:クリア */
	#define gfBill2Receive	_gBillCtrlData.BIT.B4	/* 2000円札受入命令 1:受入可 */
	#define gfBill1Receive	_gBillCtrlData.BIT.B5	/* 1000円札受入命令 1:受入可 */

EXT TYPE_BYTE _gMoneyInh;	/* 入金状態 */
	#define gfBill1000In	_gMoneyInh.BIT.B0	/* 1000円入金状態 1:1000円入金 */
	#define gfBillInh		_gMoneyInh.BIT.B1	/* 紙幣入金許可状態 1:紙幣入金許可 */
	#define gfBillInhMem	_gMoneyInh.BIT.B2	/* 紙幣特別入金制御ステータス記憶 */

EXT TYPE_BYTE _gMoneyStatus;	/* 紙幣識別機状態 */
	#define gfBillRx		_gMoneyStatus.BIT.B0	/* 紙幣識別機データ受信 */
	#define gfBillAllRx		_gMoneyStatus.BIT.B1	/* 紙幣識別機データ全受信要求 */
	#define gfBillNak		_gMoneyStatus.BIT.B2	/* 紙幣識別機NAK検出 */
	#define gfBillNakErr	_gMoneyStatus.BIT.B3	/* 紙幣識別機NAK異常 */
	#define gfTXWait		_gMoneyStatus.BIT.B4	/* 紙幣識別機通信データ送信待ち状態 */
	#define gfBillWait		_gMoneyStatus.BIT.B5	/* 紙幣識別機受信待機 */
	#define gfBillInit		_gMoneyStatus.BIT.B6	/* 紙幣識別機初期状態 1:初期化済み */

/*----------------*/
/* プリンター関連 */
/*----------------*/
EXT void (* gPrinterCtrl)( void );	/* プリンター制御ポインタ */
EXT unsigned char	gLno;			/* 印刷ブロック番号 */
EXT unsigned short	gPrinPos;		/* 印刷位置 */

typedef struct st_princom {
	unsigned short	Timer;			/* タイマー */
	unsigned short	TX_size;		/* 送信データ長 */
	unsigned short	TX_ptr;			/* 送信データ位置 */
	unsigned short	Error;			/* エラー */
	unsigned char	RX_buf;			/* 受信バッファ */
	unsigned char	TX_buf[256];	/* 送信バッファ */
} ST_PRINCOM;
	#define cTM_PRINCOM_TIME	300	/* 通信タイムアウト時間 3s/10ms=300 */

EXT ST_PRINCOM		gPrinCom;		/* プリンター通信データ */

EXT TYPE_BYTE _gPrinterCom;			/* プリンター通信状態(プリンター通信テスト用) */
	#define gfRxEnd		_gPrinterCom.BIT.B0		/* 受信完了 */

/*--------------*/
/* 外部通信関連 */
/*--------------*/
typedef struct st_pccom {
	unsigned short	RX_size;		/* 受信データ長 */
	unsigned char	Timer;			/* 通信タイマー(外部通信テスト用) */
	unsigned char	RX_Timer;		/* 受信タイマー */
	unsigned short	TX_size;		/* 送信データ長 */
	unsigned short	TX_ptr;			/* 送信データ位置 */
	unsigned short	Error;			/* エラー */
	unsigned char	RX_buf[8];		/* 受信バッファ */
	unsigned char	TX_buf[32];		/* 送信バッファ */
} ST_PCCOM;
	#define cTM_PCCOM_TIME		100	/* 通信タイムアウト時間(外部通信テスト用) 1s/10ms=100 */
	#define cTM_PCCOM_RX_TIME	30	/* 通信受信タイムアウト時間 300ms/10ms=30 */

EXT ST_PCCOM		gPcCom;			/* 外部通信データ */

EXT TYPE_BYTE _gPcCom;				/* 外部通信状態 */
	#define gfPcRxEnd	_gPcCom.BIT.B0	/* 受信完了(外部通信テスト用) */
	#define gfPcComIdle	_gPcCom.BIT.B1	/* 通信待機状態 */

EXT unsigned char	gPCCOM_RX_SIZE;		/* 受信データサイズ保存値 */
EXT unsigned char	gPCCOM_RX_BUF[8];	/* 受信データ保存値 */
EXT unsigned char	gPcComCmdType;		/* 外部通信コマンド種別 */

/*----------------*/
/* 外部パルス関連 */
/*----------------*/
EXT unsigned short	gPulseOut;		/* 外部パルス払い出し枚数 */

/*--------------------*/
/* 商品送り出し機関連 */
/*--------------------*/
EXT void (* gItemCtrl)( void );		/* 商品送り出し機制御ポインタ */
EXT unsigned char	gItemOut;		/* 商品送り出し個数 */
EXT unsigned char	gItemOnMem;		/* 商品在庫検出センサー保存値 */
EXT unsigned char	gItemErrNo;		/* 商品送り出し機エラー処理番号 */

/*----------------*/
/* カウンター関連 */
/*----------------*/
EXT unsigned short	gChangeKikanCounter;		/* 両替期間回数 */
EXT unsigned short	gSale1KikanCounter;			/* 商品1販売期間回数 */
EXT unsigned short	gSale2KikanCounter;			/* 商品2販売期間回数 */
EXT unsigned short	gItem1OutKikanCounter;		/* 商品1販売期間個数 */
EXT unsigned short	gItem2OutKikanCounter;		/* 商品2販売期間個数 */
EXT unsigned short	gReturnKikanCounter;		/* つり銭返却期間回数 */
EXT unsigned short	gCoin100KikanCounter;		/* 100円入金期間枚数 */
EXT unsigned short	gCoin500KikanCounter;		/* 500円入金期間枚数 */
EXT unsigned short	gBill1000KikanCounter;		/* 1000円入金期間枚数 */
EXT unsigned short	gCoin100OutKikanCounter;	/* 100円払い出し期間枚数 */
EXT unsigned short	gPulseKikanCounter;			/* 外部パルス期間回数 */

/*------------*/
/* EEPROM関連 */
/*------------*/
EXT unsigned char	gEepromTxBuf[32];		/* EEPROM送信データ */
EXT unsigned char	gEepromRxBuf[32];		/* EEPROM受信データ */
EXT unsigned char	gEepromTxPtr;			/* EEPROM送信位置 */
EXT unsigned char	gEepromRxPtr;			/* EEPROM受信位置 */
EXT unsigned char	gEepromSize;			/* EEPROM送信バイト数 */
EXT unsigned char	gEepromReadSize;		/* EEPROM受信データバイト数 */
EXT unsigned char	*gEepromReadPtr;		/* EEPROM格納ポインタ */
EXT unsigned char	gEepromDataWork[32];	/* EEPROMワークデータ */
EXT unsigned char	gEepromRamSum;			/* EEPROMサム値 */

EXT unsigned char	gEepromRetry;			/* EEPROM書き込みリトライ回数 */
EXT unsigned short	gEepromChkAdd;			/* EEPROM書き込み確認アドレス */
EXT unsigned char	gEepromChkCnt;			/* EEPROM書き込み確認数 */
EXT unsigned char	gEepromChkDat[32];		/* EEPROM書き込み確認データ */

EXT unsigned char	gEepromTestCnt;			/* EEPROMテスト用カウント */
EXT unsigned short	gEepromTestAdd;			/* EEPROMテスト用アドレス */
EXT unsigned char	gEepromTestData[16];	/* EEPROMテスト用データ */

EXT unsigned char	gEepromTotalPtr[12];	/* トータルカウンタ書き込み位置(トータルカウンタ数+1) */

EXT TYPE_BYTE _gEepromStatus;	/* EEPROM状態 */
	#define gfEepromDummy	_gEepromStatus.BIT.B0	/* 空読み完了 */
	#define gfEepromTx		_gEepromStatus.BIT.B1	/* 送信完了 */
	#define gfEepromSP		_gEepromStatus.BIT.B2	/* ストップコンディション完了 */

EXT void (* gEepromCtrl)( void );			/* EEPROM制御ポインタ */
EXT unsigned char	gEepromReqNo;			/* EEPROM書き込み要求番号 */
	enum cEEPROM_NO
	{
		cNO_IDLE = 0,		/* なし */
		cNO_CHANGE,			/* 両替回数 */
		cNO_SALE1,			/* 商品1販売回数 */
		cNO_SALE2,			/* 商品2販売回数 */
		cNO_ITEM1OUT,		/* 商品1販売個数 */
		cNO_ITEM2OUT,		/* 商品2販売個数 */
		cNO_RETURN,			/* つり銭返却回数 */
		cNO_100IN,			/* 100円入金枚数 */
		cNO_500IN,			/* 500円入金枚数 */
		cNO_1000IN,			/* 1000円入金枚数 */
		cNO_100OUT,			/* 100円払い出し枚数 */
		cNO_PULSE,			/* 外部パルス回数 */
		cNO_CL,				/* 出荷状態 */
		cNO_UNO,			/* 機械№ */
		cNO_PRICE1,			/* 商品1販売金額 */
		cNO_PRICE2,			/* 商品2販売金額 */
		cNO_COUNT1,			/* 商品1販売個数 */
		cNO_COUNT2,			/* 商品2販売個数 */
		cNO_MONEYRTN,		/* 残金返却 */
		cNO_ERRDISP,		/* エラー表示 */	/* A200_02 */
		cNO_SALEOUT,		/* 売上払い出し枚数 */	/* A200_04 */
		cNO_UPCHANGE,		/* 更新時両替回数 */
		cNO_UPSALE1,		/* 更新時商品1販売回数 */
		cNO_UPSALE2,		/* 更新時商品2販売回数 */
		cNO_UPITEM1OUT,		/* 更新時商品1販売個数 */
		cNO_UPITEM2OUT,		/* 更新時商品2販売個数 */
		cNO_UPRETURN,		/* 更新時つり銭返却回数 */
		cNO_UP100IN,		/* 更新時100円入金枚数 */
		cNO_UP500IN,		/* 更新時500円入金枚数 */
		cNO_UP1000IN,		/* 更新時1000円入金枚数 */
		cNO_UP100OUT,		/* 更新時100円払い出し枚数 */
		cNO_UPPULSE,		/* 更新時外部パルス回数 */
		cNO_UPCLOCK,		/* 更新時刻 */
		cNO_EROMTEST,		/* EEPROMテスト */
		cNO_EROMCL,			/* EEPROMクリア */		/* A202_02 */
		cNO_PRINMODE,		/* プリンタモード */	/* A202_02 */
/* gA01_03<S> */
		cNO_HOPPERMENT,		/* ホッパー劣化状態 */
		cNO_HOPPERCNT		/* ホッパー動作回数 */
/* gA01_03<E> */
	};

/* A200_02,A200_04<S> */
#if 0
EXT TYPE_DWORD _gEepromWriteReq;	/* EEPROM書き込み要求 */
	#define gEepromWriteReq	_gEepromWriteReq.DWORD
	#define gfErmChange		_gEepromWriteReq.DBIT[0].B0		/* 両替トータル回数 */
	#define gfErmSale1		_gEepromWriteReq.DBIT[0].B1		/* 商品1販売トータル回数 */
	#define gfErmSale2		_gEepromWriteReq.DBIT[0].B2		/* 商品2販売トータル回数 */
	#define gfErmItem1Out	_gEepromWriteReq.DBIT[0].B3		/* 商品1販売トータル個数 */
	#define gfErmItem2Out	_gEepromWriteReq.DBIT[0].B4		/* 商品2販売トータル個数 */
	#define gfErmReturn		_gEepromWriteReq.DBIT[0].B5		/* つり銭返却トータル回数 */
	#define gfErm100In		_gEepromWriteReq.DBIT[0].B6		/* 100円入金トータル枚数 */
	#define gfErm500In		_gEepromWriteReq.DBIT[0].B7		/* 500円入金トータル枚数 */
	#define gfErm1000In		_gEepromWriteReq.DBIT[0].B8		/* 1000円入金トータル枚数 */
	#define gfErm100Out		_gEepromWriteReq.DBIT[0].B9		/* 100円払い出しトータル枚数 */
	#define gfErmPulse		_gEepromWriteReq.DBIT[0].Ba		/* 外部パルストータル回数 */
	#define gfErmCl			_gEepromWriteReq.DBIT[0].Bb		/* 出荷状態 */
	#define gfErmUno		_gEepromWriteReq.DBIT[0].Bc		/* 機械№ */
	#define gfErmPrice1		_gEepromWriteReq.DBIT[0].Bd		/* 商品1販売金額 */
	#define gfErmPrice2		_gEepromWriteReq.DBIT[0].Be		/* 商品2販売金額 */
	#define gfErmCount1		_gEepromWriteReq.DBIT[0].Bf		/* 商品1販売個数 */
	
	#define gfErmCount2		_gEepromWriteReq.DBIT[1].B0		/* 商品2販売個数 */
	#define gfErmMoneyRtn	_gEepromWriteReq.DBIT[1].B1		/* 残金返却 */
	#define gfErmUpChange	_gEepromWriteReq.DBIT[1].B2		/* 更新時両替回数 */
	#define gfErmUpSale1	_gEepromWriteReq.DBIT[1].B3		/* 更新時商品1販売回数 */
	#define gfErmUpSale2	_gEepromWriteReq.DBIT[1].B4		/* 更新時商品2販売回数 */
	#define gfErmUpItem1Out	_gEepromWriteReq.DBIT[1].B5		/* 更新時商品1販売個数 */
	#define gfErmUpItem2Out	_gEepromWriteReq.DBIT[1].B6		/* 更新時商品2販売個数 */
	#define gfErmUpReturn	_gEepromWriteReq.DBIT[1].B7		/* 更新時つり銭返却回数 */
	#define gfErmUp100In	_gEepromWriteReq.DBIT[1].B8		/* 更新時100円入金枚数 */
	#define gfErmUp500In	_gEepromWriteReq.DBIT[1].B9		/* 更新時500円入金枚数 */
	#define gfErmUp1000In	_gEepromWriteReq.DBIT[1].Ba		/* 更新時1000円入金枚数 */
	#define gfErmUp100Out	_gEepromWriteReq.DBIT[1].Bb		/* 更新時100円払い出し枚数 */
	#define gfErmUpPulse	_gEepromWriteReq.DBIT[1].Bc		/* 更新時外部パルス回数 */
	#define gfErmUpClock	_gEepromWriteReq.DBIT[1].Bd		/* 更新時刻 */
	#define gfErmTest		_gEepromWriteReq.DBIT[1].Be		/* EEPROMテスト */
	#define gfErmAllCl		_gEepromWriteReq.DBIT[1].Bf		/* EEPROMクリア */
#endif

EXT TYPE_DWORD _gEepromWriteReq;	/* EEPROM書き込み要求 */
	#define gEepromWriteReq	_gEepromWriteReq.DWORD
	#define gfErmChange		_gEepromWriteReq.DBIT[0].B0		/* 両替トータル回数 */
	#define gfErmSale1		_gEepromWriteReq.DBIT[0].B1		/* 商品1販売トータル回数 */
	#define gfErmSale2		_gEepromWriteReq.DBIT[0].B2		/* 商品2販売トータル回数 */
	#define gfErmItem1Out	_gEepromWriteReq.DBIT[0].B3		/* 商品1販売トータル個数 */
	#define gfErmItem2Out	_gEepromWriteReq.DBIT[0].B4		/* 商品2販売トータル個数 */
	#define gfErmReturn		_gEepromWriteReq.DBIT[0].B5		/* つり銭返却トータル回数 */
	#define gfErm100In		_gEepromWriteReq.DBIT[0].B6		/* 100円入金トータル枚数 */
	#define gfErm500In		_gEepromWriteReq.DBIT[0].B7		/* 500円入金トータル枚数 */
	#define gfErm1000In		_gEepromWriteReq.DBIT[0].B8		/* 1000円入金トータル枚数 */
	#define gfErm100Out		_gEepromWriteReq.DBIT[0].B9		/* 100円払い出しトータル枚数 */
	#define gfErmPulse		_gEepromWriteReq.DBIT[0].Ba		/* 外部パルストータル回数 */
	#define gfErmCl			_gEepromWriteReq.DBIT[0].Bb		/* 出荷状態 */
	#define gfErmUno		_gEepromWriteReq.DBIT[0].Bc		/* 機械№ */
	#define gfErmPrice1		_gEepromWriteReq.DBIT[0].Bd		/* 商品1販売金額 */
	#define gfErmPrice2		_gEepromWriteReq.DBIT[0].Be		/* 商品2販売金額 */
	#define gfErmCount1		_gEepromWriteReq.DBIT[0].Bf		/* 商品1販売個数 */
	
	#define gfErmCount2		_gEepromWriteReq.DBIT[1].B0		/* 商品2販売個数 */
	#define gfErmMoneyRtn	_gEepromWriteReq.DBIT[1].B1		/* 残金返却 */
	#define gfErmErrDisp	_gEepromWriteReq.DBIT[1].B2		/* エラー表示 */
	#define gfErmSaleOut	_gEepromWriteReq.DBIT[1].B3		/* 売上払い出し枚数 */
	#define gfErmUpChange	_gEepromWriteReq.DBIT[1].B4		/* 更新時両替回数 */
	#define gfErmUpSale1	_gEepromWriteReq.DBIT[1].B5		/* 更新時商品1販売回数 */
	#define gfErmUpSale2	_gEepromWriteReq.DBIT[1].B6		/* 更新時商品2販売回数 */
	#define gfErmUpItem1Out	_gEepromWriteReq.DBIT[1].B7		/* 更新時商品1販売個数 */
	#define gfErmUpItem2Out	_gEepromWriteReq.DBIT[1].B8		/* 更新時商品2販売個数 */
	#define gfErmUpReturn	_gEepromWriteReq.DBIT[1].B9		/* 更新時つり銭返却回数 */
	#define gfErmUp100In	_gEepromWriteReq.DBIT[1].Ba		/* 更新時100円入金枚数 */
	#define gfErmUp500In	_gEepromWriteReq.DBIT[1].Bb		/* 更新時500円入金枚数 */
	#define gfErmUp1000In	_gEepromWriteReq.DBIT[1].Bc		/* 更新時1000円入金枚数 */
	#define gfErmUp100Out	_gEepromWriteReq.DBIT[1].Bd		/* 更新時100円払い出し枚数 */
	#define gfErmUpPulse	_gEepromWriteReq.DBIT[1].Be		/* 更新時外部パルス回数 */
	#define gfErmUpClock	_gEepromWriteReq.DBIT[1].Bf		/* 更新時刻 */

EXT TYPE_DWORD _gEepromWriteReq2;	/* EEPROM書き込み要求2 */
	#define gEepromWriteReq2	_gEepromWriteReq2.DWORD
	#define gfErmTest		_gEepromWriteReq2.DBIT[0].B0	/* EEPROMテスト */
	#define gfErmAllCl		_gEepromWriteReq2.DBIT[0].B1	/* EEPROMクリア */
	#define gfErmPrinMode	_gEepromWriteReq2.DBIT[0].B2	/* プリンタモード */	/* A202_02 */
/* A200_02,A200_04<E> */
/* gA01_03<S> */
	#define gfErmHopperMent	_gEepromWriteReq2.DBIT[0].B3	/* ホッパー劣化状態 */
	#define gfErmHopperCnt	_gEepromWriteReq2.DBIT[0].B4	/* ホッパー動作回数 */
/* gA01_03<E> */

/*-----------------*/
/* EEPROMデータRAM */
/*-----------------*/
EXT unsigned short	gChangeCounter;			/* 両替トータル回数 */
EXT unsigned short	gSale1Counter;			/* 商品1販売トータル回数 */
EXT unsigned short	gSale2Counter;			/* 商品2販売トータル回数 */
EXT unsigned short	gItem1OutCounter;		/* 商品1販売トータル個数 */
EXT unsigned short	gItem2OutCounter;		/* 商品2販売トータル個数 */
EXT unsigned short	gReturnCounter;			/* つり銭返却トータル回数 */
EXT unsigned short	gCoin100Counter;		/* 100円入金トータル枚数 */
EXT unsigned short	gCoin500Counter;		/* 500円入金トータル枚数 */
EXT unsigned short	gBill1000Counter;		/* 1000円入金トータル枚数 */
EXT unsigned short	gCoin100OutCounter;		/* 100円払い出しトータル枚数 */
EXT unsigned short	gPulseCounter;			/* 外部パルストータル回数 */

EXT unsigned char	gSetClear;				/* 出荷状態 0:出荷状態 */
EXT unsigned char	gUnitNo;				/* 機械№ */
EXT unsigned char	gPrice1;				/* 商品1販売金額(上2桁) */
EXT unsigned char	gPrice2;				/* 商品2販売金額(上2桁) */
EXT unsigned char	gCount1;				/* 商品1販売個数 */
EXT unsigned char	gCount2;				/* 商品2販売個数 */
EXT unsigned char	gMoneyRtn;				/* 残金返却 0:販売時返却なし */
EXT unsigned char	gErrDisp;				/* エラー表示 1:エラー発生時動作停止 */	/* A200_02 */
EXT unsigned short	gSaleOut;				/* 売上払い出し枚数 */	/* A200_04 */
EXT unsigned char	gPrinterMode;			/* プリンタモード */	/* A202_02 */
	#define	cPM_PRN1		0				/* DPU-S245 */			/* A202_02 */
	#define	cPM_PRN3		1				/* PRINTY3 */			/* A202_02 */
	#define	cPM_PRN4		2				/* PRINTY3(低速) */		/* A202_02 */

EXT unsigned short	gChangePrevCounter;		/* 更新時両替回数 */
EXT unsigned short	gSale1PrevCounter;		/* 更新時商品1販売回数 */
EXT unsigned short	gSale2PrevCounter;		/* 更新時商品2販売回数 */
EXT unsigned short	gItem1OutPrevCounter;	/* 更新時商品1販売個数 */
EXT unsigned short	gItem2OutPrevCounter;	/* 更新時商品2販売個数 */
EXT unsigned short	gReturnPrevCounter;		/* 更新時つり銭返却回数 */
EXT unsigned short	gCoin100PrevCounter;	/* 更新時100円入金枚数 */
EXT unsigned short	gCoin500PrevCounter;	/* 更新時500円入金枚数 */
EXT unsigned short	gBill1000PrevCounter;	/* 更新時1000円入金枚数 */
EXT unsigned short	gCoin100OutPrevCounter;	/* 更新時100円払い出し枚数 */
EXT unsigned short	gPulsePrevCounter;		/* 更新時外部パルス回数 */
EXT ST_CLOCK		gClockUpdate;			/* 更新時刻 */

/* gA01_03<S> */
EXT unsigned long	gHopperCounter;			/* ホッパー動作回数 */
/* gA01_03<E> */
