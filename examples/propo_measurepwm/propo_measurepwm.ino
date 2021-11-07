// プロポ（T14GS）信号のPWMを計測してpropo.hのSIG_LOWとSIG_HIGHを調整するプログラム（※ ROS関係ありません）
// (2021 K. Kameyama)
//==================================================
#include "propo.h"

// 処理周期
unsigned long time_past    = 0;
unsigned long time_present = 0;
const int     INTERVAL     = 100;
// プロポの Arduino への接続状態
int ch1 = 1;        // 1st input pin of Arduino
int num_input = 8;  // 入力ch数

// Generate Object
PROPO t14gs(ch1, num_input);

void setup() {
  Serial.begin(9600);
  time_past = millis();
}

void loop() {
  // 信号を読んで MAP_LOW から MAP_HIGH の間にマップ
  t14gs.propo_sig_get();

  if(millis() > time_past + INTERVAL){
    // ------------------------------
    // 信号をシリアル出力（注：Futaba T14GS のレバーとチャンネル関係依存）
    Serial.println(t14gs._duration[2]); // 右レバー上下
    Serial.println(t14gs._duration[3]); // 左レバー左右
    Serial.println(t14gs._duration[1]); // 左レバー上下

    // ------------------------------
    time_past = millis();
  }
}
