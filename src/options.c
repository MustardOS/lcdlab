#include "options.h"
#include <stdio.h>
#include <string.h>

static struct retro_core_option_v2_category categories[] = {
    {"display", "Display", "Size, colour and wear of the LCD."},
    {"handheld", "Handheld", "Clock, batteries, sound and controls."},
    {NULL, NULL, NULL},
};

static struct retro_core_option_v2_definition definitions[] = {
    {"lcd_lab_resolution", "Display size", NULL,
     "The LCD is drawn as large as it fits in this size. Pick the size of your screen for the sharpest picture.",
     NULL, "display",
     {{"640x480", NULL}, {"720x720", NULL}, {"800x600", NULL}, {"960x720", NULL}, {"1280x960", NULL},
      {"1920x1440", NULL}, {"480x320", NULL}, {"320x240", NULL}, {NULL, NULL}},
     "640x480"},
    {"lcd_lab_background", "Background image", NULL,
     "Uses the background.png in the ROM set, when it has one.", NULL, "display",
     {{"Enabled", NULL}, {"Disabled", NULL}, {NULL, NULL}}, "Enabled"},
    {"lcd_lab_tint", "LCD tint", NULL, "Colour of the LCD when there is no background image.", NULL, "display",
     {{"MAME grey", "Grey"}, {"Neutral", NULL}, {"Green", NULL}, {"Amber", NULL}, {NULL, NULL}}, "MAME grey"},
    {"lcd_lab_shadow", "LCD shadow", NULL,
     "Lit segments cast a shadow on the panel behind them, as they do on a real LCD.", NULL, "display",
     {{"Disabled", NULL}, {"Soft", NULL}, {"Strong", NULL}, {NULL, NULL}}, "Disabled"},
    {"lcd_lab_condition", "LCD condition", NULL,
     "Worn LCDs lose contrast, leave trails and show their unlit segments.", NULL, "display",
     {{"Perfect", NULL}, {"Good", NULL}, {"Worn", NULL}, {"Bad", NULL}, {NULL, NULL}}, "Perfect"},
    {"lcd_lab_gap", "Dual screen gap", NULL, "Space between the screens of a two-screen handheld.", NULL, "display",
     {{"MAME", "Original"}, {"None", NULL}, {NULL, NULL}}, "MAME"},
    {"lcd_lab_rtc", "Set the clock (Restart)", NULL,
     "Sets the handheld's clock to the time on this device when it starts. Disabled starts at 12:00.", NULL,
     "handheld", {{"Enabled", NULL}, {"Disabled", NULL}, {NULL, NULL}}, "Enabled"},
    {"lcd_lab_battery", "Keep batteries in (Restart)", NULL,
     "The handheld stays on between sessions and keeps its high scores. Disabled starts with new batteries each time.",
     NULL, "handheld", {{"Disabled", NULL}, {"Enabled", NULL}, {NULL, NULL}}, "Disabled"},
    {"lcd_lab_sound", "Sound", NULL, "Turns the buzzer and voices on or off.", NULL, "handheld",
     {{"Enabled", NULL}, {"Disabled", NULL}, {NULL, NULL}}, "Enabled"},
    {"lcd_lab_speed", "Test game speed", NULL, "Speed of the built-in test game.", NULL, "handheld",
     {{"Normal", NULL}, {"Fast", NULL}, {NULL, NULL}}, "Normal"},
    {NULL, NULL, NULL, NULL, NULL, NULL, {{NULL, NULL}}, NULL},
};

#define COUNT (sizeof(definitions) / sizeof(definitions[0]))

static void announce_v1(retro_environment_t environment)
{
    static struct retro_core_option_definition v1[COUNT];
    size_t i, k;
    for (i = 0; i < COUNT; ++i) {
        v1[i].key = definitions[i].key;
        v1[i].desc = definitions[i].desc;
        v1[i].info = definitions[i].info;
        v1[i].default_value = definitions[i].default_value;
        for (k = 0; k < RETRO_NUM_CORE_OPTION_VALUES_MAX && definitions[i].values[k].value; ++k)
            v1[i].values[k] = definitions[i].values[k];
    }
    environment(RETRO_ENVIRONMENT_SET_CORE_OPTIONS, v1);
}

static void announce_variables(retro_environment_t environment)
{
    static struct retro_variable variables[COUNT];
    static char text[COUNT][256];
    size_t i, k;
    for (i = 0; i + 1u < COUNT; ++i) {
        size_t n = (size_t)snprintf(text[i], sizeof(text[i]), "%s; %s", definitions[i].desc,
                                    definitions[i].default_value);
        for (k = 0; definitions[i].values[k].value && n < sizeof(text[i]); ++k)
            if (strcmp(definitions[i].values[k].value, definitions[i].default_value) != 0)
                n += (size_t)snprintf(text[i] + n, sizeof(text[i]) - n, "|%s", definitions[i].values[k].value);
        variables[i].key = definitions[i].key;
        variables[i].value = text[i];
    }
    environment(RETRO_ENVIRONMENT_SET_VARIABLES, variables);
}

void lcd_options_announce(retro_environment_t environment)
{
    unsigned version = 0;
    if (!environment(RETRO_ENVIRONMENT_GET_CORE_OPTIONS_VERSION, &version))
        version = 0;
    if (version >= 2) {
        struct retro_core_options_v2 v2 = {categories, definitions};
        environment(RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2, &v2);
    } else if (version == 1) {
        announce_v1(environment);
    } else {
        announce_variables(environment);
    }
}
