#include <Otto.h>

Otto Otto;

// --- 腳位設定（標準 Otto Nano 擴充板接法，若不同可自行修改） ---
#define LeftLeg    2
#define RightLeg   3
#define LeftFoot   4
#define RightFoot  5
#define Buzzer     13
#define Trigger    8
#define Echo       9

// --- 程式參數設定 ---
const int OBSTACLE_DIST = 12;   // 避障觸發距離 (cm)
const int BACK_STEPS    = 2;    // 避障後退步數（不計入前進）
const int TARGET_STEPS  = 12;   // 抵達城堡所需累計前進步數

// --- 狀態紀錄 ---
int stepCount     = 0;          // 累計前進步數
int obstacleCount = 0;          // 遇到路障的次數
bool arrived      = false;      // 是否已抵達城堡

// 讀取超音波距離（回傳 cm，若無回波回傳 999）
long getDistance() {
  digitalWrite(Trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(Trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(Trigger, LOW);

  long duration = pulseIn(Echo, HIGH, 25000); // 逾時 25ms 避免卡住
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

// 皇家慶祝舞（第 3 次以上路障移開後）
void royalCelebrationDance() {
  Otto.sing(S_happy);
  Otto.crusaito(2, 1000, 20, 1);  // 交叉橫移
  Otto.swing(2, 800, 25);         // 搖擺
  Otto.crusaito(2, 1000, 20, -1); // 反向交叉橫移
  Otto.home();
}

// 謝幕圓舞曲（抵達城堡後）
void curtainCallWaltz() {
  Otto.sing(S_superHappy);        // 通關歌
  Otto.swing(3, 900, 28);         // 優雅左右搖擺
  Otto.moonwalker(2, 1000, 25, 1);// 滑步橫移
  Otto.moonwalker(2, 1000, 25, -1);
  Otto.tiptoeSwing(2, 800, 20);   // 踮腳謝幕
  Otto.home();                    // 回正結束
}

void setup() {
  Otto.init(LeftLeg, RightLeg, LeftFoot, RightFoot, true, Buzzer);
  pinMode(Trigger, OUTPUT);
  pinMode(Echo, INPUT);

  // 若實機走路偏歪，可取消註解微調歸零偏移（左腿, 右腿, 左腳, 右腳）
  // Otto.setTrims(0, 0, 0, 0);

  Otto.home();
  delay(800);

  // 1. 開機：播放開場旋律
  Otto.sing(S_connection);
  delay(500);
}

void loop() {
  if (arrived) {
    return; // 抵達後保持靜止
  }

  // 5. 檢查是否已滿 12 步抵達城堡（關閉避障進入謝幕）
  if (stepCount >= TARGET_STEPS) {
    arrived = true;
    curtainCallWaltz();
    return;
  }

  // 偵測前方距離
  long dist = getDistance();

  if (dist <= OBSTACLE_DIST) {
    obstacleCount++;

    if (obstacleCount == 1) {
      // 2. 第 1 次遇路障：煞車、疑惑音效、左右探頭、後退 2 步繞開
      Otto.home();
      Otto.sing(S_confused);
      Otto.turn(1, 700, 1);           // 左探頭
      Otto.turn(1, 700, -1);          // 右探頭
      Otto.walk(BACK_STEPS, 800, -1); // 後退 2 步（不計入 stepCount）
      Otto.turn(2, 800, 1);           // 轉向繞開

    } else if (obstacleCount == 2) {
      // 3. 第 2 次遇路障：低音抗議、原地快速搖擺跺腳、換方向繞道
      Otto.home();
      Otto.sing(S_OhOoh);
      Otto.shakeLeg(1, 800, -1);      // 原地跺腳抖動
      Otto.swing(3, 450, 20);         // 快速左右搖擺
      Otto.walk(BACK_STEPS, 800, -1); // 後退 2 步（不計入 stepCount）
      Otto.turn(2, 800, -1);          // 換方向繞道

    } else {
      // 4. 第 3 次以上：憤怒抖腳、「嘟嘟」抗議，直到路障移開才跳皇家慶祝舞
      Otto.home();
      while (getDistance() <= OBSTACLE_DIST) {
        Otto.bendTones(880, 440, 1.02, 10, 2); // 「嘟嘟」低音抗議
        Otto.shakeLeg(1, 600, 1);              // 憤怒抖腳
        delay(200);
      }
      // 路障移開後轉怒為喜，跳皇家慶祝舞
      royalCelebrationDance();
    }

  } else {
    // 前方無障礙：前進 1 步並累計步數
    Otto.walk(1, 900, 1);
    stepCount++;
  }
}
