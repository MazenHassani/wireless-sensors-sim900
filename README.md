# Wireless Sensors — SIM900A

Arduino sketch for the SIM900A GSM module. Send SMS, make/receive calls, and transmit sensor readings over AT commands via SoftwareSerial.

Originally used for a wireless sensor project where analog data needed to be relayed via SMS.

**Built:** 2018

---

## Wiring

| SIM900A Mini pin | Arduino pin |
|-----------------|-------------|
| 5VT (TX)        | D9          |
| 5VR (RX)        | D10         |
| VCC             | 5V          |
| GND             | GND         |

> **Note:** The SIM900A can draw up to 2 A in bursts. If the module resets unexpectedly, power it from an external 5 V supply rather than the Arduino's onboard regulator.

---

## Configuration

Edit `sim900amini/config.h` before flashing:

```cpp
#define GSM_TX_PIN  9
#define GSM_RX_PIN  10
#define TARGET_PHONE "00XXXXXXXXXXXX"  // ← put your number here
```

> **Privacy:** `config.h` is **not** git-ignored by default so the file is present for first-time cloners. If you push to a public repo, uncomment the `config.h` line in `.gitignore` to avoid leaking your phone number.

---

## Serial Commands

Open the Serial Monitor at **9600 baud** and type one of the following characters:

| Key | Action |
|-----|--------|
| `s` | Send a fixed SMS to `TARGET_PHONE` |
| `c` | Call `TARGET_PHONE` |
| `h` | Hang up the current call |
| `i` | Answer an incoming call |
| `e` | Redial the last number |
| `r` | Enable incoming SMS display (AT+CNMI) |
| `a` | Read analog pin A0 and send the value as an SMS |

---

## Dependencies

- **SoftwareSerial** — bundled with the Arduino IDE (no extra install needed)
