// 12個のLEDをランダムに点滅
// 5秒間ごとに、ランダムなLEDがランダムなタイミングで点滅

int leds[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
const int numLeds = 12;

struct BlinkEvent {
  int ledIndex;
  unsigned long startTime;
  unsigned long duration;
  bool active;
};

const unsigned long cycleTime = 3000; // 5秒ごとに新しいイベントを作る
unsigned long cycleStart = 0;

const int maxEvents = 6;   // 1サイクルで最大いくつ点滅させるか
BlinkEvent events[maxEvents];

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(A0));  // ランダムシード

  for (int i = 0; i < numLeds; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }
  cycleStart = millis();
  generateEvents();
}

void loop() {
  unsigned long now = millis();

  // 5秒が過ぎたら新しいサイクル
  if (now - cycleStart >= cycleTime) {
    cycleStart = now;
    generateEvents();
  }

  // イベント処理
  for (int i = 0; i < maxEvents; i++) {
    if (!events[i].active) continue;

    unsigned long t = now - cycleStart;

    if (t >= events[i].startTime && t < events[i].startTime + events[i].duration) {
      digitalWrite(leds[events[i].ledIndex], HIGH);
    } else {
      digitalWrite(leds[events[i].ledIndex], LOW);
    }
  }
}

// 新しい5秒サイクルでイベントを作る
void generateEvents() {
  // まず全部OFFにする
  for (int i = 0; i < numLeds; i++) {
    digitalWrite(leds[i], LOW);
  }

  int nEvents = random(2, maxEvents + 1); // このサイクルでの点滅数 (2〜maxEvents)

  for (int i = 0; i < maxEvents; i++) {
    if (i < nEvents) {
      events[i].ledIndex = random(numLeds);
      events[i].startTime = random(cycleTime);      // 0〜5000msの中で開始
      events[i].duration = random(200, 1000);       // 点滅時間 0.2〜1秒
      events[i].active = true;
    } else {
      events[i].active = false;
    }
  }

  Serial.print("New cycle: ");
  Serial.print(nEvents);
  Serial.println(" events");
}