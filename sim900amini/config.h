#ifndef CONFIG_H
#define CONFIG_H

// GSM SIM900A Mini - Pin Configuration
// Connect 5VT (TX) to GSM_RX_PIN, 5VR (RX) to GSM_TX_PIN
#define GSM_TX_PIN  9   // Arduino D9  → SIM900A 5VT
#define GSM_RX_PIN  10  // Arduino D10 → SIM900A 5VR

// Target phone number for SMS and calls (international format)
#define TARGET_PHONE "00963993196452"

#endif // CONFIG_H
