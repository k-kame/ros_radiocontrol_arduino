/**
 * @file ros_radiocontrol_arduino.ino
 * @brief ラジコン用無線送受信機ライブラリ（Futaba T14GS, Pro micro 用）
 * @author K. Kameyama
 * @date 2021.11
 */

// #define USE_USBCON

#include <ros.h>
#include <std_msgs/String.h>
#include <rosserial_arduino/Adc.h>

#include "propo.h"

ros::NodeHandle  nh; // instantiate the node handle

rosserial_arduino::Adc adc_msg;       
ros::Publisher radiocontrol("radiocontrol", &adc_msg);  // instantiate publisher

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
  nh.initNode();              // initialize node handle
  nh.advertise(radiocontrol); // advertize node handle

  time_past = millis();
}

void loop() {
  // 信号を読んで MAP_LOWからMAP_HIGHの間にマップ
  t14gs.propo_sig_get();
  
  if(millis() >= time_past + INTERVAL){
    // -------------------------

    // ROS publish
    adc_msg.adc0 = t14gs._duration[0]; // left UD
    adc_msg.adc1 = t14gs._duration[1]; // left LR
    adc_msg.adc2 = t14gs._duration[2]; // right UD
    adc_msg.adc4 = t14gs._duration[4]; // switch SA
    adc_msg.adc5 = t14gs._duration[5]; // switch SB

    radiocontrol.publish( &adc_msg );

    // nh.spinOnce();
    // -------------------------
    time_past = millis();
   }
  nh.spinOnce();
}