#pragma once

#include <RadioLib.h>

// Full receiver reset for all SX126x-family chips (SX1262, SX1268, LLCC68, STM32WLx).
// RadioLib 7.7.0+ provides resetAGC(): warm sleep powers down analog, Calibrate(0x7F)
// refreshes ADC/PLL/image calibration, image is re-calibrated for the operating
// frequency, and DIO2 RF switch / RX boosted gain are re-applied automatically.
inline void sx126xResetAGC(SX126x* radio, bool rx_boost_gain) {
  radio->resetAGC();

  // resetAGC() only restores boosted gain when it was enabled, so apply the
  // caller's current (user/flash) setting explicitly. Always reapply: the gain
  // may have been changed at runtime even when no build default is set.
  radio->setRxBoostedGainMode(rx_boost_gain);
}
