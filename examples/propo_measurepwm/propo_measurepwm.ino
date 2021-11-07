// プロポ信号のPWMを計測してpropo.hのSIG_LOWとSIG_HIGHを調整するプログラム
// （※ ROS関係ありません）
// (2021 K. Kameyama)
//==================================================
#include "propo.h"

// // protptype 
// void propo_measure(void);
// void propo_outputraw(int i);

// // 処理周期
// unsigned long time_past    = 0;
// unsigned long time_present = 0;
// const int     INTERVAL     = 100;
// 接続状態
int ch1 = 1;        // 1st input pin of Arduino
int num_input = 8;  // 入力ch数
// int duration[NUM_INPIN]; // マップ値配列

// Generate Object
PROPO t14gs(ch1, num_input);

void setup() {
  // time_past = millis();
}

void loop() {
  // 信号を読んで MAP_LOWからMAP_HIGHの間にマップ
  t14gs.propo_sig_get();

  // // 信号をシリアル出力（注：Futaba T14GS のレバーとチャンネル関係で書いてる）
  // if(millis() > time_past + INTERVAL){
  //   propo_measure(); 
  // }
}

//==================================================
// local functions
//==================================================
// /**
//  * @fn void propo_measure(void)
//  * @brief プロポ出力値確認／定数調整用関数
//  * この関数を使って MAP_LAW と MAP_HIGH を調整する
//  * @param なし
//  * @return なし
//  * @sa propo_outputraw()
//  */
// void propo_measure(void){
//     propo_outputraw(2); // 右レバー上下（Futaba T14GS では）
//     propo_outputraw(3); // 左レバー左右
//     propo_outputraw(1); // 左レバー上下
// }

// /**
//  * @fn void propo_outputraw(int i)
//  * @brief プロポ信号をシリアルモニタに出力（生値，変換値）．
//  * @brief CH1 を受信機１番ピンとして，i番ピンのパルスを生値と変換値で表示
//  * @param なし
//  * @return なし
//  * @detail 
//  */
// void propo_outputraw(int i){
//     Serial.print(pulseIn(CH1+i, HIGH));
//     Serial.print("\t");
//     Serial.println(duration[i]);
// }
