# LED_API_project

## 目次
1. 概要
2. 処理の図解
3. 各APIの説明
   1. LED_init()
   2. LED_start()
   3. LED_stop()
   4. LED_set_pattern_num()
   5. LED_set_pattern_bit()
   6. LED_set_interval()
   7. LED_get_interval()
   8. LED_get_status()
   9. LED_main()

### 1.ドライバ全体の概要
本ドライバを用いることで、予め設定されたパターンにLEDを光らせることが可能となっている。
```
int LED_init()
{
	info.pattern_num = 0;
	info.pattern[4] = 0x00;	//ビットパターン
	info.pattern_bit = 0;	//読み取ったビットの中身（０or１）
	info.interval = 100;	//何秒間隔で状態を読み取るか（カウントの目標値）
	info.status = 0;		//1：ON状態、2:OFF状態
	info.F_running = 0;		//1 : 動作状態  0 : 停止状態

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);	//消灯

	info.F_initialized = 1; 	//初期化完了フラグ

	return 1;
}

int LED_start()
{
	//********エラー処理*************
	if(info.F_initialized != 1){
		return 0;
	}
	//****************************

	info.F_running = 1;
	return 1;
}

int LED_stop()
{
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
	info.F_running = 0;
	return 1;
}

int LED_set_pattern_num(unsigned int pattern)
{
	static int cnt = 0;				//今経った時間
	static GPIO_PinState state; 	//0:消灯　or　1:点灯 get_statusでの返り値格納場所

	//**********エラー処理****************
	if(info.F_running != 1){
		return 0;
	}

	if(pattern < 1 || 4 < pattern){
		return 0;
	}
	//*********************************


	switch(pattern){
		case 1:
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
			break;
		case 2:
			HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);		//点灯・消灯反転
			break;
		case 3:
			char pattern3[1] = {0xD0};
			LED_set_pattern_bit(pattern3, 5);
			state = LED_get_status();

			//state = 1 ? GPIO_PIN_SET : GPIO_PIN_RESET;

			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, state);
			break;
		case 4:
			char pattern4[4] = {0xA8,0xA8,0xAA,0xA8};
			LED_set_pattern_bit(pattern4, 32);
			state = LED_get_status();

			//state = 1 ? GPIO_PIN_SET : GPIO_PIN_RESET;

			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, state);
			break;
	}

		return 1;
}


int LED_set_pattern_bit(char* pattern, int size)
{
	static int idx = 0;
	int i;

//**********エラー処理***************
	if(size < 1 || 32 < size){
		return 0;
	}

	if(pattern == NULL){
		return 0;
	}
//********************************

	info.pattern_bit = pattern[0];

	for(i = 0; i < size; i++){
		pattern[i] <<= 1;
	}

	return 1;

}

int LED_set_interval(unsigned int msec) //10の倍数のみ
{
//**********エラー処理***************
	if(msec < 10 || 1000 < msec){
		return 0;
	}
//********************************

	info.interval = msec;
	return 1;
}

int LED_get_interval()
{
	return info.interval;
}

int LED_get_status()
{
	return info.pattern_bit;
}

void LED_main()
{
	int cnt = 0;	//10ms毎の秒数カウント
	cnt++;

	if(info.F_running == 1){				//開始状態
		if(cnt*10 == info.interval){		//インターバル間隔で以下の関数を呼び出す
			switch (info.pattern_num)
			 {
				 case 1:
					 LED_set_pattern_num(info.pattern_num);
					 LED_set_interval(100);
					 break;

				 case 2:
					 LED_set_pattern_num(info.pattern_num);
					 LED_set_interval(500);
					 break;

				 case 3:
					 LED_set_pattern_num(info.pattern_num);
					 LED_set_interval(500);
					 break;

				 case 4:
					 LED_set_pattern_num(info.pattern_num);
					 LED_set_interval(250);
					 break;

				 case 5:
					 break;
			 }
		}cnt = 0;
	}
}
```

### 2．処理の図解
<img width="7472" height="4572" alt="image" src="https://github.com/user-attachments/assets/f388b4ee-4352-47bf-955e-4b4e782edc56" />

#### 図 フローチャート

### 3.用いた変数と各APIの説明

主に処理を行うled_driver.hで各APIで用いるグローバル変数の定義、led_griver.cでその初期化を行った。
|　型　|　変数名 | 初期値 |　説明　|
|:---------:|:--------------:|:-----:|:-----------------------------------------------:|
|int |button_state   |0      |1:ボタンが押された　0:ボタンは押されていない|
|int |led_ctrl   |0      |整数の値を代入することで点滅パターンを変化させる|

作成したドライバled_driver.cでは各APIで用いるグローバル変数の定義を行った。以下に定義した変数を示す。
| 型        |     変数名     | 初期値 |      説明                                        |
|:---------:|:--------------:|:-----:|:-----------------------------------------------:|
|static int |running_state   |0      |1:LED_main()が動いている　0:LED_main()が動いていない|
|static int |interval   |500      |デフォルトの点滅間隔|
|static int |cnt   |0      |LED_main()で扱うカウンタ|
|static char |pattern_bits[4]   |0      |最大32ビット(4バイト)まで格納できる配列|
|static int |pattern_size   |0      |現在設定されているビットパターンのビット数|
|static int |pattern_bit   |0      |現在何ビット目を読み込んでいるか|
|static int |current_status   |0      |現在LEDが　1:ONである　0:OFFである|

以下に各APIの機能を示す<br>
1. LED_init
   ```
   int LED_init(void)
	{
		running_state = 0;
		cnt = 0;
		current_bit = 0;
		current_status = 0;
		HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, RESET);	// RESETでLEDをLow状態に置く
		return 1;
	}
	```
   <img width="400" height="400" alt="image" src="https://github.com/user-attachments/assets/99766813-00b6-4adc-b805-12bc10152fb7" />
<br>変数群を初期化<br>
処理が完了したら1を返す<br><br>

2. LED_start
   ```
   int LED_start(void)
	{
		running_state = 1;		// LED_mainが駆動状態である
		return 1;
	}
   ```
   <img width="300" height="300" alt="image" src="https://github.com/user-attachments/assets/21d7fa57-946d-4134-b99c-55e52e98ab19" />
<br>変数running_stateに1を代入<br>
処理が完了したら1を返す<br><br>

3. LED_stop
   ```
   int LED_stop(void)
	{
		running_state = 0;		// LED_mainが駆動状態ではない
		current_status = 0;		//　現在LEDがOFF
		HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, RESET);	// RESETでLEDをLow状態に置く
		return 1;
	}
   ```
   <img width="500" height="400" alt="image" src="https://github.com/user-attachments/assets/cfcfe877-8fc6-44d9-84a4-d3cc4c02a4f2" />
<br>変数running_state,current_statusを初期化<br>
LEDを消灯させる<br>
処理が完了したら1を返す<br><br>

4. LED_set_pattern_num
   ```
   int LED_set_pattern_num(unsigned int pattern)
	{
		switch(pattern)
		{
		case 0:
		case 1:
			static char Pattern[2] = {0xFF,0xFF};	// 常時点灯
			LED_set_pattern_bit(Pattern, 16);
			return 1;
		case 2:
			static char Pattern2[2] = {0x55,0x55};	// 等間隔点滅
			LED_set_pattern_bit(Pattern2, 16);
			return 1;
		case 3:
			static char Pattern3[1] = {0x68};	// 長点灯(2拍子)、消灯、短点灯(1拍子)消灯
			LED_set_pattern_bit(Pattern3, 5);
			return 1;
		case 4:
			static char Pattern4[4] = {0x2A,0x2A,0x2A,0xAA};	// 3・3・7拍子
			LED_set_pattern_bit(Pattern4,32);
			return 1;
		case 5:
		case 6:
		case 7:
		case 8:
		default:
			return 0;
		}
	}
   ```
   <img width="1200" height="400" alt="image" src="https://github.com/user-attachments/assets/564198fc-8910-40ca-a674-a186459b068a" />
<br>引数で受け取った値に応じてbit配列を定義<br>
LED_set_pattern_bitにbit配列を渡す<br>
各ケースで処理が完了した際に1を返す<br>
引数に1-8以外の値を受け取った際に0を返す<br><br>

5. LED_set_pattern_bit
    ```
    int LED_set_pattern_bit(char* pattern, int size)
	{
		if(size <= 0 || size > 32 || pattern == NULL)
		{
			return 0;
		}
		else
		{
			// 引数で渡されたビットパターンとサイズを変数にコピーする
			pattern_size = size;		// ビットサイズを設定
			current_bit = 0;			// 今見ているビットの位置を初期化する
	
			int byte_num = (size+7)/8;
			for (int i = 0; i < byte_num; i++)
			{
				pattern_bits[i] = pattern[i];	// 渡されたビット配列を設定する
			}
			return 1;
		}
	}
    ```
	<img width="600" height="800" alt="image" src="https://github.com/user-attachments/assets/54c90ef6-86b1-49e0-b1f0-25d91fb8617d" />
<br>引数で渡されたビット配列＝ビットパターンを変数にコピーして保存する<br>
処理が完了したら1を返す<br>
もし渡されたビットサイズが、<br>
設定された最小サイズより小さい、最大サイズより大きい、<br>
ビットパターンがNULLであったとき,0を返す<br><br>

6. LED_set_interval
    ```
    int LED_set_interval(unsigned int msec)
	{
		if(msec < 10 || msec > 1000)
		{
			return 0;
		}
		else
		{
			interval = msec;
			return 1;
		}
	}
    ```
	<img width="500" height="400" alt="image" src="https://github.com/user-attachments/assets/666f5e60-23fd-4f34-ad7a-128338e63f4a" />
<br>引数にミリ秒単位の時間を渡して、それを点滅の間隔とする<br>
引数を変数にコピーして保存する<br>
処理が完了したら1を返す<br>
渡した時間長が10msec未満,1000msecより長かった場合、0を返す<br><br>

7. LED_get_interval
    ```
    int LED_get_interval()
	{
		if(interval < 10 || interval > 1000)
		{
			return 0;
		}
		else
		{
			return interval;
		}
	}
    ```
    <img width="500" height="300" alt="image" src="https://github.com/user-attachments/assets/6fb10f65-316f-446d-bc99-83581c7a4ff2" />
<br>現在設定されている点滅間隔(msec)を返す<br>
現在設定されている時間長が10msec未満,1000msecより長かった場合、0を返す<br><br>

8. LED_get_status
    ```
    int LED_get_status()
	{
		return current_status;
	}
    ```
    <img width="350" height="200" alt="image" src="https://github.com/user-attachments/assets/55c3a813-da28-4de9-a98d-29f0d39217aa" />
<br>現在参照しているビットパターンの1ビットの値を返す<br><br>
	
9. LED_main
    ```
    void LED_main()
	{
		if(running_state==0)
		{
			return;
		}
		else
		{
			cnt += 10;					// 10msカウンタを進める
			if(cnt >= interval)			// インターバル時間が経過
			{
				cnt = 0;
	
				// current_bitが0か1かをチェック
				// 確認のために新たに定義
				int num_byte = current_bit/8;	// 今何バイト目を見てるか |1111|0000| = |1Byteめ|2Byteめ|
				int num_bit = current_bit%8;	// 今何ビット目を見てるか
				unsigned char mask = 0x80;		// |1000|0000|のマスク
				mask >>= current_bit%8;
	
				//　論理積(AND演算(&)を使う
				// 対象とするビットにおいて2つの入力がともに1のときのみ1、それ以外は0
				current_status = ((pattern_bits[num_byte] & mask) != 0);
	
				//　現在のビットの状況=current_statusによって光らせるかどうかを決める
				if(current_status==1)
				{
					HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, SET);
				}
				else
				{
					HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, RESET);
				}
	
				// current_bitの更新
				current_bit++;
				if(current_bit >= pattern_size)
				{
					current_bit = 0;
				}
	
				return;
			}
			else
			{
				return;
			}
		}
	}
    ```
    <img width="1700" height="800" alt="image" src="https://github.com/user-attachments/assets/bfa80079-107b-4f01-8c5a-f499060695a3" />
<br>設定されたビットパターンを1ビットずつ読み取ってLEDを操作する<br>

```
if(running_state==0)
{
	return;
}
```
running_stateが0のとき、処理を行わない<br>

```
else
{
	cnt += 10;					// 10msカウンタを進める
	if(cnt >= interval)			// インターバル時間が経過
	{
		cnt = 0;
		~~
	}
}
```
running_stateが0ではないとき(=LED_startが行われたとき)、cntに10加算する<br>
cntが設定した点滅間隔(interval)の時間長を超過したとき、cntをリセットして次の処理に進む<br>

```
// current_bitが0か1かをチェック
// 確認のために新たに定義
int num_byte = current_bit/8;	// 今何バイト目を見てるか　|1111|0000| = |1Byteめ|2Byteめ|
int num_bit = current_bit%8;	// 今何ビット目を見てるか
unsigned char mask = 0x80;		// |1000|0000|のマスク
mask >>= current_bit%8;

//　論理積(AND演算(&)を使う
// 対象とするビットにおいて2つの入力がともに1のときのみ1、それ以外は0
current_status = ((pattern_bits[num_byte] & mask) != 0);

//　現在のビットの状況=current_statusによって光らせるかどうかを決める
if(current_status==1)
{
	HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, SET);
}
else
{
	HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, RESET);
}
// current_bitの更新
current_bit++;
```
設定されたビットパターンに対して、num_byte(とnum_bit)を使って<br>
1バイト目の初めの左端ビット地点を参照する＝ビットパターンの頭から尻に向かって読み取られる<br>
読み取られた1ビット(=current_status)が1ならば点灯、0ならば消灯<br>
1ビットが読み取られるとcurrent_bit++によって1つ右の位置のビットを読み取る<br>

```
if(current_bit >= pattern_size)
{
	current_bit = 0;
}
```
ビット読み取り位置がビットパターンのサイズを超過

test