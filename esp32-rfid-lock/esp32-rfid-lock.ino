// HARD TURTLE | RFID box puzzle · ESP32 Dev Module + MFRC522
// Public build: no enrolled card. Keep local_card.h out of the repository.
#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

#if __has_include("local_card.h")
#include "local_card.h"
#else
// A single byte cannot match a valid 4, 7 or 10 byte tag.
constexpr byte ALLOWED_UID[] = {0};
#endif

constexpr byte SS_PIN = 5;
constexpr byte RST_PIN = 4;
constexpr byte RELAY_PIN = 13;
constexpr byte SCK_PIN = 18;
constexpr byte MISO_PIN = 19;
constexpr byte MOSI_PIN = 23;

// Final build used a HIGH-triggered relay and its normally open contact.
constexpr byte RELAY_ON = HIGH;
constexpr byte RELAY_OFF = LOW;
constexpr unsigned long PULSE_MS = 1500;
constexpr unsigned long SETTLE_MS = 200;
constexpr unsigned long COOLDOWN_MS = 300;

MFRC522 reader(SS_PIN, RST_PIN);

bool uidMatches(const byte *uid, byte size) {
  if (size != 4 && size != 7 && size != 10) return false;
  if (size != sizeof(ALLOWED_UID)) return false;
  for (byte i = 0; i < size; ++i) {
    if (uid[i] != ALLOWED_UID[i]) return false;
  }
  return true;
}

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);
  Serial.begin(115200);
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
  reader.PCD_Init();
  Serial.println("READY | RFID box");
  if (sizeof(ALLOWED_UID) == 1) {
    Serial.println("DEMO | No card enrolled");
  }
}

void loop() {
  const byte version = reader.PCD_ReadRegister(MFRC522::VersionReg);
  if (version == 0x00 || version == 0xFF) {
    digitalWrite(RELAY_PIN, RELAY_OFF);
    Serial.println("RETRY | Reader initialization");
    reader.PCD_Init();
    delay(50);
    return;
  }

  if (!reader.PICC_IsNewCardPresent() || !reader.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }

  const bool granted = uidMatches(reader.uid.uidByte, reader.uid.size);
  reader.PICC_HaltA();
  reader.PCD_StopCrypto1();

  if (granted) {
    Serial.println("ALLOW | Relay on");
    digitalWrite(RELAY_PIN, RELAY_ON);
    delay(PULSE_MS);
    digitalWrite(RELAY_PIN, RELAY_OFF);
    Serial.println("OFF | Relay off");
    delay(SETTLE_MS);
    reader.PCD_Init();
  } else {
    digitalWrite(RELAY_PIN, RELAY_OFF);
    Serial.println("DENY | Unknown card");
  }
  delay(COOLDOWN_MS);
}
