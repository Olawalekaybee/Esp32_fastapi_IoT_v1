from datetime import datetime, timezone
import hmac
import logging

from fastapi import FastAPI, Header, HTTPException, status
from fastapi.middleware.cors import CORSMiddleware

from app.config import get_settings
from app.models import SensorReading, SensorResponse

settings = get_settings()

logging.basicConfig(
    level=logging.INFO,
    format="%(asctime)s | %(levelname)s | %(message)s",
)
logger = logging.getLogger(__name__)

app = FastAPI(
    title=settings.PROJECT_NAME,
    description="API for receiving sensor readings from ESP32 devices.",
    version=settings.API_VERSION,
)

app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)


def utc_now_iso() -> str:
    return datetime.now(timezone.utc).isoformat()


def verify_api_key(x_api_key: str | None) -> None:
    if not x_api_key or not hmac.compare_digest(x_api_key, settings.API_KEY):
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Invalid or missing API key",
        )


@app.get("/", tags=["Health"])
def health_check() -> dict:
    return {
        "status": "ok",
        "service": settings.PROJECT_NAME,
        "timestamp": utc_now_iso(),
    }


@app.post(
    "/api/v1/sensor-data",
    response_model=SensorResponse,
    status_code=status.HTTP_201_CREATED,
    tags=["Sensor Data"],
)
def receive_sensor_data(
    payload: SensorReading,
    x_api_key: str | None = Header(default=None),
) -> SensorResponse:
    verify_api_key(x_api_key)

    data = {
        "device_id": payload.device_id,
        "temperature": payload.temperature,
        "humidity": payload.humidity,
        "status": payload.status,
        "received_at": utc_now_iso(),
    }

    logger.info("Received sensor data: %s", data)

    return SensorResponse(
        message="Sensor data received successfully",
        data=data,
    )
