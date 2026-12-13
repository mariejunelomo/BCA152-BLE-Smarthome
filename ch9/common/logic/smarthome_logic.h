#ifndef SMARTHOME_LOGIC_H
#define SMARTHOME_LOGIC_H

#include <stdbool.h>

// Interpret the digital light sensor input.
static inline bool light_is_dark(int level, int dark_level)
{
    return level == dark_level;
}

// Detect a change in light conditions.
static inline bool light_state_changed(bool previous, bool current)
{
    return previous != current;
}

// Convert relay state to active-low GPIO output.
static inline int relay_output_level(bool status)
{
    return status ? 0 : 1;
}

#endif
