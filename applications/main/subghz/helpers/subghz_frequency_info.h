#pragma once

#include <stdint.h>

/**
 * Get a short, human readable hint of what usually transmits on a frequency.
 *
 * Specific well-known channels are matched first (with a small tolerance for
 * remote crystal drift and analyzer resolution), then the broader band.
 *
 * @param frequency  frequency in Hz
 * @return           static string (never NULL); empty string when frequency is 0
 */
const char* subghz_frequency_info_get(uint32_t frequency);
