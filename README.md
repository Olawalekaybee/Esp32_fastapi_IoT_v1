# ESP32 FastAPI IoT Project

A clean IoT starter project that sends sensor readings from an ESP32 device to a FastAPI backend. The API can be tested with Postman before connecting the physical hardware.

## Architecture

```txt
ESP32 firmware  --->  FastAPI REST API  --->  Console/logs
   PlatformIO          Python backend          Future database
```

## Tech Stack

- ESP32
- PlatformIO
- Arduino framework
- FastAPI
- Postman

## Repository Structure

```txt
esp32-fastapi-iot/
├── backend/
│   ├── app/
│   │   ├── __init__.py
│   │   ├── config.py
│   │   ├── main.py
│   │   └── models.py
│   ├── .env.example
│   ├── main.py
│   └── requirements.txt
├── firmware/
│   ├── include/
│   │   └── config.example.h
│   ├── src/
│   │   └── main.cpp
│   └── platformio.ini
├── postman/
│   └── README.md
├── .gitignore
└── README.md
```

## 1. Backend Setup

```bash
cd backend
python -m venv venv
source venv/bin/activate
pip install -r requirements.txt
cp .env.example .env
```

Edit `backend/.env`:

```env
PROJECT_NAME="ESP32 IoT API"
API_VERSION="1.0.0"
API_KEY="replace-with-a-strong-local-api-key"
```

Run the API:

```bash
uvicorn main:app --host 0.0.0.0 --port 8000 --reload
```

Open API docs:

```txt
http://localhost:8000/docs
```

## 2. Test with Postman

Create a Postman environment named `ESP32 Local API`.

| Variable | Value |
| --- | --- |
| `baseUrl` | `http://localhost:8000` |
| `apiKey` | Same value as `API_KEY` in `backend/.env` |

### Health Check

```http
GET {{baseUrl}}/
```

Expected response:

```json
{
  "status": "ok",
  "service": "ESP32 IoT API",
  "timestamp": "2026-05-04T00:00:00+00:00"
}
```

### Send Sensor Data

```http
POST {{baseUrl}}/api/v1/sensor-data
```

Headers:

```txt
Content-Type: application/json
x-api-key: {{apiKey}}
```

Body:

```json
{
  "device_id": "esp32-001",
  "temperature": 28.5,
  "humidity": 65.2,
  "status": "online"
}
```

Expected response status: `201 Created`.

## 3. Firmware Setup

Copy the firmware config template:

```bash
cp firmware/include/config.example.h firmware/include/config.h
```

Edit `firmware/include/config.h`:

```cpp
#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define API_URL "http://YOUR_COMPUTER_IP:8000/api/v1/sensor-data"
#define API_KEY "replace-with-a-strong-local-api-key"
#define DEVICE_ID "esp32-001"
```

Important: the ESP32 cannot use `localhost` to reach your laptop. Use your computer's local network IP address, for example:

```txt
http://192.168.1.20:8000/api/v1/sensor-data
```

## 4. Upload Firmware with PlatformIO

```bash
cd firmware
pio run --target upload
pio device monitor
```

## API Endpoints

| Method | Endpoint | Description |
| --- | --- | --- |
| `GET` | `/` | Health check |
| `POST` | `/api/v1/sensor-data` | Receive sensor reading from ESP32 |

## Security Notes

- Do not commit `backend/.env`.
- Do not commit `firmware/include/config.h`.
- Rotate any API keys or WiFi passwords that were previously committed or shared.
- Use HTTPS and stronger device authentication before deploying publicly.

## Future Improvements

- Store readings in PostgreSQL, DynamoDB, or Firebase.
- Add device registration.
- Add retry/backoff and local queueing on ESP32.
- Add Docker support for backend deployment.
- Add automated tests for API validation.
