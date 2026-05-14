// 12個のLEDの個別ON/OFF + 6chアナログセンサ出力(スペース区切り)
// シリアル: 115200bps / 改行あり
// 例) "3 1" → LED[3] ON, "3 0" → LED[3] OFF
// センサ出力: "a0 a1 a2 a3 a4 a5" を5秒ごとに1行

// --- LED ---
int leds[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
const int numLeds = 12;

// --- Sensor ---
int a_data[6];                 // A0〜A5
const unsigned long S_INTERVAL = 5000; // ms
unsigned long lastSense = 0;

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(10); // parseIntの待ち時間を短く

  for (int i = 0; i < numLeds; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }

  //Serial.println("READY: send '<idx 0-11> <0/1>'");
}

void loop() {
  // --- シリアルから "idx val" を読む ---
  if (Serial.available()) {
    int idx = Serial.parseInt();  // LED番号(0-11)
    int val = Serial.parseInt();  // 0 or 1

    if (idx >= 0 && idx < numLeds && (val == 0 || val == 1)) {
      digitalWrite(leds[idx], val);
      // 必要ならエコー（コメントアウト可）
      // Serial.print("# LED["); Serial.print(idx); Serial.print("] = "); Serial.println(val);
    }
    // 余りを捨てる
    while (Serial.available()) Serial.read();
  }

  // --- センサを一定間隔で送出（非ブロッキング） ---
  unsigned long now = millis();
  if (now - lastSense >= S_INTERVAL) {
    lastSense = now;

    for (int i = 0; i < 6; i++) {
      a_data[i] = analogRead(A0 + i);
    }

    // スペース区切りで1行出力
    for (int i = 0; i < 6; i++) {
      Serial.print(a_data[i]);
      if (i < 5) Serial.print(' ');
    }
    Serial.println();
  }
}