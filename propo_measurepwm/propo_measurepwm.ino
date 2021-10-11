// プロポ信号のPWMを計測してpropo.hのSIG_LOWとSIG_HIGHを調整するプログラム
// （※ ROS関係ありません）
// (2021 K. Kameyama)
//==================================================
#include "propo.h"

int duration[NUM_INPIN]; // マップ値配列

// 処理周期
unsigned long time_past    = 0;
unsigned long time_present = 0;
const int     INTERVAL     = 100;

void setup() {
  propo_init();
  time_past = millis();
}

void loop() {
  // 信号を読んで MAP_LOWからMAP_HIGHの間にマップ
  propo_sig_get(duration);

  // 信号をシリアル出力（注：Futaba T14GS のレバーとチャンネル関係で書いてる）
  if(millis() > time_past + INTERVAL){
    propo_measure(); 
  }
}
