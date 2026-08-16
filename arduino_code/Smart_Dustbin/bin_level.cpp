#include "bin_level.h"
#include "config.h"

// ==================================================
// CALCULATE BIN FILL PERCENTAGE
// ==================================================

int calculateFillPercentage(float distance)
{
    // Invalid sensor reading
    if (distance < 0)
    {
        return -1;
    }

    // Bin is empty
    if (distance >= EMPTY_DISTANCE_CM)
    {
        return 0;
    }

    // Bin is completely full
    if (distance <= FULL_DISTANCE_CM)
    {
        return 100;
    }

    // Calculate percentage between empty and full
    float percentage =
        ((EMPTY_DISTANCE_CM - distance) /
         (EMPTY_DISTANCE_CM - FULL_DISTANCE_CM)) *
        100;

    return (int)percentage;
}