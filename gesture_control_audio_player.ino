#include <Wire.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>
#include <MPU6050.h>

#define DFPLAYER_RX 10
#define DFPLAYER_TX 11a
#define MPU_ADDR 0x68

SoftwareSerial dfSerial(DFPLAYER_RX, DFPLAYER_TX);
DFRobotDFPlayerMini player;

MPU6050 mpu;
struct SystemState {
  bool isPlaying = false;
  uint8_t volume = 20;
  unsigned long lastGestureTime = 0;
} state;

struct Config {
  const int16_t RIGHT_TILT_THRESHOLD = 14000;
  const int16_t LEFT_TILT_THRESHOLD = -14000;
  const int16_t UP_TILT_THRESHOLD = 16000;
  const int16_t NEUTRAL_ZONE = 3000;
  const unsigned long GESTURE_DEBOUNCE_MS = 1000;
  const unsigned long LOOP_DELAY_MS = 50;
} config;

enum Gesture {
  NONE,
  NEXT_SONG,
  PREV_SONG,
  TOGGLE_PLAY
};

void setup() {
  Serial.begin(9600);
  Serial.println(F("Gesture MP3 Player - Starting..."));
  
  Wire.begin();
  
  if (!initMPU()) {
    Serial.println(F("FATAL: MPU6050 initialization failed!"));
    while (1) {
      digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
      delay(200);
    }
  }
  
  if (!initDFPlayer()) {
    Serial.println(F("FATAL: DFPlayer initialization failed!"));
    while (1) {
      digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
      delay(500);
    }
  }
  
  player.volume(state.volume);
  
  player.play(1);
  state.isPlaying = true;
  
  Serial.println(F("System Ready - Waiting for gestures"));
  Serial.println(F("Commands: RIGHT=Next, LEFT=Previous, UP=Play/Pause"));
}

void loop() {
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);
  
  Gesture detectedGesture = detectGesture(ax, ay);
  
  if (detectedGesture != NONE) {
    executeGesture(detectedGesture);
  }
  
  printDebugInfo(ax, ay, detectedGesture);
  
  delay(config.LOOP_DELAY_MS);
}

bool initMPU() {
  Serial.print(F("Initializing MPU6050... "));
  
  mpu.initialize();
  
  if (!mpu.testConnection()) {
    Serial.println(F("FAILED"));
    return false;
  }
  Serial.println(F("OK"));
  return true;
}

bool initDFPlayer() {
  Serial.print(F("Initializing DFPlayer... "));
  
  dfSerial.begin(9600);
  
  if (!player.begin(dfSerial)) {
    Serial.println(F("FAILED"));
    return false;
  }
  
  player.volume(state.volume);

  Serial.println(F("OK"));
  return true;
}

Gesture detectGesture(int16_t ax, int16_t ay) {
  unsigned long now = millis();
  if (now - state.lastGestureTime < config.GESTURE_DEBOUNCE_MS) {
    return NONE;
  }
  
  if (abs(ax) < config.NEUTRAL_ZONE && abs(ay) < config.NEUTRAL_ZONE) {
    return NONE;
  }
  
  if (ay > config.UP_TILT_THRESHOLD) {
    return TOGGLE_PLAY;
  }
  
  if (ax > config.RIGHT_TILT_THRESHOLD) {
    return NEXT_SONG;
  }
  
  if (ax < config.LEFT_TILT_THRESHOLD) {
    return PREV_SONG;
  }
  
  return NONE;
}

void executeGesture(Gesture gesture) {
  state.lastGestureTime = millis();
  
  switch (gesture) {
    case NEXT_SONG:
      Serial.println(F("🎵 GESTURE: Next Song"));
      nextSong();
      break;
      
    case PREV_SONG:
      Serial.println(F("🎵 GESTURE: Previous Song"));
      prevSong();
      break;
      
    case TOGGLE_PLAY:
      Serial.println(F("🎵 GESTURE: Play/Pause"));
      togglePlayPause();
      break;
      
    default:
      break;
  }
}

void nextSong() {
  player.next();
  state.isPlaying = true;
}

void prevSong() {
  player.previous();
  state.isPlaying = true;
}

// Toggle play/pause
void togglePlayPause() {
  if (state.isPlaying) {
    player.pause();
    state.isPlaying = false;
    Serial.println(F("Paused"));
  } else {
    player.start();
    state.isPlaying = true;
    Serial.println(F("Playing"));
  }
}

void printDebugInfo(int16_t ax, int16_t ay, Gesture gesture) {
  static unsigned long lastDebugPrint = 0;
  
  if (millis() - lastDebugPrint > 500) {
    Serial.print(F("Accel - X:"));
    Serial.print(ax);
    Serial.print(F(" Y:"));
    Serial.print(ay);
    
    if (gesture != NONE) {
      Serial.print(F(" [GESTURE]"));
    }
    
    Serial.print(F(" Status: "));
    Serial.println(state.isPlaying ? F("Playing") : F("Paused"));
    
    lastDebugPrint = millis();
  }
}

void checkSerialCommands() {
  if (Serial.available()) {
    char cmd = Serial.read();
    switch (cmd) {
      case 'n': case 'N':
        nextSong();
        break;
      case 'p': case 'P':
        prevSong();
        break;
      case ' ':
        togglePlayPause();
        break;
      case '+':
        player.volumeUp();
        state.volume = min(30, state.volume + 1);
        Serial.print(F("Volume: "));
        Serial.println(state.volume);
        break;
      case '-':
        player.volumeDown();
        state.volume = max(0, state.volume - 1);
        Serial.print(F("Volume: "));
        Serial.println(state.volume);
        break;
      default:
        Serial.println(F("Commands: n=next, p=prev, space=play/pause, +/-=volume"));
        break;
    }
  }
}