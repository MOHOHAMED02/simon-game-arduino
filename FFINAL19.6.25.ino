#define BlueLedPin 10
#define RedLedPin 9
#define GreenLedPin 6
#define YellowLedPin 11

#define BlueBtnPin 12
#define RedBtnPin 4
#define YellowBtnPin 3
#define GreenBtnPin 2

#define BTN_NUM 4
#define MAX_LEVEL 20

int btns[BTN_NUM] = {BlueBtnPin, RedBtnPin, YellowBtnPin, GreenBtnPin};
int leds[BTN_NUM] = {BlueLedPin, RedLedPin, YellowLedPin, GreenLedPin};
int segPins[7] = {A1, A2, A3, A4, A5, A6, A7};

int sequence[MAX_LEVEL];
int userSequence[MAX_LEVEL];

int currentLevel = 1;
int lightSpeed = 500;

enum GameState {IDLE, SHOW, PLAY, RESET};
GameState currentState = IDLE;

const byte digitSeg[10][7] = {
  {1,1,1,1,1,1,0}, {0,1,1,0,0,0,0}, {1,1,0,1,1,0,1},
  {1,1,1,1,0,0,1}, {0,1,1,0,0,1,1}, {1,0,1,1,0,1,1},
  {1,0,1,1,1,1,1}, {1,1,1,0,0,0,0}, {1,1,1,1,1,1,1},
  {1,1,1,1,0,1,1}
};

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < BTN_NUM; i++) {
    pinMode(btns[i], INPUT_PULLUP);
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }
  for (int i = 0; i < 7; i++) {
    pinMode(segPins[i], OUTPUT);
    digitalWrite(segPins[i], LOW);
  }
  randomSeed(analogRead(A0));
  generateSequence();
}

void loop() {
  switch (currentState) {
    case IDLE: waitToStart(); break;
    case SHOW: showSequence(); currentState = PLAY; break;
    case PLAY: checkSequence(); break;
    case RESET: resetGame(); break;
  }
}

void generateSequence() {
  for (int i = 0; i < MAX_LEVEL; i++) {
    sequence[i] = random(0, BTN_NUM);
  }
}

void showDigit(int num) {
  if (num < 0 || num > 9) return;
  for (int i = 0; i < 7; i++) {
    digitalWrite(segPins[i], digitSeg[num][i]);
  }
}

void waitToStart() {
  for (int i = 0; i < 1000; i++) {
    if (digitalRead(BlueBtnPin) == LOW) {
      currentState = SHOW;
      return;
    } else {
      int currentLed = random(0, BTN_NUM);
      digitalWrite(leds[currentLed], HIGH);
      delay(150);
      digitalWrite(leds[currentLed], LOW);
      delay(100);
    }
  }
}

void showSequence() {
  showDigit(currentLevel % 10);
  delay(500);
  for (int i = 0; i < currentLevel; i++) {
    int ledIndex = sequence[i];
    digitalWrite(leds[ledIndex], HIGH);
    delay(lightSpeed);
    digitalWrite(leds[ledIndex], LOW);
    delay(lightSpeed);
  }
}

void checkSequence() {
  for (int i = 0; i < currentLevel; i++) {
    int selected = -1;
    while (selected == -1) {
      for (int k = 0; k < BTN_NUM; k++) {
        if (digitalRead(btns[k]) == LOW) {
          digitalWrite(leds[k], HIGH);
          delay(300);
          digitalWrite(leds[k], LOW);
          selected = k;
          break;
        }
      }
    }
    userSequence[i] = selected;
    if (userSequence[i] != sequence[i]) {
      wrongAnswer();
      currentState = RESET;
      return;
    }
  }
  currentLevel++;
  if (currentLevel > MAX_LEVEL) {
    winFlash();
    currentState = RESET;
    return;
  }
  if (currentLevel % 5 == 0 && lightSpeed > 100) {
    lightSpeed -= 100;
  }
  currentState = SHOW;
}

void resetGame() {
  currentLevel = 1;
  lightSpeed = 500;
  generateSequence();
  currentState = IDLE;
}

void wrongAnswer() {
  for (int i = 0; i < 3; i++) {
    for (int k = 0; k < BTN_NUM; k++) {
      digitalWrite(leds[k], HIGH);
    }
    delay(300);
    for (int k = 0; k < BTN_NUM; k++) {
      digitalWrite(leds[k], LOW);
    }
    delay(300);
  }
}

void winFlash() {
  for (int i = 0; i < 5; i++) {
    for (int k = 0; k < BTN_NUM; k++) {
      digitalWrite(leds[k], HIGH);
    }
    delay(200);
    for (int k = 0; k < BTN_NUM; k++) {
      digitalWrite(leds[k], LOW);
    }
    delay(200);
  }
}