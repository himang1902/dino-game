// Dino Run - Arduino Uno + 1588BS 8x8 LED matrix
// Jump: button A1 -> GND    Restart (optional): button A0 -> GND
// 220 ohm resistors on the 8 ROW lines. Columns are wired directly.

const byte ROW_PINS[8] = {2, 7, A5, 5, 13, A4, 12, A2};   // matrix rows 1-8
const byte COL_PINS[8] = {6, 11, 10, 3, A3, 4, 8, 9};     // matrix cols 1-8

const byte JUMP_PIN    = A1;
const byte RESTART_PIN = A0;

// LED polarity. If nearly every LED glows, swap these two values.
#define ROW_ON  HIGH
#define COL_ON  LOW

// ---------- Game settings ----------
const int DINO_X      = 1;
const int START_SPEED = 220;     // ms per cactus step (bigger = slower)
const int FAST_SPEED  = 120;

// Height above ground during a jump
const byte JUMP_ARC[] = {1, 2, 3, 3, 3, 3, 2, 1};
const byte JUMP_LEN   = sizeof(JUMP_ARC);

enum State { READY, PLAYING, OVER };
State state = READY;

byte screen[8];                  // screen[row], bit n = column n
byte track[8];                   // cactus height (0, 1, 2) in each column
int score, stepSpeed, gapLeft, extraHeight;
int jumpStep;                    // -1 = on the ground
unsigned long lastStep, lastJump, overTime;

// 3x5 digits, one byte per line, bit 2 = left pixel
const byte FONT[10][5] = {
  {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7}, {7,1,7,1,7}, {5,5,7,1,1},
  {7,4,7,1,7}, {7,4,7,5,7}, {7,1,1,1,1}, {7,5,7,5,7}, {7,5,7,1,7}
};

// ---------- Display ----------
// Lights one row per call. Must be called continuously.
void refreshDisplay() {
  static byte row = 0;
  static unsigned long last = 0;
  if (micros() - last < 1500) return;
  last = micros();

  digitalWrite(ROW_PINS[row], !ROW_ON);          // previous row off
  row = (row + 1) % 8;
  for (byte c = 0; c < 8; c++)
    digitalWrite(COL_PINS[c], (screen[row] & (1 << c)) ? COL_ON : !COL_ON);
  digitalWrite(ROW_PINS[row], ROW_ON);
}

void setPixel(int x, int y) {
  if (x >= 0 && x < 8 && y >= 0 && y < 8) screen[y] |= (1 << x);
}

void drawDigit(int d, int x0) {
  for (int y = 0; y < 5; y++)
    for (int x = 0; x < 3; x++)
      if (FONT[d][y] & (4 >> x)) setPixel(x0 + x, y + 1);
}

int dinoHeight() {
  return jumpStep < 0 ? 0 : JUMP_ARC[jumpStep];
}

void drawGame() {
  memset(screen, 0, sizeof(screen));
  for (int x = 0; x < 8; x++) {
    setPixel(x, 7);                          // ground
    for (int h = 0; h < track[x]; h++) setPixel(x, 6 - h);
  }
  int feet = 6 - dinoHeight();
  setPixel(DINO_X, feet);                    // dino is 2 LEDs tall
  setPixel(DINO_X, feet - 1);
}

void drawScore() {
  memset(screen, 0, sizeof(screen));
  if (score < 10) {
    drawDigit(score, 2);
  } else {
    drawDigit(score / 10, 0);
    drawDigit(score % 10, 4);
  }
}

// ---------- Buttons ----------
// Returns true once per press (with debounce)
bool pressed(byte pin, bool &lastState, unsigned long &lastTime) {
  bool now = digitalRead(pin);
  if (now != lastState && millis() - lastTime > 25) {
    lastState = now;
    lastTime = millis();
    return now == LOW;
  }
  return false;
}

// ---------- Game ----------
void resetGame() {
  memset(track, 0, sizeof(track));
  score = 0;
  stepSpeed = START_SPEED;
  jumpStep = -1;
  gapLeft = 0;
  extraHeight = 0;
  state = READY;
}

void startGame() {
  randomSeed(micros());
  lastStep = millis();
  state = PLAYING;
}

void jumpNow() {
  if (jumpStep < 0) {            // no double jumps
    jumpStep = 0;
    lastJump = millis();
  }
}

// Scroll one column left and maybe add a new cactus on the right
void moveWorld() {
  if (track[DINO_X] > 0 && track[DINO_X + 1] == 0) {   // cactus cleared
    if (score < 99) score++;
    stepSpeed = max(FAST_SPEED, START_SPEED - score * 4);
  }
  for (int x = 0; x < 7; x++) track[x] = track[x + 1];

  if (extraHeight > 0) {                  // second half of a wide cactus
    track[7] = extraHeight;
    extraHeight = 0;
    gapLeft = random(5, 10);
  } else if (gapLeft > 0) {
    track[7] = 0;
    gapLeft--;
  } else {
    track[7] = random(1, 3);              // height 1 or 2
    if (random(4) == 0) extraHeight = random(1, 3);
    else gapLeft = random(5, 10);
  }
}

void updateGame() {
  // jump timing follows game speed, so jumps stay fair when it gets fast
  if (jumpStep >= 0 && millis() - lastJump >= (unsigned long)(stepSpeed * 9 / 20)) {
    lastJump = millis();
    jumpStep++;
    if (jumpStep >= JUMP_LEN) jumpStep = -1;
  }

  if (millis() - lastStep >= (unsigned long)stepSpeed) {
    lastStep = millis();
    moveWorld();
  }

  if (dinoHeight() < track[DINO_X]) {     // crashed
    state = OVER;
    overTime = millis();
    Serial.print("Score: ");
    Serial.println(score);
  }
}

void setup() {
  Serial.begin(9600);
  for (byte i = 0; i < 8; i++) {
    pinMode(ROW_PINS[i], OUTPUT);
    digitalWrite(ROW_PINS[i], !ROW_ON);
    pinMode(COL_PINS[i], OUTPUT);
    digitalWrite(COL_PINS[i], !COL_ON);
  }
  pinMode(JUMP_PIN, INPUT_PULLUP);
  pinMode(RESTART_PIN, INPUT_PULLUP);
  resetGame();
}

void loop() {
  static bool jumpLast = HIGH, restartLast = HIGH;
  static unsigned long jumpTime = 0, restartTime = 0;

  bool jump    = pressed(JUMP_PIN, jumpLast, jumpTime);
  bool restart = pressed(RESTART_PIN, restartLast, restartTime);
  if (restart) resetGame();

  if (state == READY) {
    if (jump) { startGame(); jumpNow(); }
    drawGame();
  } else if (state == PLAYING) {
    if (jump) jumpNow();
    updateGame();
    drawGame();
  } else {                                        // OVER
    if (millis() - overTime < 1000) {
      drawGame();                                 // show the crash
    } else {
      drawScore();
      if (jump) resetGame();
    }
  }

  refreshDisplay();
}