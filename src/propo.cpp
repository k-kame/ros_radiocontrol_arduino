/**
 * @file propo.cpp
 * @brief ラジコン用無線送受信機ライブラリ
 * @author K. Kameyama
 * @date 2021.11
 */
#include <Arduino.h>
#include "propo.h"

//****************************************
// 初期化関数
//****************************************
/**
 * @fn void PROPO::PROPO(){}:
 * @brief PROPOコンストラクタ
 * @param なし
 * @return なし
 */
PROPO::PROPO(int ch1, int num_input){
  // int i;
  this->_ch1 = ch1;
  this->_num_input = num_input;

  // 受信機入力ピンI/O設定
  for(int i=0; i<=this->_num_input-1; i++){      
    pinMode(_ch1+i, INPUT);
  }
}

/**
 * @fn void PROPO::~PROPO(){}:
 * @brief PROPOデストラクタ
 * @param なし
 * @return なし
 */
PROPO::~PROPO(){
}

/**
 * @fn void propo_init(void)
 * @brief ラジコン用受信機の信号を受けるための初期設定
 * @brief 入力ピン初期化：CH1 を受信機１番ピンとして，NUM_INPIN まで入力に設定
 * @param (int ch1) 1st input pin of Arduino
 * @param (int num_input) Number of input channel
 * @return なし
 */
void PROPO::propo_init(int ch1, int num_input){

  // int i;
  this->_ch1 = ch1;
  this->_num_input = num_input;

  // 受信機入力ピンI/O設定
  for(int i=0; i<=_num_input-1; i++){      
    pinMode(_ch1+i, INPUT);
  }
} 

//****************************************
// 信号処理関数
//****************************************
/**
 * @fn void propo_sig_get(int (&duration)[this->_num_input])
 * @brief ラジコン用受信機の信号を読んで MAP_LOW から MAP_HIGH の間にマップ
 * @param (duration) 受信信号のマップ値 [MAP_LOW, MAP_HIGH]
 * @return void
 */
void PROPO::propo_sig_get(void){

  // int i;

  for(int i=0; i<=this->_num_input-1; i++){ 
    this->_duration[i] = map(pulseIn(this->_ch1+i, HIGH), SIG_LOW, SIG_HIGH, MAP_LOW, MAP_HIGH);
  }
}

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
