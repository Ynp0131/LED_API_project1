/*
 * led_driver.h
 *
 *  Created on: 2026/06/19
 *      Author: ryonehara
 */

#ifndef INC_LED_DRIVER_H_
#define INC_LED_DRIVER_H_

#include "main.h"
#include "stm32f4xx_hal_gpio.h"
#include "stm32f4xx_hal.h"

typedef struct{
	int pattern_num;
	unsigned char pattern[4];	//ビットパターン
	unsigned char pattern_bit;	//読み取ったビットの中身（０or１）
	int interval;		//何秒間隔で状態を読み取るか（カウントの目標値）
	char status;		//1：ON状態、2:OFF状態
	char F_running;		//1 : 動作状態  0 : 停止状態
	char F_initialized; //初期化完了フラグ
}variable;

extern variable info;

int LED_init();		//初期化 (戻り値 成功=1 , 失敗=0)
int LED_start();	//点滅開始 (戻り値 成功=1 , 失敗=0)
int LED_stop();		//点滅停止 (戻り値 成功=1 , 失敗=0)

int LED_set_pattern_num(unsigned int pattern);
/*点滅パターン設定
登録してある点滅パターン番号を入れる
1:常時点灯
2:等間隔点灯
3:長点灯(2拍子)、消灯、短点灯(1拍子)消灯
4:3-3-7拍子
これ以外の点滅パターンを各自で追加してOK
戻り値 成功=1 , 失敗=0*/

int LED_set_pattern_bit(char* pattern, int size);
/*スピード(点滅間隔)変更
ポインタ先から指定サイズビットがパターンとなる(1=on,0=off)
ポインタの先が 0xa5,0x35 の2バイトでサイズが16なら
1010010100110101 という点滅パターン。MSBで解釈
戻り値 成功=1 , 失敗=0*/

int LED_set_interval(unsigned int msec);
/*点滅間隔を設定(1以上,1000以下))
戻り値 成功=1 , 失敗=0*/

int LED_get_interval();
/*点滅間隔の設定値取得
戻り値 msec単位のinterval値 , 失敗=-1*/

int LED_get_status();
/*状態取得(呼んだときに光っているかどうか)
戻り値 点灯=1 , 消灯=0*/

void LED_main();

#endif /* INC_LED_DRIVER_H_ */
