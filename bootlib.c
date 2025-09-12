#include "bootlib.h"
#include <stdio.h>
#include <stdlib.h>

// Simple memory tracking using a static array
#define MAX_TRACKED_PTRS 1000

static struct {
    void *ptr;
    bool is_freed;
} tracked_ptrs[MAX_TRACKED_PTRS];

static size_t tracked_count = 0;

void boot_track_allocation(void *ptr) {
    if (tracked_count < MAX_TRACKED_PTRS) {
        tracked_ptrs[tracked_count].ptr = ptr;
        tracked_ptrs[tracked_count].is_freed = false;
        tracked_count++;
    }
}

void boot_track_deallocation(void *ptr) {
    for (size_t i = 0; i < tracked_count; i++) {
        if (tracked_ptrs[i].ptr == ptr) {
            tracked_ptrs[i].is_freed = true;
            break;
        }
    }
}

bool boot_is_freed(void *ptr) {
    for (size_t i = 0; i < tracked_count; i++) {
        if (tracked_ptrs[i].ptr == ptr) {
            return tracked_ptrs[i].is_freed;
        }
    }
    // If not found in tracking, assume it's freed (or never tracked)
    return true;
}

bool boot_all_freed(void) {
    for (size_t i = 0; i < tracked_count; i++) {
        if (!tracked_ptrs[i].is_freed) {
            return false;
        }
    }
    return true;
}

void boot_reset_tracking(void) {
    tracked_count = 0;
}