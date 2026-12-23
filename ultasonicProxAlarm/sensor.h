//define delay at which the system updates
#define DELAY 1000

//define constants and pins
const uint8_t TRIG_PIN = 9;
const uint8_t ECHO_PIN = 10;
const unsigned long TIMEOUT_US = 30000;  // about 5 m round trip

unsigned long readSensor() {
  // Send a 10 microsecond trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Time the echo pulse (returns 0 on timeout) and return
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, TIMEOUT_US);

  return duration;
}