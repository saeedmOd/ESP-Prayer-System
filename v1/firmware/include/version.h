#ifndef VERSION_H
#define VERSION_H


// ================================
// Firmware Version
// ================================

#define FIRMWARE_NAME        "ESP Prayer System"

#define FIRMWARE_VERSION     "1.12.0-rc1"   // v1-stabilize (v1.11.5 reported 1.11.4)

#define FIRMWARE_BUILD       "2026.12.04"


// ================================
// Hardware Target
// ================================

#include "board_profile.h"

#define HARDWARE_VERSION     BOARD_NAME


// ================================
// Developer Information
// ================================

#define AUTHOR_NAME          "Saeed"


// ================================
// Version Functions
// ================================

void print_version();


#endif
