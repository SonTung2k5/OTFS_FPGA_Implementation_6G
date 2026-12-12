"""Configuration shared by the Python reference tools."""
import json
from pathlib import Path
from typing import NamedTuple

CONFIGS = Path(__file__).resolve().parents[1] / "configs"
TRAIN_LENGTH = 4096
RX_PADDING = 32


class Profile(NamedTuple):
    M: int
    N: int
    LCP: int
    FS: int = 2_000_000
    profile_id: int = 0

    @property
    def MN(self):
        return self.M * self.N

    @property
    def LDATA(self):
        return self.N * (self.M + self.LCP)

    def lburst(self, train=0):
        if train not in (0, 1):
            raise ValueError("train must be 0 or 1")
        return self.LDATA + TRAIN_LENGTH * int(train)

    def lrx(self, train=0):
        return self.lburst(train) + RX_PADDING


def load_profile(name) -> Profile:
    if name not in ("p0", "p2"):
        raise ValueError(f"Unknown OTFS profile: {name}")
    return Profile(**json.loads((CONFIGS / f"{name}.json").read_text(encoding="utf-8")))


def load_channel_cases():
    return json.loads((CONFIGS / "channel_cases.json").read_text(encoding="utf-8"))


def case_taps(case):
    return [(delay, hz, complex(i, q)) for delay, hz, i, q in case["taps"]]
