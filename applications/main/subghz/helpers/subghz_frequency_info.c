#include "subghz_frequency_info.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define INFO_Y         27 // Baseline of the info line under the big frequency
#define INFO_MAX_WIDTH 124
#define INFO_MAX_LEN   40

typedef struct {
    uint32_t min_khz; // inclusive
    uint32_t max_khz; // inclusive
    const char* text;
} SubGhzFrequencyInfo;

// First match wins: specific channels first, then whole bands.
// Every string must fit in 124px of FontSecondary (single line on screen).
static const SubGhzFrequencyInfo subghz_frequency_info_table[] = {
    // ---- Specific well-known channels ----
    {299850, 300150, "Old DIP garage/gate remote"},
    {303700, 304400, "Ceiling fan / fireplace"},
    {309850, 310150, "Garage / gate opener"},
    {311850, 312350, "Garage (Overhead Door)"},
    {314700, 315300, "Car fob, garage, US TPMS"},
    {317850, 318150, "Linear MegaCode gate"},
    {319350, 319650, "Alarm sensor (GE/Interlogix)"},
    {344850, 345150, "Alarm sensor (Honeywell)"},
    {389850, 390150, "Garage (LiftMaster/Genie)"},
    {405950, 406150, "406 distress beacon (PLB)"},
    {417850, 418150, "Old car fob / alarm (EU)"},
    {433320, 433520, "Somfy RTS blinds/awnings"},
    {433720, 434120, "Sensors, doorbells, EU fobs"},
    {445990, 446210, "PMR446 walkie-talkie (EU)"},
    {462537, 462738, "FRS/GMRS walkie-talkie"},
    {467537, 467738, "FRS/GMRS walkie-talkie"},
    {908320, 908520, "Z-Wave smart home (US)"},
    {915900, 916100, "Z-Wave smart home (US)"},

    // ---- Bands ----
    {281000, 299849, "Military / federal radio"},
    {300000, 348000, "Remotes: garage, fob, alarm"},
    {348001, 399999, "Military / federal radio"},
    {400000, 406149, "Weather balloon sonde"},
    {406150, 419999, "Federal 2-way radio"},
    {433050, 434790, "433 remotes, sensors, LoRa"},
    {420000, 449999, "70cm ham radio band"},
    {450000, 469999, "UHF 2-way: business/safety"},
    {470000, 512000, "T-band radio / UHF TV"},
    {746000, 768999, "700MHz LTE (cell towers)"},
    {769000, 775999, "700MHz public safety"},
    {776000, 787999, "LTE phone uplink (B13)"},
    {788000, 798999, "FirstNet LTE uplink"},
    {799000, 805999, "700MHz public safety"},
    {806000, 823999, "800MHz trunked radio"},
    {824000, 848999, "Cell phone uplink (850)"},
    {849000, 850999, "In-flight air-to-ground"},
    {851000, 862999, "800MHz trunked radio"},
    {863000, 869999, "EU 868 devices / US trunk"},
    {870000, 893999, "Cell tower downlink (850)"},
    {894000, 901999, "900MHz business radio"},
    {902000, 927999, "ISM: LoRa, meters, Z-Wave"},
    {928000, 962000, "Pagers / 900MHz radio"},
};

#define SUBGHZ_FREQUENCY_INFO_COUNT \
    (sizeof(subghz_frequency_info_table) / sizeof(subghz_frequency_info_table[0]))

const char* subghz_frequency_info_get(uint32_t frequency) {
    if(frequency == 0) return "";

    const uint32_t khz = (frequency + 500) / 1000;
    for(size_t i = 0; i < SUBGHZ_FREQUENCY_INFO_COUNT; i++) {
        if(khz >= subghz_frequency_info_table[i].min_khz &&
           khz <= subghz_frequency_info_table[i].max_khz) {
            return subghz_frequency_info_table[i].text;
        }
    }

    return "Uncommon frequency";
}

void subghz_frequency_info_draw(
    Canvas* canvas,
    uint32_t frequency,
    const uint32_t* history,
    uint8_t history_size,
    bool use_selected,
    uint8_t selected) {
    if(!frequency && history && history_size > 0) {
        if(use_selected && selected < history_size && history[selected]) {
            frequency = history[selected];
        } else {
            frequency = history[0];
        }
    }

    const char* info = subghz_frequency_info_get(frequency);
    if(info[0] == '\0') {
        return;
    }

    char line[INFO_MAX_LEN + 4] = {0};
    snprintf(line, INFO_MAX_LEN + 1, "%s", info);

    canvas_set_font(canvas, FontSecondary);
    if(canvas_string_width(canvas, line) > INFO_MAX_WIDTH) {
        // Stock font always fits; custom asset pack fonts may not: cut and add ".."
        size_t len = strlen(line);
        while(len > 0) {
            len--;
            line[len] = '.';
            line[len + 1] = '.';
            line[len + 2] = '\0';
            if(canvas_string_width(canvas, line) <= INFO_MAX_WIDTH) break;
        }
    }

    canvas_draw_str_aligned(canvas, 64, INFO_Y, AlignCenter, AlignBottom, line);
}
