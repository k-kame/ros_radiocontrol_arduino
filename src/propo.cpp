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