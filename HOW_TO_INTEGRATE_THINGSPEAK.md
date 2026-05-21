# How to Integrate ThingSpeak - Health Monitor

## Overview

ThingSpeak is a cloud platform for IoT data visualization. This guide shows how to set up ThingSpeak for the Health Monitor project.

## Step 1: Create ThingSpeak Account

1. Go to https://thingspeak.com
2. Click **"Sign Up"** (free account)
3. Complete registration and verify email

## Step 2: Create a New Channel

1. After logging in, click **"Channels"** → **"My Channels"**
2. Click **"New Channel"**
3. Fill in channel details:
   - **Name**: `Health Monitor`
   - **Description**: `Health and fatigue monitoring system`

## Step 3: Configure Fields

Configure **6 fields** for your data:

| Field Number | Field Name | Description | Type |
|--------------|------------|-------------|------|
| **Field 1** | Heart Rate | Heart rate in BPM | Numeric |
| **Field 2** | HRV | Heart rate variability in ms | Numeric |
| **Field 3** | Voice Stress | Voice stress score (0-1) | Numeric |
| **Field 4** | Blink Rate | Blinks per minute | Numeric |
| **Field 5** | Fatigue | Fatigue score (0-1) | Numeric |
| **Field 6** | Alert State | State: 0=Normal, 1=Fatigued, 2=Stressed, 3=Critical | Numeric |

**To configure:**
1. Check **"Field 1"** checkbox
2. Enter **"Heart Rate"** as the name
3. Repeat for all 6 fields
4. Click **"Save Channel"**

## Step 4: Get API Keys

1. Go to your channel page
2. Click **"API Keys"** tab
3. Copy the **"Write API Key"** (you'll need this)
4. **Note**: Read API Key is for reading data (optional)

## Step 5: Configure Code

### For Wokwi Simulation

In `wokwi/guardian_wokwi.ino`, update:
```cpp
const char* thingspeak_api_key = "YOUR_WRITE_API_KEY_HERE";
```

### For Firmware

1. Run `idf.py menuconfig`
2. Navigate to: `Guardian Monitor` → `Use ThingSpeak cloud platform`
3. Enable **"Use ThingSpeak cloud platform"**
4. Enter your **"ThingSpeak Write API Key"**
5. Save and exit

Or edit `firmware/sdkconfig`:
```
CONFIG_GUARDIAN_USE_THINGSPEAK=y
CONFIG_GUARDIAN_THINGSPEAK_API_KEY="YOUR_WRITE_API_KEY_HERE"
```

## Step 6: Set Up Charts

### Chart 1: Heart Rate (Field 1)

1. Go to your channel page
2. Click **"Add Visualizations"** → **"Add Widget"**
3. Select **"Line Chart"**
4. Configure:
   - **Name**: `Heart Rate`
   - **Field**: Select **"Field 1"**
   - **Y-axis Label**: `BPM`
   - **Y-axis Min**: `40`
   - **Y-axis Max**: `120`
   - **Line Color**: Red
5. Click **"Save"**

### Chart 2: Heart Rate Variability (Field 2)

1. Add another **"Line Chart"**
2. Configure:
   - **Name**: `HRV`
   - **Field**: Select **"Field 2"**
   - **Y-axis Label**: `ms`
   - **Y-axis Min**: `20`
   - **Y-axis Max**: `80`
   - **Line Color**: Blue
3. Click **"Save"**

### Chart 3: Voice Stress (Field 3)

1. Add **"Line Chart"**
2. Configure:
   - **Name**: `Voice Stress`
   - **Field**: Select **"Field 3"**
   - **Y-axis Label**: `Score`
   - **Y-axis Min**: `0`
   - **Y-axis Max**: `1.0`
   - **Line Color**: Orange
3. Click **"Save"**

### Chart 4: Blink Rate (Field 4)

1. Add **"Line Chart"**
2. Configure:
   - **Name**: `Blink Rate`
   - **Field**: Select **"Field 4"**
   - **Y-axis Label**: `Blinks/min`
   - **Y-axis Min**: `0`
   - **Y-axis Max**: `40`
   - **Line Color**: Green
3. Click **"Save"**

### Chart 5: Fatigue (Field 5)

1. Add **"Line Chart"**
2. Configure:
   - **Name**: `Fatigue Score`
   - **Field**: Select **"Field 5"**
   - **Y-axis Label**: `Score`
   - **Y-axis Min**: `0`
   - **Y-axis Max**: `1.0`
   - **Line Color**: Purple
3. Click **"Save"**

### Chart 6: Alert State (Field 6)

1. Add **"Line Chart"** or **"Gauge"**
2. For Line Chart:
   - **Name**: `Alert State`
   - **Field**: Select **"Field 6"**
   - **Y-axis Label**: `State`
   - **Y-axis Min**: `0`
   - **Y-axis Max**: `3`
   - **Line Color**: Red
   - **Legend**: 
     - 0 = Normal
     - 1 = Fatigued
     - 2 = Stressed
     - 3 = Critical
3. Click **"Save"**

## Step 7: Test Data Upload

### From Wokwi

1. Upload code to Wokwi
2. Run simulation
3. Check Serial Monitor for: `ThingSpeak update successful`
4. Refresh ThingSpeak channel page
5. You should see data appearing in charts

### From Firmware

1. Flash firmware to ESP32-S3
2. Monitor serial output
3. Check ThingSpeak channel for updates

## Step 8: View Real-Time Data

1. Go to your ThingSpeak channel
2. Charts update automatically every 15 seconds (free tier limit)
3. Use **"Private View"** for personal monitoring
4. Use **"Public View"** to share (optional)

## ThingSpeak Free Tier Limits

- **Update Rate**: 15 seconds between updates (minimum)
- **Data Retention**: 1 year
- **Channels**: Unlimited
- **Fields per Channel**: 8 fields

## Advanced: Custom Dashboard

1. Click **"Apps"** → **"ThingView"**
2. Create custom dashboard layout
3. Add multiple charts/widgets
4. Customize colors and layout
5. Share dashboard URL

## Troubleshooting

### "ThingSpeak update failed"
- ✅ Verify API key is correct (Write API Key, not Read)
- ✅ Check channel is active (not paused)
- ✅ Verify internet connection
- ✅ Free tier: Wait 15 seconds between updates

### "No data appearing"
- ✅ Check Serial Monitor for upload status
- ✅ Verify field numbers match (Field 1-6)
- ✅ Refresh ThingSpeak page
- ✅ Check channel is not in private mode (if testing)

### "Charts not updating"
- ✅ ThingSpeak free tier updates every 15 seconds minimum
- ✅ Verify data is being sent (check Serial Monitor)
- ✅ Clear browser cache and refresh

## Data Field Mapping Reference

| Code Field | ThingSpeak Field | Description |
|------------|------------------|-------------|
| `heart_rate` | Field 1 | Heart rate in BPM |
| `hrv` | Field 2 | Heart rate variability in ms |
| `voice_stress` | Field 3 | Voice stress score (0-1) |
| `blink_rate` | Field 4 | Blinks per minute |
| `fatigue` | Field 5 | Fatigue score (0-1) |
| `alert_state` | Field 6 | 0=Normal, 1=Fatigued, 2=Stressed, 3=Critical |

## Next Steps

1. Set up alerts in ThingSpeak (if needed)
2. Create custom visualizations
3. Share dashboard with team (optional)
4. Monitor data trends over time

