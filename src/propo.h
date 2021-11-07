/**
 * @file propo.h
 * @brief ラジコン用無線送受信機ライブラリ
 * @author K. Kameyama
 * @date 2021.11
 */

#ifndef _PROPO_
#define _PROPO_

// 受信側定数／変数
#define SIG_LOW     1024    // map 関数による最小出力値（実測）
#define SIG_HIGH    1857    // 最大出力地
#define MAP_LOW     0       // マップ最小値
#define MAP_HIGH    6       // マップ最大値（0-6 なら上側3，下側3段階）
#define SIZE_BUF    8

class PROPO
{
public://関数
    PROPO(int ch1, int num_input);
    ~PROPO();

    void propo_init(int ch1, int num_input);
    void propo_sig_get(void);

    // 設定値確認用用関数
    // void propo_outputraw(int i);
    // void propo_measure(void);

// private:

public://変数
    // 1st ピン／チャンネル数（連番を前提とする）
    int _ch1;                   // 1st input pin of Arduino
    int _num_input;             // Number of input channel
    int _duration[SIZE_BUF];    // mapped value
// private:
};

#endif