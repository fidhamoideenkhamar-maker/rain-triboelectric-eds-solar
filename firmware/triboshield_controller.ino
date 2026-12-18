/*
 * TriboShield Solar — Dual-Mode All-Weather PV Overlay Controller
 * IDEABOX Project | UN SDG 7 & SDG 13
 * Author: Fidha PP (Semester 4, EEE, SSM Polytechnic College, Tirur)
 *
 * Function:
 *   Reads an optical rain sensor and an LDR to switch a 5 V DPDT relay
 *   providing electrical isolation between:
 *     - Pos A (HIGH/LOW per wiring): Monsoon DEG Raindrop Harvester
 *     - Pos B: Dry-Season EDS Electrostatic Dust Shield (15 Hz NE555 HV module)
 *
 * Safety Note:
 *   The HV boost module must remain current-limited via a 10 MOhm series
 *   resistor (< 0.2 mA max) and tested only under faculty supervision.
 */

// --- Pin Definitions (Arduino Uno / Nano compatible) ---
const int RAIN_SENSOR_PIN   = 2;   // Digital output from optical rain sensor (LOW = rain detected on most modules)
const int LDR_PIN           = A0;  // Analog input from LDR voltage divider
const int RELAY_DPDT_PIN    = 7;   // Controls 5 V DPDT mode isolation relay
const int EDS_ENABLE_PIN    = 8;   // Optional enable pin for NE555/IRF540N HV pulse stage
const int STATUS_LED_DEG    = 4;   // Green LED: Monsoon DEG Harvest Mode
const int STATUS_LED_EDS    = 5;   // Amber LED: Dry-Season EDS Dust-Repel Mode
const int BUTTON_MANUAL_EDS = 3;   // Pushbutton to manually trigger 15 s EDS lab test

// --- Calibration & Timing Parameters ---
const int   LDR_DAYLIGHT_THRESHOLD = 400;     // Adjust after baseline lab calibration (0-1023)
const unsigned long EDS_PULSE_DURATION_MS = 15000UL;  // 15 s electrostatic cleaning target
const unsigned long EDS_COOLDOWN_MS       = 300000UL; // 5 min minimum cooldown between auto pulses
const unsigned long DEBOUNCE_DELAY_MS     = 500UL;

// --- State Tracking ---
enum SystemMode {
  MODE_DEG_HARVEST,   // Pos A: Rain active -> harvest droplet spikes
  MODE_EDS_CLEANING,  // Pos B: Dry + dust-repel pulse active (15 s max)
  MODE_IDLE_MONITOR   // Dry standby (relay safe in DEG/isolated position)
};

SystemMode currentMode = MODE_IDLE_MONITOR;
unsigned long edsStartTime   = 0;
unsigned long lastEdsRunTime = 0;

void setup() {
  Serial.begin(9600);

  pinMode(RAIN_SENSOR_PIN, INPUT);
  pinMode(BUTTON_MANUAL_EDS, INPUT_PULLUP);
  pinMode(RELAY_DPDT_PIN, OUTPUT);
  pinMode(EDS_ENABLE_PIN, OUTPUT);
  pinMode(STATUS_LED_DEG, OUTPUT);
  pinMode(STATUS_LED_EDS, OUTPUT);

  // Safe startup state: HV disabled, relay in DEG harvest / isolated position
  setSafeHarvestState();

  Serial.println("===================================================");
  Serial.println("TriboShield Solar Dual-Mode Controller Initialized");
  Serial.println("Mode,RainDetected,LDR_Raw,EDS_Active");
  Serial.println("===================================================");
}

void loop() {
  bool rainDetected = (digitalRead(RAIN_SENSOR_PIN) == LOW);
  int  ldrValue     = analogRead(LDR_PIN);
  bool isDaylight   = (ldrValue >= LDR_DAYLIGHT_THRESHOLD);
  bool manualTrigger = (digitalRead(BUTTON_MANUAL_EDS) == LOW);

  unsigned long now = millis();

  // --- Immediate Safety Override: Rain always forces DEG Harvest Mode ---
  if (rainDetected) {
    currentMode = MODE_DEG_HARVEST;
    setSafeHarvestState();
    logTelemetry("DEG_HARVEST", rainDetected, ldrValue, false);
    delay(DEBOUNCE_DELAY_MS);
    return;
  }

  // --- Handle Active 15 s EDS Dust-Repel Cycle ---
  if (currentMode == MODE_EDS_CLEANING) {
    if (now - edsStartTime >= EDS_PULSE_DURATION_MS) {
      // Pulse complete: disable HV and return relay to safe position
      setSafeHarvestState();
      currentMode = MODE_IDLE_MONITOR;
      lastEdsRunTime = now;
      Serial.println("# EDS 15 s pulse complete -> returning to standby.");
    } else {
      logTelemetry("EDS_CLEANING", rainDetected, ldrValue, true);
    }
    delay(DEBOUNCE_DELAY_MS);
    return;
  }

  // --- Trigger EDS Cycle (Manual Lab Test or Dry Daylight Cooldown Elapsed) ---
  bool cooldownElapsed = (lastEdsRunTime == 0) || (now - lastEdsRunTime >= EDS_COOLDOWN_MS);

  if (manualTrigger || (isDaylight && cooldownElapsed)) {
    currentMode = MODE_EDS_CLEANING;
    edsStartTime = now;
    enableEdsCleaningMode();
    Serial.println("# Starting 15 s EDS electrostatic dust-repel pulse...");
    logTelemetry("EDS_CLEANING", rainDetected, ldrValue, true);
  } else {
    currentMode = MODE_IDLE_MONITOR;
    setSafeHarvestState();
    logTelemetry("IDLE_MONITOR", rainDetected, ldrValue, false);
  }

  delay(DEBOUNCE_DELAY_MS);
}

void setSafeHarvestState() {
  // Disable HV stage BEFORE switching relay to prevent arcing
  digitalWrite(EDS_ENABLE_PIN, LOW);
  delay(20);
  digitalWrite(RELAY_DPDT_PIN, LOW);  // Pos A: DEG Harvester (UF4007 + 10 uF / 400 V Cap)
  digitalWrite(STATUS_LED_DEG, HIGH);
  digitalWrite(STATUS_LED_EDS, LOW);
}

void enableEdsCleaningMode() {
  // Switch relay to Pos B FIRST, then enable 15 Hz HV pulse driver
  digitalWrite(RELAY_DPDT_PIN, HIGH); // Pos B: EDS Electrostatic Grid
  digitalWrite(STATUS_LED_DEG, LOW);
  digitalWrite(STATUS_LED_EDS, HIGH);
  delay(20);
  digitalWrite(EDS_ENABLE_PIN, HIGH);
}

void logTelemetry(const char* modeName, bool rain, int ldr, bool edsActive) {
  Serial.print(modeName);
  Serial.print(",");
  Serial.print(rain ? 1 : 0);
  Serial.print(",");
  Serial.print(ldr);
  Serial.print(",");
  Serial.println(edsActive ? 1 : 0);
}
