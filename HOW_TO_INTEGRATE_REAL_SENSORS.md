# How to Integrate Real Sensors - Health Monitor

## Overview

This guide explains how to connect real hardware sensors to replace the simulated sensor data.

## Required Hardware

### Core Components
- **ESP32-S3** development board
- **USB cable** for programming and power
- **Breadboard** and jumper wires

### Sensors
1. **Heart Rate & HRV Sensor**
   - **Recommended**: MAX30102 Pulse Oximeter
   - **Alternative**: AD8232 ECG module
   - **Interface**: I2C (MAX30102) or Analog (AD8232)

2. **Voice Stress Sensor**
   - **Recommended**: MAX9814 Electret Microphone Amplifier
   - **Alternative**: INMP441 I2S Digital Microphone
   - **Interface**: Analog or I2S

3. **Blink Rate Sensor**
   - **Recommended**: ESP32-CAM with face detection
   - **Alternative**: IR proximity sensor near eye
   - **Interface**: Camera (ESP32-CAM) or Digital GPIO

4. **Fatigue Detection**
   - **Recommended**: Combination of above sensors
   - **Alternative**: IMU (MPU6050) for head movement
   - **Interface**: I2C

5. **Motion Activity**
   - **Recommended**: MPU6050 6-axis IMU
   - **Alternative**: ADXL345 Accelerometer
   - **Interface**: I2C

### Output Components
- **LED** (built-in on ESP32 or external)
- **Buzzer** (piezo buzzer)
- **Button** (for user consent)

## Wiring Diagram

### MAX30102 (Heart Rate/HRV) - I2C
```
ESP32-S3    MAX30102
--------    -------
3.3V    ->  VIN
GND     ->  GND
GPIO21  ->  SDA
GPIO22  ->  SCL
```

### MAX9814 (Voice/Microphone) - Analog
```
ESP32-S3    MAX9814
--------    -------
3.3V    ->  VDD
GND     ->  GND
GPIO34  ->  OUT (ADC1_CH6)
```

### MPU6050 (Motion/IMU) - I2C
```
ESP32-S3    MPU6050
--------    -------
3.3V    ->  VCC
GND     ->  GND
GPIO21  ->  SDA
GPIO22  ->  SCL
```

### Buzzer
```
ESP32-S3    Buzzer
--------    -------
GPIO4   ->  Positive
GND     ->  Negative
```

### Button (with pull-up)
```
ESP32-S3    Button
--------    -------
GPIO0   ->  One terminal
GND     ->  Other terminal (when pressed)
```

## Code Modifications

### Step 1: Disable Sensor Simulation

In `firmware/main/Kconfig.projbuild` or via `idf.py menuconfig`:
```
Guardian Monitor
  [ ] Enable synthetic sensor simulation
```

Or in code, set:
```cpp
#define CONFIG_GUARDIAN_SENSOR_SIMULATION 0
```

### Step 2: Add Sensor Libraries

Add to `firmware/main/CMakeLists.txt`:
```cmake
idf_component_register(
    SRCS "sensors.cpp" "main.cpp" ...
    INCLUDE_DIRS "."
    REQUIRES driver i2c driver adc
)
```

### Step 3: Implement Real Sensor Reading

Create/update `firmware/main/sensors.cpp`:

```cpp
#include "sensors.hpp"
#include "driver/i2c_master.h"
#include "driver/adc.h"

// MAX30102 Heart Rate Sensor
float readHeartRate() {
    // I2C communication with MAX30102
    // Read FIFO data, calculate heart rate
    // Return BPM value
}

float readHRV() {
    // Calculate HRV from RR intervals
    // Return milliseconds
}

// MAX9814 Microphone
float readVoiceStress() {
    // Read ADC value from GPIO34
    // Analyze frequency/amplitude
    // Return stress score 0.0-1.0
}

// ESP32-CAM or IR sensor
float readBlinkRate() {
    // Detect eye blinks
    // Count blinks per minute
    // Return blinks/min
}

// MPU6050 IMU
float readMotionActivity() {
    // Read accelerometer/gyro
    // Calculate activity level
    // Return 0.0-1.0
}
```

### Step 4: Update Sensor Reading Function

In `firmware/main/main.cpp`, replace simulation with real readings:

```cpp
SensorReadings readSensors() {
    SensorReadings readings;
    
    readings.heart_rate_bpm = readHeartRate();
    readings.heart_rate_variability = readHRV();
    readings.voice_stress_score = readVoiceStress();
    readings.blink_rate = readBlinkRate();
    readings.facial_fatigue_score = calculateFatigue(readings);
    readings.imu_motion_score = readMotionActivity();
    
    return readings;
}
```

## Calibration

### Heart Rate Sensor
1. Place sensor on fingertip or earlobe
2. Wait 10-15 seconds for stable reading
3. Adjust threshold values in code if needed

### Microphone
1. Test in quiet environment
2. Adjust gain/amplification
3. Set baseline noise level

### Blink Detection
1. Position sensor/camera correctly
2. Adjust detection threshold
3. Test with different users

## Testing

### Step 1: Build and Flash
```bash
cd firmware
idf.py build
idf.py flash monitor
```

### Step 2: Monitor Serial Output
```bash
# Should see real sensor values
HR: 72.5 bpm | HRV: 45.2 ms | Voice: 0.18 | ...
```

### Step 3: Verify ML Inference
- Check that classification changes with sensor data
- Verify alerts trigger correctly
- Test ThingSpeak upload

## Troubleshooting

### "Sensor not detected"
- ✅ Check wiring connections
- ✅ Verify I2C address (scan with `i2c_scanner`)
- ✅ Check power supply (3.3V stable)

### "Readings unstable"
- ✅ Add filtering/averaging in code
- ✅ Check for electrical interference
- ✅ Verify sensor placement

### "ADC readings incorrect"
- ✅ ESP32-S3 ADC is 12-bit (0-4095)
- ✅ Scale to expected range
- ✅ Check reference voltage

## Safety Considerations

- **Medical Disclaimer**: This is not a medical device
- **Data Privacy**: Ensure user consent before collecting biometric data
- **Power**: Use proper power supply, avoid USB power issues
- **Calibration**: Regularly calibrate sensors for accuracy

## Next Steps

1. Test each sensor individually
2. Integrate all sensors together
3. Calibrate for your use case
4. Deploy to production environment

