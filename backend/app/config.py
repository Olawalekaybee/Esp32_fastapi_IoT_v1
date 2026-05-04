from functools import lru_cache
import os
from dotenv import load_dotenv

load_dotenv()


class Settings:
    """Application configuration loaded from environment variables."""

    PROJECT_NAME: str = os.getenv("PROJECT_NAME", "ESP32 IoT API")
    API_VERSION: str = os.getenv("API_VERSION", "1.0.0")
    API_KEY: str = os.getenv("API_KEY", "")

    def validate(self) -> None:
        if not self.API_KEY:
            raise RuntimeError(
                "API_KEY is not configured. Create backend/.env from backend/.env.example."
            )


@lru_cache
def get_settings() -> Settings:
    settings = Settings()
    settings.validate()
    return settings
