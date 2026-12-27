"""Version 3 local encoded-media envelope with epoch and source clock metadata."""
from __future__ import annotations

from dataclasses import dataclass
import struct

from .media_contract import CANONICAL_FEEDS, MAX_IPC_PAYLOAD, PRIMARY, SECONDARY, QualityProfile

MAGIC = b"CMIP"
VERSION = 3
# magic/version/type/feed/kind/profile/clock/reserved, seq, source ns,
# config bytes, AU bytes, epoch bytes
HEADER = struct.Struct("!4sBBBBBBBBQQIIH")
MAX_EPOCH = 128
DRIVER_GRANT = struct.Struct("!Q")
DRIVER_GRANT_FLAG = 1

KINDS = {"config": 0, "idr": 1, "p": 2, "discontinuity": 3}
CLOCKS = {"monotonic_ns": 0, "boottime_ns": 1}


@dataclass(frozen=True)
class EncodedEnvelope:
    feed_id: str
    profile: QualityProfile
    kind: str
    clock_domain: str
    epoch: str
    sequence: int
    captured_at_ns: int
    config: bytes
    payload: bytes
    driver_grant_epoch: int = 0

    def encode(self) -> bytes:
        if self.feed_id not in CANONICAL_FEEDS or self.profile not in (PRIMARY, SECONDARY):
            raise ValueError("invalid feed or profile")
        if self.kind not in KINDS or self.clock_domain not in CLOCKS:
            raise ValueError("invalid kind or clock domain")
        epoch = self.epoch.encode("utf-8")
        if not epoch or len(epoch) > MAX_EPOCH:
            raise ValueError("invalid source epoch")
        if not 0 <= self.sequence <= 0xffffffffffffffff or not 0 < self.captured_at_ns <= 0xffffffffffffffff:
            raise ValueError("invalid sequence or capture time")
        if not isinstance(self.config, bytes) or not isinstance(self.payload, bytes):
            raise ValueError("payloads must be owned bytes")
        if len(self.config) + len(self.payload) > MAX_IPC_PAYLOAD:
            raise ValueError("encoded envelope too large")
        if self.kind == "discontinuity":
            if self.config or self.payload:
                raise ValueError("discontinuity must be empty")
        elif self.kind == "config":
            if not self.config or self.payload:
                raise ValueError("config envelope requires config only")
        elif self.kind in ("idr", "p"):
            if not self.config or len(self.config) > 65536 or not self.payload or len(self.payload) > 1024 * 1024:
                raise ValueError("invalid codec config or access unit size")
        profile = 0 if self.profile == PRIMARY else 1
        feed = CANONICAL_FEEDS.index(self.feed_id)
        grant = self.driver_grant_epoch
        if type(grant) is not int or not 0 <= grant <= 0xffffffffffffffff or (self.feed_id == "driver") != bool(grant):
            raise ValueError("invalid driver grant epoch")
        flags = DRIVER_GRANT_FLAG if grant else 0
        header = HEADER.pack(MAGIC, VERSION, 1, feed, KINDS[self.kind], profile,
                             CLOCKS[self.clock_domain], 0, flags, self.sequence,
                             self.captured_at_ns, len(self.config), len(self.payload), len(epoch))
        grant_bytes = DRIVER_GRANT.pack(grant) if grant else b""
        return b"".join((header, grant_bytes, epoch, self.config, self.payload))

    @classmethod
    def decode(cls, record: bytes) -> "EncodedEnvelope":
        if not isinstance(record, bytes) or len(record) < HEADER.size:
            raise ValueError("truncated envelope")
        (magic, version, typ, feed, kind, profile, clock, reserved, flags, seq,
         captured, config_len, payload_len, epoch_len) = HEADER.unpack_from(record)
        if magic != MAGIC or version != VERSION or typ != 1 or reserved != 0 or flags not in (0, DRIVER_GRANT_FLAG):
            raise ValueError("unsupported envelope version or type")
        if feed >= len(CANONICAL_FEEDS) or kind >= len(KINDS) or profile not in (0, 1) or clock not in (0, 1):
            raise ValueError("invalid envelope metadata")
        if not captured:
            raise ValueError("invalid capture timestamp")
        grant_size = DRIVER_GRANT.size if flags else 0
        total = HEADER.size + grant_size + epoch_len + config_len + payload_len
        if not epoch_len or epoch_len > MAX_EPOCH or total != len(record) or config_len + payload_len > MAX_IPC_PAYLOAD:
            raise ValueError("invalid envelope lengths")
        grant = DRIVER_GRANT.unpack_from(record, HEADER.size)[0] if flags else 0
        if (CANONICAL_FEEDS[feed] == "driver") != bool(grant) or (flags and not grant):
            raise ValueError("invalid driver grant epoch")
        offset = HEADER.size + grant_size
        epoch = record[offset:offset + epoch_len].decode("utf-8")
        offset += epoch_len
        config = record[offset:offset + config_len]
        payload = record[offset + config_len:]
        return cls(CANONICAL_FEEDS[feed], PRIMARY if profile == 0 else SECONDARY,
                   tuple(KINDS)[kind], tuple(CLOCKS)[clock], epoch, seq, captured, config, payload, grant)
