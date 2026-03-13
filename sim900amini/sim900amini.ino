/*
 * GSM SIM900A Mini V3.9.2 — Arduino Sketch
 *
 * Wiring:
 *   SIM900A 5VT → Arduino D9
 *   SIM900A 5VR → Arduino D10
 *   SIM900A VCC → Arduino 5V
 *   SIM900A GND → Arduino GND
 *
 * Open Serial Monitor at 9600 baud and use the menu commands.
 */

#include <SoftwareSerial.h>
#include "config.h"

SoftwareSerial mySerial(GSM_RX_PIN, GSM_TX_PIN);

char msg;
char call;

// ── Helper: send AT command and wait for response ──────────────────────────
void atCmd(const char* cmd, unsigned int waitMs = 1000) {
  mySerial.println(cmd);
  delay(waitMs);
  while (mySerial.available() > 0) {
    Serial.write(mySerial.read());
  }
}

// ── Setup ──────────────────────────────────────────────────────────────────
void setup() {
  mySerial.begin(9600);
  Serial.begin(9600);

  Serial.println("GSM SIM900A BEGIN");
  Serial.println("Enter character for control option:");
  Serial.println("  h : disconnect a call");
  Serial.println("  i : receive a call");
  Serial.println("  s : send SMS");
  Serial.println("  c : make a call");
  Serial.println("  e : redial");
  Serial.println("  r : enable incoming SMS display");
  Serial.println("  a : send analog A0 sensor reading via SMS");
  Serial.println();
}

// ── Main Loop ──────────────────────────────────────────────────────────────
void loop() {
  if (Serial.available() > 0) {
    switch (Serial.read()) {
      case 's': SendMessage();    break;
      case 'c': MakeCall();       break;
      case 'h': HangupCall();     break;
      case 'e': RedialCall();     break;
      case 'i': ReceiveCall();    break;
      case 'r': ReceiveMessage(); break;
      case 'a': SendSensorReading(); break;
    }
  }

  if (mySerial.available() > 0) {
    Serial.write(mySerial.read());
  }
}

// ── SMS: send a fixed message ──────────────────────────────────────────────
void SendMessage() {
  atCmd("AT+CMGF=1");
  mySerial.println("AT+CMGS=\"" TARGET_PHONE "\"\r");
  delay(1000);
  mySerial.println("hello :P");
  delay(100);
  mySerial.println((char)26);  // Ctrl+Z → send
  delay(1000);
  Serial.println("Message sent.");
}

// ── SMS: enable new-message notifications ─────────────────────────────────
void ReceiveMessage() {
  atCmd("AT+CNMI=2,2,0,0,0");
  Serial.println("Incoming SMS display enabled.");
  while (mySerial.available() > 0) {
    msg = mySerial.read();
    Serial.print(msg);
  }
}

// ── SMS: send analog A0 reading ───────────────────────────────────────────
void SendSensorReading() {
  int sensorValue = analogRead(A0);
  char payload[20];
  snprintf(payload, sizeof(payload), "Sensor: %d", sensorValue);

  atCmd("AT+CMGF=1");
  mySerial.println("AT+CMGS=\"" TARGET_PHONE "\"\r");
  delay(1000);
  mySerial.println(payload);
  delay(100);
  mySerial.println((char)26);  // Ctrl+Z → send
  delay(1000);
  Serial.print("Sensor SMS sent: ");
  Serial.println(payload);
}

// ── Call: dial TARGET_PHONE ────────────────────────────────────────────────
void MakeCall() {
  atCmd("ATD" TARGET_PHONE ";");
  Serial.println("Calling...");
}

// ── Call: hang up ─────────────────────────────────────────────────────────
void HangupCall() {
  atCmd("ATH");
  Serial.println("Call disconnected.");
}

// ── Call: answer incoming ──────────────────────────────────────────────────
void ReceiveCall() {
  atCmd("ATA");
  while (mySerial.available() > 0) {
    call = mySerial.read();
    Serial.print(call);
  }
}

// ── Call: redial last number ───────────────────────────────────────────────
void RedialCall() {
  atCmd("ATDL");
  Serial.println("Redialing...");
}
