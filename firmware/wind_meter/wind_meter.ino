// Solar wind meter: Seeed XIAO nRF52840 + Wio-SX1262 + a three-cup rotor with a magnet that
// closes a reed switch once in every turn. Counts the turns while the chip sleeps, and works out
// the mean wind and the strongest gust. Sleeping, radio, LoRaWAN and settings are in
// sensor_node.h, which every sensor product shares.
#include "sensor_node.h"
#include "wind_math.h"

// The reed switch is between this pin and GND. A resistor on the board pulls the pin up: the
// rotor can stop with the switch closed, and the chip's own pull-up would then use far more
// current.
constexpr uint8_t PIN_ROTOR = D6;

wind::WindLog windLog;
wind::GustNews gustNews;

void rotorTurned() { windLog.turn(millis()); }

void prepareSensor() {
  pinMode(PIN_ROTOR, INPUT);
  delay(20);  // the capacitor on the pin has to charge first
  windLog.begin(millis());
  attachInterrupt(PIN_ROTOR, rotorTurned, FALLING);
}

wind::Stretch sentGust;  // the one in the report on its way

void measure(sensorlink::Report& report, float) {
  // No turn may come in between while these are read.
  noInterrupts();
  const uint32_t now = millis();
  windLog.update(now);
  const wind::Stretch mean = windLog.mean(now);
  sentGust = windLog.gust();
  const bool stuck = windLog.stuck();
  // From here on a new gust is collected. If this report gets lost, reported() puts this one back.
  windLog.forgetGust();
  interrupts();
  gustNews.update(now);

  const int32_t perTurn = setting(sensorlink::kWindMmPerTurn);
  const int32_t meanKmh10 = mean.kmh10(perTurn), gustKmh10 = sentGust.kmh10(perTurn);
  report.values.add(sensorlink::kWindSpeed, meanKmh10);
  report.values.add(sensorlink::kWindGust, gustKmh10 > meanKmh10 ? gustKmh10 : meanKmh10);
  report.values.add(sensorlink::kSensorFault, stuck);
}

// A strong gust is told at once, not at the next report.
bool reportNow() {
  noInterrupts();
  const wind::Stretch gust = windLog.gust();
  interrupts();
  return gustNews.isNews(gust.kmh10(setting(sensorlink::kWindMmPerTurn)), millis());
}

void reported(bool delivered) {
  if (delivered) {
    gustNews.told(sentGust.kmh10(setting(sensorlink::kWindMmPerTurn)), millis());
  } else {
    noInterrupts();
    windLog.keepGust(sentGust);
    interrupts();
  }
  sentGust = wind::Stretch();
}

void setup() { beginNode(); }
void loop() { runNode(); }
