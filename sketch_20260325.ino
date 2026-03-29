#define SIGNAL_TIMER_BLUE 10
#define SIGNAL_TIMER_YELLO 3
#define SIGNAL_TIMER_WALKER_BLINK 2

#define LED_PA1   23    // 0
#define LED_PA3   25    // 1
#define LED_PA5   27    // 2

#define LED_PA7   29    // 3
#define LED_PC6   31    // 4
#define LED_PC4   33    // 5

#define LED_PC2   35    // 6
#define LED_PC0   37    // 7
#define LED_PG2   39    // 8

#define LED_PB0   53    // 9
#define LED_PB1   52    // 10
#define LED_PB2   51    // 11

#define LED_PL0   49    // 12
#define LED_PL1   48    // 13
#define LED_PL2   47    // 14

#define SWITCH_PB3  50
#define SWITCH_PL3  46

static int ledTable[] = {
    LED_PA1, LED_PA3, LED_PA5,
    LED_PA7, LED_PC6, LED_PC4, 
    LED_PC2, LED_PC0, LED_PG2,
    LED_PB0, LED_PB1, LED_PB2,
    LED_PL0, LED_PL1, LED_PL2

};

static int SignalMode = 0;            // 信号の状態
                                      // 0 全停止
                                      // 1 左方（青）　　　右方（青）　　中央（赤）
                                      // 2 左方　　　　右方
static int SignalTimer = 0;         // 次の信号への遷移時間（秒）

void setup() {
 
   for (int i = 0; i < 15; i++) {       // LED用のpinモードを設定する
    pinMode(ledTable[i], OUTPUT);
    digitalWrite(ledTable[i], LOW);
  }
  digitalWrite(ledTable[2], HIGH);      // とりあえず、すべての信号を赤にする
  digitalWrite(ledTable[5], HIGH);
  digitalWrite(ledTable[8], HIGH);

  digitalWrite(ledTable[10], HIGH);       // 歩行者用信号
  digitalWrite(ledTable[11], LOW);
  digitalWrite(ledTable[13], HIGH);
  digitalWrite(ledTable[14], LOW);



  pinMode(SWITCH_PB3, INPUT_PULLUP);  // SWITCH用のpinモードを設定する
  pinMode(SWITCH_PL3, INPUT_PULLUP);

  // タイマー1の動作モードを初期化

  TCCR1A = 0;
  TCCR1B = (1 << WGM12) | (1 << CS10); // CTCモード, 分周比1
  OCR1A = 1600 - 1; // 100μs間隔 (16MHzクロックの場合)
  TIMSK1 = (1 << OCIE1A); // タイマー1のAマッチ割り込みを許可

  Serial.begin(9600); // シリアル通信を開始
  Serial.println("Test Program");



}

volatile unsigned int INTcount = 0;   // 割り込みカウンター
volatile bool WalkerInterrupt = false;

void loop() {
/*
  Serial.println("Red ON");
  UpdateWalkerRedOn(true);
  UpdateWalkerGreenOn(false);
  delay(1000 * 3);


  Serial.println("Green ON");
  UpdateWalkerRedOn(false);
  UpdateWalkerGreenOn(true);
  delay(1000 * 3);
  */
  }



/***********************************
  信号状態の遷移
 ***********************************/
void UpdateSignalMode()
{
  switch (SignalMode) {
  case 0:             // 異常事態
    SignalMode = 1;
    SignalTimer = 1 * 10;     // 1秒
    break;
  case 1:
    SignalMode = 2;
    SignalTimer = SIGNAL_TIMER_YELLO * 10;     // 10秒　左右黄色へ
    break;
  case 2:
    SignalMode = 3;
    SignalTimer = SIGNAL_TIMER_BLUE * 10;     // 10秒
    break;
  case 3:
    SignalMode = 4;
    SignalTimer = SIGNAL_TIMER_YELLO * 10;     // 10秒
    break;
  case 4:
    SignalMode = 1;       // 元に戻る
    SignalTimer = SIGNAL_TIMER_BLUE * 10;     // 10秒
    break;
  }
  Serial.println("Change LED!!");
  Serial.print("SignalMode = ");
  Serial.println(SignalMode);
}

/***********************************
  歩行者信号の更新
 ***********************************/
void UpdateWalkerGreenOn(bool On)
{
   if (On == true) {
    digitalWrite(ledTable[11], HIGH);
    digitalWrite(ledTable[11 + 3], HIGH);
  } else {
    digitalWrite(ledTable[11], LOW);
    digitalWrite(ledTable[11 + 3], LOW);
  }
}

 void UpdateWalkerRedOn(bool On)
{
  if (On == true) {
    digitalWrite(ledTable[10], HIGH);
    digitalWrite(ledTable[10 + 3], HIGH);
  } else {
    digitalWrite(ledTable[10], LOW);
    digitalWrite(ledTable[10 + 3], LOW);
  }
}

 void UpdateWalkerLED()
{
                                 // 歩行者優先ボタン
  digitalWrite(ledTable[9], WalkerInterrupt == true ? HIGH: LOW);
  digitalWrite(ledTable[12], WalkerInterrupt == true ? HIGH: LOW);

  switch (SignalMode) {
    case 0:   // 歩行者用信号（赤）
    case 1:
    case 2:  
    case 4:
      UpdateWalkerRedOn(true);
      UpdateWalkerGreenOn(false);

    break;
 
   default:// 歩行者用信号（青）
    if (SignalTimer < SIGNAL_TIMER_WALKER_BLINK * 10) {
      if (SignalTimer & 0x2) {
        UpdateWalkerGreenOn(true);
      } else {
        UpdateWalkerGreenOn(false);
      }
    } else {
      UpdateWalkerGreenOn(true);
    }
    UpdateWalkerRedOn(false);

    break;
  }
}

/***********************************
  LEDの更新
 ***********************************/
 void UpdateLED()
 { 
  static int blinkWalkerSignal;    
//  if (INT_State == true) {
  switch (SignalMode) {
  case 0:     // 全信号（赤）
      digitalWrite(ledTable[0], LOW);
      digitalWrite(ledTable[1], LOW);
      digitalWrite(ledTable[2], HIGH);

      digitalWrite(ledTable[3], LOW);
      digitalWrite(ledTable[4], LOW);
      digitalWrite(ledTable[5], HIGH);
      
      digitalWrite(ledTable[6], LOW);
      digitalWrite(ledTable[7], LOW);
      digitalWrite(ledTable[8], HIGH);

      UpdateWalkerLED();
      break;
    case 1: // 左信号・右信号　青
      digitalWrite(ledTable[0], HIGH);
      digitalWrite(ledTable[1], LOW);
      digitalWrite(ledTable[2], LOW);

      digitalWrite(ledTable[3], LOW);
      digitalWrite(ledTable[4], LOW);
      digitalWrite(ledTable[5], HIGH);
      
      digitalWrite(ledTable[6], HIGH);
      digitalWrite(ledTable[7], LOW);
      digitalWrite(ledTable[8], LOW);

      UpdateWalkerLED();
      break;
    case 2: // 左右（黄）
      digitalWrite(ledTable[0], LOW);
      digitalWrite(ledTable[1], HIGH);
      digitalWrite(ledTable[2], LOW);

      digitalWrite(ledTable[3], LOW);
      digitalWrite(ledTable[4], LOW);
      digitalWrite(ledTable[5], HIGH);
      
      digitalWrite(ledTable[6], LOW);
      digitalWrite(ledTable[7], HIGH);
      digitalWrite(ledTable[8], LOW);

      UpdateWalkerLED();
      break;

    case 3: // 左信号・右信号　青
      digitalWrite(ledTable[0], LOW);
      digitalWrite(ledTable[1], LOW);
      digitalWrite(ledTable[2], HIGH);

      digitalWrite(ledTable[3], HIGH);
      digitalWrite(ledTable[4], LOW);
      digitalWrite(ledTable[5], LOW);
      
      digitalWrite(ledTable[6], LOW);
      digitalWrite(ledTable[7], LOW);
      digitalWrite(ledTable[8], HIGH);

      UpdateWalkerLED();
      break;
    case 4: // 左右（黄）
      digitalWrite(ledTable[0], LOW);
      digitalWrite(ledTable[1], LOW);
      digitalWrite(ledTable[2], HIGH);

      digitalWrite(ledTable[3], LOW);
      digitalWrite(ledTable[4], HIGH);
      digitalWrite(ledTable[5], LOW);
      
      digitalWrite(ledTable[6], LOW);
      digitalWrite(ledTable[7], LOW);
      digitalWrite(ledTable[8], HIGH);

      UpdateWalkerLED();
      break;
    }

/*
  Serial.print("WalkerInterrupt");
  Serial.println(WalkerInterrupt);
*/
}
//    }


ISR(TIMER1_COMPA_vect) 
{
  static unsigned int INT_Count = 0;
  static bool INT_State = false;

  if (INT_Count > 10000 / 10) {     // 100μs * 10000 = 1s 内部クロックを0.1sに変更
    INT_Count = 0;
                            // LEDは毎秒更新
    bool switch1 = !digitalRead(SWITCH_PB3);
    bool switch2 = !digitalRead(SWITCH_PL3);
/*
    Serial.print("switch = ");
    Serial.print(switch1);
    Serial.print(switch2);
    Serial.println("");
  */  
    if (switch1 || switch2) {
      WalkerInterrupt = true;
    } else {
      WalkerInterrupt = false;
    }
    UpdateLED();


    if (SignalTimer) {      //　信号待ち時間を減らす
      Serial.println(SignalTimer);
      SignalTimer--;
    } else {
      UpdateSignalMode();   
    }
  }


  INT_Count++;
}

