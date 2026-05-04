# Postman Testing Guide

Use this folder to document and store exported Postman collections.

## Environment

Create a Postman environment named `ESP32 Local API` with these variables:

| Variable | Value |
| --- | --- |
| `baseUrl` | `http://localhost:8000` |
| `apiKey` | Same value as `API_KEY` in `backend/.env` |

## Health Check

```http
GET {{baseUrl}}/
```

Expected status: `200 OK`

## Send Sensor Data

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

Expected status: `201 Created`
