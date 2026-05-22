/*
  小星星音樂 + 音符連動 LED 燈 (移除軟體音量控制)
  
  電路連接：
  - 蜂鳴器接在 Pin 9
  - LED 燈分別接在 Pin 2, 3, 4, 5, 6, 7 (對應 Do, Re, Mi, Fa, Sol, La)
*/

#include "pitches.h"

// 定義 LED 的腳位
const int pin_Do  = 2;
const int pin_Re  = 3;
const int pin_Mi  = 4;
const int pin_Fa  = 5;
const int pin_Sol = 6;
const int pin_La  = 7;

// 小星星的音符
int melody[] = {
  NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4,
  NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4,
  NOTE_G4, NOTE_G4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4,
  NOTE_G4, NOTE_G4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4,
  NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4,
  NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4
};

// 音符長度：4 = 四分音符，2 = 二分音符
int noteDurations[] = {
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2
};

int buzzerPin = 9;

void setup() {
  
  
}

void loop() {
  pinMode(buzzerPin, OUTPUT);
  
  // 將 Pin 2 到 7 設為輸出模式
  for (int pin = 2; pin <= 7; pin++) {
    pinMode(pin, OUTPUT);
  }
  
  int totalNotes = sizeof(melody) / sizeof(melody[0]);

  // 開始播放音樂並亮燈
  for (int thisNote = 0; thisNote < totalNotes; thisNote++) {
    
    int currentNote = melody[thisNote];          // 取得目前的音符
    int noteDuration = 1000 / noteDurations[thisNote];
    
    // ----------- 🌟 根據音符決定亮哪一顆燈 -----------
    switch (currentNote) {
      case NOTE_C4: digitalWrite(pin_Do, HIGH);  break;
      case NOTE_D4: digitalWrite(pin_Re, HIGH);  break;
      case NOTE_E4: digitalWrite(pin_Mi, HIGH);  break;
      case NOTE_F4: digitalWrite(pin_Fa, HIGH);  break;
      case NOTE_G4: digitalWrite(pin_Sol, HIGH); break;
      case NOTE_A4: digitalWrite(pin_La, HIGH);  break;
    }
    // -----------------------------------------------

    // 使用標準 tone() 函式播放音符，簡單又乾淨
    tone(buzzerPin, currentNote, noteDuration);

    // 讓音符播放完整的持續時間
    delay(noteDuration);

    // ----------- ❌ 音符播完，把所有 LED 熄滅 -----------
    digitalWrite(pin_Do, LOW);
    digitalWrite(pin_Re, LOW);
    digitalWrite(pin_Mi, LOW);
    digitalWrite(pin_Fa, LOW);
    digitalWrite(pin_Sol, LOW);
    digitalWrite(pin_La, LOW);
    // -----------------------------------------------

    // 音符之間的短暫停頓（原本配方的 30% 停頓時間）
    int pauseBetweenNotes = noteDuration * 0.30;
    delay(pauseBetweenNotes);
    
    // 停止播放目前音符，準備下一個
    noTone(buzzerPin);}
}