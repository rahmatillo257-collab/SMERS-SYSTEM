
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ======================================
// SMERS SYSTEM V4.0
// SMART MALL EMERGENCY RESPONSE SYSTEM
// ======================================

// BUTTONS
const int fireButton = 2;
const int resetButton = 3;

// MAIN ALARM
const int redLED = 13;
const int buzzer = 8;

// SECTOR FIRE LEDs
const int ledA = 10;
const int ledB = 11;

// SPRINKLER SIMULATION
const int sprinklerA = 9;
const int sprinklerB = 12;

// TEMPERATURE SENSORS
DHT sensorA(4, DHT22);
DHT sensorB(5, DHT22);

// SOUND SENSOR (WOKWI SIMULATION)
const int soundSensor = A0;
const int soundThreshold = 600;
const int soundReleaseThreshold = 550;

const unsigned long soundConfirmTime = 1000;
const unsigned long soundInterval = 100;
const unsigned long temperatureInterval = 2000;

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// FIRE ALARM STATES
bool manualAlarm = false;
bool alarmA = false;
bool alarmB = false;

// SECURITY ALARM STATES
bool securityAlarm = false;
bool soundPending = false;
bool soundArmed = true;
unsigned long soundStartedAt = 0;

// TEMPERATURE WARNING STATES
bool warningA = false;
bool warningB = false;

// BUTTON STATES
bool previousFire = HIGH;
bool previousReset = HIGH;

// SENSOR VALUES
float temperatureA = 0;
float temperatureB = 0;
bool sensorAReady = false;
bool sensorBReady = false;
int soundLevel = 0;

// TIMERS
unsigned long lastTempCheck = 0;
unsigned long lastSoundCheck = 0;
unsigned long lastSoundPrint = 0;

// LCD STATE
int previousLCDState = -1;

// ======================================
// FIRE NOTIFICATION
// ======================================

void sendEmergencyNotification(const char* location) {
  Serial.println("================================");
  Serial.println("SMERS EMERGENCY NOTIFICATION");
  Serial.println("FIRE DETECTED!");
  Serial.print("LOCATION: ");
  Serial.println(location);
  Serial.println("FIRE SERVICE: NOTIFIED (SIMULATION)");
  Serial.println("================================");
}

// ======================================
// SECURITY NOTIFICATION
// ======================================

void sendSecurityNotification() {
  Serial.println("================================");
  Serial.println("SMERS SECURITY ALERT!");
  Serial.println("SUSPICIOUS NOISE DETECTED");
  Serial.println("LOCATION: SHOPPING MALL");
  Serial.println("SECURITY TEAM: NOTIFIED (SIMULATION)");
  Serial.println("================================");
}

// ======================================
// SETUP
// ======================================

void setup() {
  pinMode(fireButton, INPUT_PULLUP);
  pinMode(resetButton, INPUT_PULLUP);

  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  pinMode(ledA, OUTPUT);
  pinMode(ledB, OUTPUT);

  pinMode(sprinklerA, OUTPUT);
  pinMode(sprinklerB, OUTPUT);

  Serial.begin(9600);

  sensorA.begin();
  sensorB.begin();

  lcd.init();
  lcd.backlight();

  Serial.println("================================");
  Serial.println("SMERS SYSTEM V4.0");
  Serial.println("SMART MALL EMERGENCY RESPONSE");
  Serial.println("STATUS: STARTING");
  Serial.println("================================");

  lcd.setCursor(0, 0);
  lcd.print("SMERS SYSTEM");
  lcd.setCursor(0, 1);
  lcd.print("STARTING...");
}

// ======================================
// TEMPERATURE MONITORING
// ======================================

void checkTemperatures() {
  float tempA = sensorA.readTemperature();
  float tempB = sensorB.readTemperature();

  if (isnan(tempA)) {
    sensorAReady = false;
    Serial.println("ERROR: SECTOR A SENSOR");
  } else {
    sensorAReady = true;
    temperatureA = tempA;

    Serial.print("SECTOR A: ");
    Serial.print(temperatureA);
    Serial.println(" C");

    bool newWarningA =
      temperatureA >= 40 && temperatureA < 60;

    if (newWarningA && !warningA) {
      Serial.println("HIGH TEMPERATURE WARNING!");
      Serial.println("LOCATION: SECTOR A");
    }

    warningA = newWarningA;

    if (temperatureA >= 60 && !alarmA) {
      alarmA = true;

      Serial.println("FIRE ALERT!");
      Serial.println("LOCATION: SECTOR A");
      Serial.println("SPRINKLER A: ACTIVATED");

      sendEmergencyNotification(
        "SECTOR A - SHOPPING AREA"
      );
    }
  }

  if (isnan(tempB)) {
    sensorBReady = false;
    Serial.println("ERROR: SECTOR B SENSOR");
  } else {
    sensorBReady = true;
    temperatureB = tempB;

    Serial.print("SECTOR B: ");
    Serial.print(temperatureB);
    Serial.println(" C");

    bool newWarningB =
      temperatureB >= 40 && temperatureB < 60;

    if (newWarningB && !warningB) {
      Serial.println("HIGH TEMPERATURE WARNING!");
      Serial.println("LOCATION: SECTOR B");
    }

    warningB = newWarningB;

    if (temperatureB >= 60 && !alarmB) {
      alarmB = true;

      Serial.println("FIRE ALERT!");
      Serial.println("LOCATION: SECTOR B");
      Serial.println("SPRINKLER B: ACTIVATED");

      sendEmergencyNotification(
        "SECTOR B - FOOD COURT"
      );
    }
  }
}

// ======================================
// SOUND SECURITY MONITORING
// ======================================

void checkSound(unsigned long now) {
  soundLevel = analogRead(soundSensor);

  if (now - lastSoundPrint >= 2000) {
    lastSoundPrint = now;

    Serial.print("SECURITY SOUND LEVEL: ");
    Serial.println(soundLevel);
  }

  // Re-arm only after sound becomes normal
  if (soundLevel <= soundReleaseThreshold) {
    soundArmed = true;
    soundPending = false;
    return;
  }

  if (!soundArmed || securityAlarm) {
    return;
  }

  // Sound must remain above threshold
  if (soundLevel >= soundThreshold) {
    if (!soundPending) {
      soundPending = true;
      soundStartedAt = now;
    }

    if (now - soundStartedAt >= soundConfirmTime) {
      securityAlarm = true;
      soundArmed = false;
      soundPending = false;

      sendSecurityNotification();
    }
  } else {
    soundPending = false;
  }
}

// ======================================
// RESET
// ======================================

void resetAlarms() {
  manualAlarm = false;
  securityAlarm = false;

  // Prevent immediate security reactivation
  soundPending = false;
  soundArmed =
    soundLevel <= soundReleaseThreshold;

  // Fire can be reset only with valid,
  // safe temperature readings
  if (sensorAReady && temperatureA < 60) {
    alarmA = false;
  }

  if (sensorBReady && temperatureB < 60) {
    alarmB = false;
  }

  previousLCDState = -1;

  Serial.println("================================");
  Serial.println("SMERS RESET REQUESTED");

  if (alarmA || alarmB) {
    Serial.println("FIRE ALARM STILL ACTIVE");
  } else {
    Serial.println("ACTIVE ALARMS CLEARED");
  }

  if (!soundArmed) {
    Serial.println("SECURITY WAITING FOR NORMAL SOUND");
  }

  Serial.println("================================");
}

// ======================================
// MAIN LOOP
// ======================================

void loop() {
  unsigned long now = millis();

  bool firePressed = digitalRead(fireButton);
  bool resetPressed = digitalRead(resetButton);

  // MANUAL FIRE BUTTON
  if (previousFire == HIGH && firePressed == LOW) {
    if (!manualAlarm) {
      manualAlarm = true;

      Serial.println("MANUAL FIRE ALERT!");
      Serial.println("STATUS: EMERGENCY");

      sendEmergencyNotification("MANUAL ALARM");
    }
  }

  // READ TEMPERATURES
  if (now - lastTempCheck >= temperatureInterval) {
    lastTempCheck = now;
    checkTemperatures();
  }

  // READ SOUND LEVEL
  if (now - lastSoundCheck >= soundInterval) {
    lastSoundCheck = now;
    checkSound(now);
  }

  // RESET BUTTON
  if (previousReset == HIGH && resetPressed == LOW) {
    resetAlarms();
  }

  previousFire = firePressed;
  previousReset = resetPressed;

  // ALARM PRIORITIES
  bool fireAlarm = manualAlarm || alarmA || alarmB;
  bool anyAlarm = fireAlarm || securityAlarm;

  // MAIN RED LED
  digitalWrite(redLED, anyAlarm ? HIGH : LOW);

  // SECTOR FIRE LEDs
  digitalWrite(ledA, alarmA ? HIGH : LOW);
  digitalWrite(ledB, alarmB ? HIGH : LOW);

  // SPRINKLER SIMULATION
  digitalWrite(sprinklerA, alarmA ? HIGH : LOW);
  digitalWrite(sprinklerB, alarmB ? HIGH : LOW);

  // BUZZER
  if (fireAlarm) {
    tone(buzzer, 1000);
  } else if (securityAlarm) {
    if ((now / 300) % 2 == 0) {
      tone(buzzer, 1500);
    } else {
      noTone(buzzer);
    }
  } else {
    noTone(buzzer);
  }

  updateLCD();

  delay(20);
}

// ======================================
// LCD DISPLAY
// ======================================

void updateLCD() {
  int currentState = 0;

  // FIRE PRIORITY
  if (alarmA && alarmB) {
    currentState = 3;
  } else if (alarmA) {
    currentState = 1;
  } else if (alarmB) {
    currentState = 2;
  } else if (manualAlarm) {
    currentState = 4;
  } else if (securityAlarm) {
    currentState = 8;
  } else if (!sensorAReady || !sensorBReady) {
    currentState = 9;
  } else if (warningA && warningB) {
    currentState = 7;
  } else if (warningA) {
    currentState = 5;
  } else if (warningB) {
    currentState = 6;
  }

  if (currentState != 0) {
    if (currentState == previousLCDState) {
      return;
    }

    previousLCDState = currentState;
    lcd.clear();

    switch (currentState) {
      case 1:
        lcd.setCursor(0, 0);
        lcd.print("FIRE ALERT!");
        lcd.setCursor(0, 1);
        lcd.print("SECTOR A");
        break;

      case 2:
        lcd.setCursor(0, 0);
        lcd.print("FIRE ALERT!");
        lcd.setCursor(0, 1);
        lcd.print("SECTOR B");
        break;

      case 3:
        lcd.setCursor(0, 0);
        lcd.print("FIRE ALERT!");
        lcd.setCursor(0, 1);
        lcd.print("SECTORS A + B");
        break;

      case 4:
        lcd.setCursor(0, 0);
        lcd.print("MANUAL ALARM!");
        lcd.setCursor(0, 1);
        lcd.print("EMERGENCY");
        break;

      case 5:
        lcd.setCursor(0, 0);
        lcd.print("HIGH TEMPERATURE");
        lcd.setCursor(0, 1);
        lcd.print("WARNING: SEC A");
        break;

      case 6:
        lcd.setCursor(0, 0);
        lcd.print("HIGH TEMPERATURE");
        lcd.setCursor(0, 1);
        lcd.print("WARNING: SEC B");
        break;

      case 7:
        lcd.setCursor(0, 0);
        lcd.print("HIGH TEMPERATURE");
        lcd.setCursor(0, 1);
        lcd.print("WARNING: A + B");
        break;

      case 8:
        lcd.setCursor(0, 0);
        lcd.print("SECURITY ALERT!");
        lcd.setCursor(0, 1);
        lcd.print("NOISE DETECTED");
        break;

      case 9:
        lcd.setCursor(0, 0);
        lcd.print("SENSOR ERROR!");
        lcd.setCursor(0, 1);
        lcd.print("CHECK DHT22");
        break;
    }

    return;
  }

  // NORMAL TEMPERATURE DISPLAY
  if (!sensorAReady || !sensorBReady) {
    return;
  }

  static float lastTempA = -999;
  static float lastTempB = -999;

  if (
    previousLCDState != 0 ||
    temperatureA != lastTempA ||
    temperatureB != lastTempB
  ) {
    previousLCDState = 0;

    lastTempA = temperatureA;
    lastTempB = temperatureB;

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("SECTOR A:");
    lcd.print(temperatureA, 1);
    lcd.print(" C");

    lcd.setCursor(0, 1);
    lcd.print("SECTOR B:");
    lcd.print(temperatureB, 1);
    lcd.print(" C");
  }
}
