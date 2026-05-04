from typing import Literal
from pydantic import BaseModel, Field


class SensorReading(BaseModel):
    """Incoming JSON payload from an ESP32 device."""

    device_id: str = Field(..., min_length=3, max_length=64, examples=["esp32-001"])
    temperature: float = Field(..., ge=-40, le=125, examples=[28.5])
    humidity: float = Field(..., ge=0, le=100, examples=[65.2])
    status: Literal["online", "offline", "warning"] = Field(
        default="online",
        examples=["online"],
    )


class SensorResponse(BaseModel):
    message: str
    data: dict
