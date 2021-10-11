#include <Arduino.h>
#include "propo.h"

/**
 * @fn
 * ラジコン用受信機の信号を読んで MAP_LOW から MAP_HIGH の間にマップ
 * @brief 要約説明
 * @param (duration) 受信信号のマップ値 [MAP_LOW, MAP_HIGH]
 * @return void
 * @sa なし
 * @detail 詳細な説明 
 */
void propo_sig_get(int (&duration)[NUM_INPIN]){

  int i;

  for(i=0; i<=NUM_INPIN-1; i++){ 
    duration[i] = map(pulseIn(CH1+i, HIGH), SIG_LOW, SIG_HIGH, MAP_LOW, MAP_HIGH);
  }
}

/**
 * @fn
 * ラジコン用受信機の信号を受けるための初期設定
 * @brief 要約説明
 * @param なし
 * @return なし
 * @sa なし
 * @detail 入力ピン初期化：CH1 を受信機１番ピンとして，NUM_INPIN まで入力に設定
 */
void propo_init(void){

  int i;

  // 入力ピン設定（受信機）
  for(i=0; i<=NUM_INPIN-1; i++){      
    pinMode(CH1+i, INPUT);
  }
  
  // シリアルモニタ出力（調整用）
  Serial.begin(115200);

  for(i=0; i<=NUM_INPIN-1; i++){      // 入力ピン設定（受信機）
    pinMode(CH1+i, INPUT);
  }
} 

/**
 * @fn
 * プロポ信号をシリアルモニタに出力（生値，変換値）
 * @brief 要約説明
 * @param なし
 * @return なし
 * @sa なし
 * @detail CH1 を受信機１番ピンとして，i番ピンのパルスを生値と変換値で表示
 */
void propo_outputraw(int i){
    Serial.print(pulseIn(CH1+i, HIGH));
    Serial.print("\t");
    Serial.println(duration[i]);
}

/**
 * @fn
 * プロポ出力値確認／定数調整用関数
 * @brief 要約説明
 * @param なし
 * @return なし
 * @sa propo_outputraw()
 * @detail この関数を使って MAP_LAW と MAP_HIGH を調整する
 */
void propo_measure(void){
    propo_outputraw(2); // 右レバー上下（Futaba T14GS では）
    propo_outputraw(3); // 左レバー左右
    propo_outputraw(1); // 左レバー上下
}
