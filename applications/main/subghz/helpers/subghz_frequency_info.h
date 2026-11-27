#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <gui/canvas.h>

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

/**
 * Draw the hint as one centered line under the big frequency readout.
 *
 * Describes the live/held frequency first, otherwise the selected history
 * entry (when the selection frame is shown), otherwise the latest entry.
 *
 * @param canvas        canvas to draw on
 * @param frequency     live/held frequency in Hz (0 when idle)
 * @param history       history frequencies in Hz, newest first
 * @param history_size  number of history entries
 * @param use_selected  true when the history selection frame is shown
 * @param selected      selected history index
 */
void subghz_frequency_info_draw(
    Canvas* canvas,
    uint32_t frequency,
    const uint32_t* history,
    uint8_t history_size,
    bool use_selected,
    uint8_t selected);
