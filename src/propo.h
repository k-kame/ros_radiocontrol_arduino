/**
 * @file propo.h
 * @brief ラジコン用無線送受信機ライブラリ
 * @author K. Kameyama
 * @date 2021.11
 */

// 1st ピン／チャンネル数（連番を前提とする）
const int CH1=2;                      // 1st input pin of Arduino
const int NUM_INPIN=8;                // 入力ch数

// 受信側定数／変数
const int SIG_LOW  = 1024;            // map 関数による最小出力値（実測）
const int SIG_HIGH = 1857;            // 最大出力地
const int MAP_LOW  = 0;               // マップ最小値
const int MAP_HIGH = 6;               // マップ最大値（0-6 なら上側3，下側3段階）

// マップ値配列
// int duration[NUM_INPIN];          
extern int duration[];          

void propo_sig_get(int (&duration)[NUM_INPIN]);
void propo_init(void);

// 設定値確認用用関数
void propo_outputraw(int i);
void propo_measure(void);