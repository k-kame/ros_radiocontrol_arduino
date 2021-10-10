// rosserial 用プロポ（Futaba T14GS）プログラム（Pro micro 用）
// (2021 K. Kameyama)
//==================================================
// #define USE_USBCON

#include <ros.h>
#include <std_msgs/String.h>
#include <rosserial_arduino/Adc.h>

ros::NodeHandle  nh;                  // instantiate the node handle

rosserial_arduino::Adc adc_msg;       
ros::Publisher radiocontrol("radiocontrol", &adc_msg);  // instantiate publisher

//-----

const int CH1=2;                      // 1st input pin
const int NUM_INPIN=8;                // 入力ch数

// 受信側定数／変数
const int SIG_LOW  = 1024;  
const int SIG_HIGH = 1857; 
const int MAP_LOW  = 0;
const int MAP_HIGH = 6;
int duration[NUM_INPIN];              // マップ後の値

int i;

// 処理周期
unsigned long time_past = 0;
unsigned long time_present = 0;
const int INTERVAL = 100;

void setup() {
  nh.initNode();                      // initialize node handle
  nh.advertise(radiocontrol);         // advertize node handle

//  // シリアルモニタ出力（調整用）
//  Serial.begin(115200);

  // for(i=0; i<=NUM_INPIN-1; i++){      // 入力ピン設定（受信機）
  //   pinMode(CH1+i, INPUT);
  // }
  propo_init();
  
  time_past = millis();
}

void loop() {
  // 信号を読んで，MAP_LOWからMAP_HIGHの間にマップ
  // for(i=0; i<=NUM_INPIN-1; i++){ 
  //   duration[i] = map(pulseIn(CH1+i, HIGH), SIG_LOW, SIG_HIGH, MAP_LOW, MAP_HIGH);
  // }
  propo_sig_get(duration);
  
  time_present = millis();
  if(time_present >= time_past + INTERVAL){
    time_past = millis();
    // -------------------------

//    // シリアルモニタ出力（調整用）
//    for(i=0; i<=NUM_INPIN-1; i++){
//      Serial.print(duration[i]);
//      Serial.print("\t");
//    }
//    Serial.println("-----");

    // ROS publish
    adc_msg.adc0 = duration[0]; // left UD
    adc_msg.adc1 = duration[1]; // left LR
    adc_msg.adc2 = duration[2]; // right UD
    adc_msg.adc3 = duration[3]; // right LR
    adc_msg.adc4 = duration[4]; // switch SA
    adc_msg.adc5 = duration[5]; // switch SB

    radiocontrol.publish( &adc_msg );

    nh.spinOnce();
    // -------------------------
  }

// 以下調整用（本番ではコメントアウト）
//  if(millis() > time_past + INTERVAL){
//    // 右-上下のパルス長を生値と0-6（3bit）で表示
//    Serial.print(pulseIn(CH1+2, HIGH));
//    Serial.print("\t");
//    Serial.println(duration[2]);
//    // 左-左右[3]のパルス長を生値と0-6（3bit）で表示
//    Serial.print(pulseIn(CH1+3, HIGH));
//    Serial.print("\t");
//    Serial.println(duration[3]);
//    // 左-上下[1]のパルス長を生値と0-6（3bit）で表示
//    Serial.print(pulseIn(CH1+1, HIGH));
//    Serial.print("\t");
//    Serial.println(duration[1]);
//  }
}

// // スティック／スイッチ値をシリアル出力
// void pinPrint(int pin){
//   Serial.print(pin); Serial.print("\t");
// }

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
  for(i=0; i<=NUM_INPIN-1; i++){      // 入力ピン設定（受信機）
    pinMode(CH1+i, INPUT);
  }
} 
