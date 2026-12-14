"""Verify ESP32 UART0 arithmetic replies.

Usage: python tools/UartCalcCheck.py PORT [SECONDS]
"""
import random
import sys
import time

import serial


def is_prime(n: int) -> bool:
    if n < 2:
        return False
    if n % 2 == 0:
        return n == 2
    d = 3
    while d * d <= n:
        if n % d == 0:
            return False
        d += 2
    return True


def fib(n: int) -> str:
    if n > 93:
        return "ovf"
    a, b = 0, 1
    for _ in range(n):
        a, b = b, a + b
    return str(a)


def collatz(n: int) -> int:
    steps = 0
    while n > 1:
        n = 3 * n + 1 if n & 1 else n // 2
        steps += 1
    return steps


def expected(n: int) -> dict:
    return {
        "sq": str(n * n),
        "tri": str(n * (n + 1) // 2),
        "fib": fib(n),
        "prime": "1" if is_prime(n) else "0",
        "collatz": str(collatz(n)),
    }


def parse(line: str) -> tuple[str, dict]:
    tag, *pairs = line.split()
    return tag, dict(p.split("=", 1) for p in pairs if "=" in p)


def check(line: str) -> list[str]:
    _, fields = parse(line)
    n = int(fields["n"])
    return [f"{k}: got {fields.get(k)} want {v}" for k, v in expected(n).items() if fields.get(k) != v]


def read_line(ser: serial.Serial, timeout: float) -> str | None:
    end = time.monotonic() + timeout
    buf = b""
    while time.monotonic() < end:
        buf += ser.read(1)
        if buf.endswith(b"\n"):
            return buf.decode("ascii", "replace").strip()
    return None


def main() -> int:
    port = sys.argv[1]
    listen = float(sys.argv[2]) if len(sys.argv) > 2 else 10.0
    ser = serial.Serial()
    ser.port, ser.baudrate, ser.timeout = port, 115200, 0.05
    ser.dtr = False  # J17 has no DTR/RTS, but keep a direct adapter from resetting
    ser.rts = False
    ser.open()
    passed = failed = 0

    def report(ok: bool, text: str) -> None:
        nonlocal passed, failed
        passed += ok
        failed += not ok
        print(("PASS " if ok else "FAIL ") + text)

    print(f"--- listening {listen:.0f} s to the CALC stream ---")
    end = time.monotonic() + listen
    last_n = None
    while time.monotonic() < end:
        line = read_line(ser, end - time.monotonic())
        if not line or not line.startswith("CALC"):
            if line:
                print("     " + line)
            continue
        errors = check(line)
        n = int(parse(line)[1]["n"])
        if last_n is not None and n != last_n + 1:
            errors.append(f"sequence: {last_n} -> {n} (lost lines or a reboot)")
        last_n = n
        report(not errors, line + ("" if not errors else "  <- " + "; ".join(errors)))
    if last_n is None:
        print("FAIL no CALC line received: check TX/RX crossing, GND, baud, firmware")
        return 1

    print("--- pausing the stream and sending numbers ---")
    ser.write(b"p\n")
    while (line := read_line(ser, 2.0)) and line != "OK paused":
        pass
    report(line == "OK paused", f"pause command -> {line}")

    numbers = [0, 1, 2, 3, 7, 93, 94, 97, 1000, 65537, 4294967291, 4294967295]
    numbers += random.sample(range(1, 2**32), 8)
    for n in numbers:
        ser.write(f"{n}\n".encode())
        line = read_line(ser, 3.0)
        if not line or not line.startswith("ANS"):
            report(False, f"sent {n}, got {line!r}")
            continue
        errors = check(line)
        if parse(line)[1].get("n") != str(n):
            errors.append(f"echoed n={parse(line)[1].get('n')}")
        report(not errors, line + ("" if not errors else "  <- " + "; ".join(errors)))

    for bad in ("12a", "4294967296"):
        ser.write(f"{bad}\n".encode())
        line = read_line(ser, 3.0) or ""
        report(line.startswith("ERR"), f"sent {bad!r} -> {line}")

    ser.write(b"p\n")  # resume the stream
    ser.close()
    print(f"--- {passed} passed, {failed} failed ---")
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
