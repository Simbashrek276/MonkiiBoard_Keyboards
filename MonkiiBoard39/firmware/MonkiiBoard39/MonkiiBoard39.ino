#include <Keyboard.h>

const int colPins[10] = {9, 8, 7, 6, 5, 4, 10, 16, 14, 15};
const int rowPins[4]  = {A3, A2, A1, A0};

bool keyState[4][10] = {false};
unsigned long lastChangeTime[4][10] = {0};
const int debounceDelay = 30;

// i made the mods sticky, tap one then hit a key and it picks it up.
// chording on a board this small is painful
bool ctrlActive = false;
bool shiftActive = false;
bool altActive = false;
bool guiActive = false;

// double tapping win sends it for real instead of just arming it
unsigned long lastGuiPressTime = 0;
const int doubleTapDelay = 300;

// made up codes for the bottom row keys that arent a normal key
#define K_NONE   0x00
#define K_CTRL   0x01
#define K_SHIFT  0x02
#define K_ALT    0x03
#define K_GUI    0x04
#define K_LAYER  0x05

// [layer][row][col]. layer 0 is letters, layer 1 is numbers and symbols.
// on layer 1 each key in the third row is the shifted version of the one above it
const uint8_t keymap[2][3][10] = {
  {
    {'q','w','e','r','t','y','u','i','o','p'},
    {'a','s','d','f','g','h','j','k','l', KEY_BACKSPACE},
    {'z','x','c','v','b','n','m',',','.', KEY_RETURN},
  },
  {
    {'1','2','3','4','5','6','7','8','9','0'},
    {'-','=','[',']',';','\'','/','\\','`', KEY_BACKSPACE},
    {'_','+','{','}',':','"','?','|','~', KEY_RETURN},
  },
};

// the bottom row is the same on both layers. the spacebar is one switch, but the
// PCB puts it on the 5th column and my hand wired one uses the 6th or 7th, so all
// three send space and the same sketch works on either build
const uint8_t bottomRow[10] = {
  K_CTRL, K_SHIFT, K_ALT, K_GUI, ' ', ' ', ' ', KEY_ESC, KEY_TAB, K_LAYER
};

// the layer key is sticky too. one tap is good for one key, a double tap locks
// it on, and another tap turns it back off
bool layerActive = false;
bool layerLocked = false;
unsigned long lastLayerPressTime = 0;

// what each switch actually sent. the layer can change before a key comes back up,
// so releasing whatever the map says now could leave the real key stuck down
uint8_t pressedKey[4][10] = {0};

void setup() {

  for (int c = 0; c < 10; c++) {
    pinMode(colPins[c], INPUT_PULLUP);
  }

  for (int r = 0; r < 4; r++) {
    pinMode(rowPins[r], OUTPUT);
    digitalWrite(rowPins[r], HIGH);
  }

  Keyboard.begin();
}

void applyModifiers() {
  if (ctrlActive)  Keyboard.press(KEY_LEFT_CTRL);
  if (shiftActive) Keyboard.press(KEY_LEFT_SHIFT);
  if (altActive)   Keyboard.press(KEY_LEFT_ALT);
  if (guiActive)   Keyboard.press(KEY_LEFT_GUI);
}

void releaseModifiers() {
  if (ctrlActive)  Keyboard.release(KEY_LEFT_CTRL);
  if (shiftActive) Keyboard.release(KEY_LEFT_SHIFT);
  if (altActive)   Keyboard.release(KEY_LEFT_ALT);
  if (guiActive)   Keyboard.release(KEY_LEFT_GUI);
}

void clearModifiers() {
  ctrlActive = false;
  shiftActive = false;
  altActive = false;
  guiActive = false;
}

void pressGui() {
  unsigned long now = millis();

  if (now - lastGuiPressTime < doubleTapDelay) {
    Keyboard.press(KEY_LEFT_GUI);
    delay(50);
    Keyboard.release(KEY_LEFT_GUI);
    guiActive = false;
  } else {
    guiActive = true;
  }

  lastGuiPressTime = now;
}

void pressLayer() {
  unsigned long now = millis();

  if (layerLocked) {
    layerActive = false;
    layerLocked = false;
  } else if (!layerActive) {
    layerActive = true;
  } else if (now - lastLayerPressTime < doubleTapDelay) {
    layerLocked = true;
  } else {
    layerActive = false;      // tapped it by accident, so a slow second tap cancels
  }

  lastLayerPressTime = now;
}

void onKeyPress(int r, int c) {
  uint8_t key = (r == 3) ? bottomRow[c] : keymap[layerActive ? 1 : 0][r][c];

  switch (key) {
    case K_NONE:  return;
    case K_CTRL:  ctrlActive  = true; return;
    case K_SHIFT: shiftActive = true; return;
    case K_ALT:   altActive   = true; return;
    case K_GUI:   pressGui();         return;
    case K_LAYER: pressLayer();       return;
  }

  pressedKey[r][c] = key;

  // space skips the sticky stuff, it leaves whatever i armed alone
  if (key != ' ') {
    applyModifiers();
    if (!layerLocked) layerActive = false;
  }

  Keyboard.press(key);
}

// letting go of a real key also clears my sticky mods
void onKeyRelease(int r, int c) {
  uint8_t key = pressedKey[r][c];
  pressedKey[r][c] = K_NONE;

  if (key == K_NONE) return;

  Keyboard.release(key);

  if (key != ' ') {
    releaseModifiers();
    clearModifiers();
  }
}

void loop() {

  for (int r = 0; r < 4; r++) {

    digitalWrite(rowPins[r], LOW);
    delayMicroseconds(30);

    for (int c = 0; c < 10; c++) {

      bool reading = (digitalRead(colPins[c]) == LOW);

      // ignore the change unless this key has been quiet long enough
      if (reading != keyState[r][c] &&
          millis() - lastChangeTime[r][c] > debounceDelay) {

        lastChangeTime[r][c] = millis();
        keyState[r][c] = reading;

        if (reading) onKeyPress(r, c);
        else         onKeyRelease(r, c);
      }
    }

    digitalWrite(rowPins[r], HIGH);
  }
}
