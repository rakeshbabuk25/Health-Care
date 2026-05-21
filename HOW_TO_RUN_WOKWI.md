# How to Run on Wokwi - Health Monitor

## Prerequisites

- Wokwi account (free at https://wokwi.com)
- Python 3.8+ installed (for ML backend server)
- Internet connection

## Step 1: Start ML Backend Server (Required for Real ML)

The Wokwi simulator uses a Python backend server for real TinyML model inference.

**Open a terminal and run:**
```bash
cd health_monitor/wokwi
python ml_backend_server.py
```

**Expected Output:**
```
============================================================
TinyML Backend Server for Wokwi
============================================================
Models loaded: 7
Available projects: ['health_monitor', ...] (and other projects)
Server starting on http://localhost:5000
```

**Keep this running** - Wokwi needs it to use real ML models.

**Note**: The ML backend server is located in this project's `wokwi/` folder. It serves models for all projects in the workspace.

## Step 2: Open Wokwi

1. Go to https://wokwi.com
2. Sign in or create a free account
3. Click **"New Project"** or **"Create New"**

## Step 3: Select ESP32 Board

1. In the project creation dialog, select **"ESP32"**
2. Click **"Create"**

## Step 4: Upload Code

1. **Delete the default code** in the editor
2. Open `health_monitor/wokwi/guardian_wokwi.ino` in your editor
3. **Copy all the code** (Ctrl+A, Ctrl+C)
4. **Paste into Wokwi editor** (Ctrl+V)

## Step 5: Configure ThingSpeak API Key

1. In the code, find this line:
   ```cpp
   const char* thingspeak_api_key = "CLR51BQGM0F293JO";
   ```
2. **Replace with your ThingSpeak Write API Key** (see ThingSpeak setup guide)

## Step 6: Configure ML Backend URL

The code is already configured to use:
```cpp
const char* ml_backend_url = "http://localhost:5000/infer";
```

**Important**: For Wokwi to access your local backend:
- You need to use a tunneling service like **ngrok** or **localtunnel**
- Or use Wokwi's network features if available

**Option A: Use ngrok (Recommended)**
```bash
# Install ngrok: https://ngrok.com/download
ngrok http 5000
# Copy the HTTPS URL (e.g., https://abc123.ngrok.io)
# Update ml_backend_url in the code
```

**Option B: Disable ML Backend (Use Heuristic)**
```cpp
const bool USE_ML_BACKEND = false;  // Change to false
```

## Step 7: Add Components (Optional)

Wokwi automatically provides:
- ✅ WiFi connection (Wokwi-GUEST network)
- ✅ Serial Monitor
- ✅ LED on pin 2
- ✅ Button on pin 0
- ✅ Buzzer on pin 4

No additional components needed for simulation.

## Step 8: Run Simulation

1. Click the **green "Play" button** (▶) or press `F1`
2. Wait for "Connecting to WiFi..." message
3. Open **Serial Monitor** (click the monitor icon or press `Ctrl+Shift+M`)

## Step 9: Monitor Output

In Serial Monitor, you should see:
```
=== Guardian Health Monitor (Wokwi) ===
Connecting to WiFi...
WiFi connected!
IP address: 192.168.x.x

HR: 72.0 bpm | HRV: 45.0 ms | Voice: 0.20 | Blink: 18.0/min | Fatigue: 0.30 | State: 0
ML Backend result: 0 (using real TinyML model)
ThingSpeak update successful
```

## Step 10: Verify ML Backend is Working

Look for these messages in Serial Monitor:
- ✅ **Best**: `ML Backend result: X (using real TinyML model)`
- ⚠️ **Fallback**: `ML backend unavailable, using heuristic fallback`

## Step 11: View ThingSpeak Data

1. Go to your ThingSpeak channel
2. You should see data updating every 15 seconds
3. Check the 6 fields:
   - Field 1: Heart Rate
   - Field 2: HRV
   - Field 3: Voice Stress
   - Field 4: Blink Rate
   - Field 5: Fatigue
   - Field 6: Alert State

## Troubleshooting

### "WiFi connection failed"
- ✅ Wokwi provides WiFi automatically - wait a few seconds
- ✅ Check Serial Monitor for connection status

### "ML backend unavailable"
- ✅ Verify `ml_backend_server.py` is running
- ✅ Check `ml_backend_url` is correct
- ✅ If using ngrok, verify the URL is active
- ✅ Or set `USE_ML_BACKEND = false` to use heuristic

### "ThingSpeak update failed"
- ✅ Verify API key is correct
- ✅ Check ThingSpeak channel is active
- ✅ Free tier limit: 15 seconds between updates

### Simulation runs too fast/slow
- ✅ Adjust `delay()` values in the code
- ✅ Check Serial Monitor update rate

## Stopping Simulation

Click the **red "Stop" button** (⏹) or press `Shift+F1`

