//define constants and pins
const uint8_t SPEAKER = 6;
const uint16_t NOTE_C4 = 262;
const uint16_t NOTE_C5 = 523;

void alertSystem() {
  //multi tone
  tone(SPEAKER, NOTE_C5);
  delay(DELAY/2);
  tone(SPEAKER, NOTE_C4);
  delay(DELAY/2);
}