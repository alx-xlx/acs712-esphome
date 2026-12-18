#include "acs712_component.h"

namespace esphome {
namespace acs712 {

void ACS712Sensor::setup() {
  // Calibrate the zero-current ADC midpoint at startup.
  // Make sure no current is flowing while the ESP32 boots.
  acs_.autoMidPointDC(1000); // use this to calibrate
  // acs_.setMidPoint(1078);  // use this as production
  ESP_LOGD("acs712", "MidPoint: %d", acs_.getMidPoint());
}

void ACS712Sensor::update() {
  ESP_LOGD("acs712", "MidPoint: %d", acs_.getMidPoint());

  float average = 0;
  const int count = 20;

  for (int i = 0; i < count; i++) {
    average += acs_.mA_DC(10);
  }

  float amps = average / count / 1000.0;
  current_sensor->publish_state(amps);
  power_sensor->publish_state(amps * line_voltage_);
}

}  // namespace acs712
}  // namespace esphome
