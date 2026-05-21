/*
 * Guardian Health Monitor - Wokwi Simulator Version
 * See SETUP_WOKWI.md for complete setup instructions
 */

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// Configuration - UPDATE THESE
const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* thingspeak_api_key = "CLR51BQGM0F293JO";  // Get from ThingSpeak dashboard

// ML Backend Configuration
const bool USE_ML_BACKEND = true;  // Set to true to use real ML model via backend
const char* ml_backend_url = "http://localhost:5000/infer";  // Backend server URL

// Sensor simulation state
float heart_rate = 72.0;
float hrv = 45.0;
float voice_stress = 0.2;
float blink_rate = 18.0;
float fatigue = 0.3;
float motion = 0.1;
unsigned long last_update = 0;
unsigned long last_thingspeak = 0;

// Alert states: 0=Normal, 1=Fatigued, 2=Stressed, 3=Critical
int alert_state = 0;

// Pin definitions (Wokwi compatible)
#define LED_PIN 2
#define BUTTON_PIN 0
#define BUZZER_PIN 4

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  
  Serial.println("\n=== Guardian Health Monitor (Wokwi) ===");
  
  // Connect to WiFi (Wokwi provides guest network)
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nWiFi connection failed - continuing with simulation");
  }
  
  Serial.println("System initialized. Monitoring health metrics...");
}

void simulateSensors() {
  static float time = 0;
  time += 0.2;
  
  // Realistic heart rate variation
  float circadian = sin(time * 0.05) * 5;
  heart_rate = 72 + circadian + sin(time * 0.8) * 3 + random(-20, 20) / 10.0;
  hrv = 45 + sin(time * 0.7) * 8 - voice_stress * 10;
  
  // Stress spikes
  if (random(100) > 92) {
    voice_stress = min(1.0, voice_stress + 0.3);
  } else {
    voice_stress *= 0.98;
  }
  
  // Fatigue accumulation
  if (random(100) > 95) {
    fatigue = min(1.0, fatigue + 0.2);
  } else {
    fatigue *= 0.995;
  }
  
  blink_rate = 18 - fatigue * 8 + random(-20, 20) / 10.0;
  motion = min(1.0, voice_stress * 0.5 + random(0, 20) / 100.0);
  
  // Clamp values to realistic ranges
  heart_rate = constrain(heart_rate, 50, 120);
  hrv = constrain(hrv, 20, 80);
  voice_stress = constrain(voice_stress, 0, 1);
  blink_rate = constrain(blink_rate, 5, 25);
  fatigue = constrain(fatigue, 0, 1);
  motion = constrain(motion, 0, 1);
}

// Run inference using ML backend or heuristic fallback
int runInference() {
  if (USE_ML_BACKEND && WiFi.status() == WL_CONNECTED) {
    // Try to use real ML model via backend
    int result = runInferenceBackend();
    if (result >= 0) {
      return result;  // Successfully got result from backend
    }
    // Fall through to heuristic if backend fails
    Serial.println("ML backend unavailable, using heuristic fallback");
  }
  
  // Heuristic fallback (same as before)
  return runInferenceHeuristic();
}

// Heuristic-based inference (fallback)
int runInferenceHeuristic() {
  // Normalize features (same as firmware)
  float hr_norm = (heart_rate - 40) / 120.0;
  float hrv_norm = (hrv - 10) / 110.0;
  float blink_norm = (blink_rate - 5) / 35.0;
  
  // Heuristic logits (approximates trained model)
  float logits[4];
  logits[0] = 1.2 - fatigue * 0.8 - voice_stress * 0.6 - motion * 0.5;  // Normal
  logits[1] = fatigue * 1.4 + (1 - blink_norm) * 0.6;  // Fatigued
  logits[2] = voice_stress * 1.5 + (1 - hrv_norm) * 0.8;  // Stressed
  logits[3] = motion * 1.2 + hr_norm * 0.8 + (1 - hrv_norm) * 0.6;  // Critical
  
  // Softmax
  float exp_sum = 0;
  float exp_vals[4];
  for (int i = 0; i < 4; i++) {
    exp_vals[i] = exp(logits[i]);
    exp_sum += exp_vals[i];
  }
  
  float probs[4];
  int winner = 0;
  for (int i = 0; i < 4; i++) {
    probs[i] = exp_vals[i] / exp_sum;
    if (probs[i] > probs[winner]) winner = i;
  }
  
  // Log probabilities
  Serial.printf("Probs: Normal=%.2f, Fatigued=%.2f, Stressed=%.2f, Critical=%.2f\n",
                probs[0], probs[1], probs[2], probs[3]);
  
  return winner;
}

// Run inference using ML backend server
int runInferenceBackend() {
  HTTPClient http;
  
  // Prepare feature vector (16 features matching firmware)
  float hr_norm = (heart_rate - 40) / 120.0;
  float hrv_norm = (hrv - 10) / 110.0;
  float blink_norm = (blink_rate - 5) / 35.0;
  
  // Build JSON payload
  String jsonPayload = "{\"project\":\"health_monitor\",\"features\":[";
  jsonPayload += String(hr_norm, 6) + ",";
  jsonPayload += String(hrv_norm, 6) + ",";
  jsonPayload += String(voice_stress, 6) + ",";
  jsonPayload += String(blink_norm, 6) + ",";
  jsonPayload += String(fatigue, 6) + ",";
  jsonPayload += String(motion, 6);
  // Pad to 16 features
  for (int i = 6; i < 16; i++) {
    jsonPayload += "," + String(fatigue, 6);
  }
  jsonPayload += "]}";
  
  http.begin(ml_backend_url);
  http.addHeader("Content-Type", "application/json");
  int httpCode = http.POST(jsonPayload);
  
  if (httpCode == 200) {
    String response = http.getString();
    http.end();
    
    // Parse JSON response (simple parsing - in production use ArduinoJson)
    int winnerIdx = response.indexOf("\"winning_index\":");
    if (winnerIdx >= 0) {
      int start = response.indexOf(":", winnerIdx) + 1;
      int end = response.indexOf(",", start);
      if (end < 0) end = response.indexOf("}", start);
      String winnerStr = response.substring(start, end);
      int winner = winnerStr.toInt();
      
      Serial.printf("ML Backend result: %d (using real TinyML model)\n", winner);
      return winner;
    }
  } else {
    Serial.printf("ML backend request failed: %d\n", httpCode);
    http.end();
  }
  
  return -1;  // Indicate failure
}

void updateAlerts(int state) {
  alert_state = state;
  
  // LED indicator
  if (state == 0) {
    digitalWrite(LED_PIN, LOW);  // Normal = off
  } else if (state == 3) {
    digitalWrite(LED_PIN, HIGH);  // Critical = on
  } else {
    // Blink for Fatigued/Stressed
    static unsigned long last_blink = 0;
    if (millis() - last_blink > 500) {
      digitalWrite(LED_PIN, !digitalRead(LED_PIN));
      last_blink = millis();
    }
  }
  
  // Buzzer (simple tone for critical)
  if (state == 3) {
    tone(BUZZER_PIN, 1000, 100);
  }
}

void sendToThingSpeak() {
  if (WiFi.status() != WL_CONNECTED) {
    return;
  }
  
  if (strlen(thingspeak_api_key) == 0 || strcmp(thingspeak_api_key, "YOUR_THINGSPEAK_API_KEY") == 0) {
    Serial.println("ThingSpeak API key not configured - skipping upload");
    return;
  }
  
  HTTPClient http;
  String url = "https://api.thingspeak.com/update?api_key=" + String(thingspeak_api_key);
  url += "&field1=" + String(heart_rate, 2);
  url += "&field2=" + String(hrv, 2);
  url += "&field3=" + String(voice_stress, 2);
  url += "&field4=" + String(blink_rate, 2);
  url += "&field5=" + String(fatigue, 2);
  url += "&field6=" + String(alert_state);
  
  http.begin(url);
  int httpCode = http.GET();
  
  if (httpCode == 200) {
    Serial.println("ThingSpeak update successful");
  } else {
    Serial.printf("ThingSpeak update failed: %d\n", httpCode);
  }
  
  http.end();
}

void loop() {
  unsigned long now = millis();
  
  // Simulate sensors every 200ms
  if (now - last_update >= 200) {
    simulateSensors();
    last_update = now;
    
    // Run inference
    int state = runInference();
    updateAlerts(state);
    
    // Print sensor readings
    Serial.printf("HR: %.1f bpm | HRV: %.1f ms | Voice: %.2f | Blink: %.1f/min | Fatigue: %.2f | State: %d\n",
                  heart_rate, hrv, voice_stress, blink_rate, fatigue, state);
  }
  
  // Send to ThingSpeak every 15 seconds (free tier limit)
  if (now - last_thingspeak >= 15000) {
    sendToThingSpeak();
    last_thingspeak = now;
  }
  
  // Check consent button (inverted logic with pull-up)
  bool consent = !digitalRead(BUTTON_PIN);
  if (consent) {
    Serial.println("User consent granted - data sharing enabled");
  }
  
  delay(50);
}

