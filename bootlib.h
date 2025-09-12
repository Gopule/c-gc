#pragma once

#include <stdbool.h>
#include <stddef.h>

// Memory tracking for testing garbage collection
void boot_track_allocation(void *ptr);
void boot_track_deallocation(void *ptr);
bool boot_is_freed(void *ptr);
bool boot_all_freed(void);
void boot_reset_tracking(void);