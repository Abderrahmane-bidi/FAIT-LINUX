#ifndef FAIT_FRAME_ALLOCATOR_H
#define FAIT_FRAME_ALLOCATOR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * A small bitmap-based physical-frame allocator.
 *
 * The caller supplies the bitmap storage and the physical address range.
 * Bootloader memory-map parsing and reservation of kernel/firmware regions
 * must happen before this allocator is used by the kernel.
 */
typedef struct {
    uint8_t *bitmap;
    size_t frame_count;
    size_t free_count;
    size_t search_hint;
    uint64_t base_address;
    bool initialized;
} fait_frame_allocator_t;

bool fait_frame_allocator_init(
    fait_frame_allocator_t *allocator,
    uint8_t *bitmap,
    size_t bitmap_bytes,
    uint64_t base_address,
    size_t frame_count
);

bool fait_frame_alloc(fait_frame_allocator_t *allocator, uint64_t *address);
bool fait_frame_free(fait_frame_allocator_t *allocator, uint64_t address);
size_t fait_frame_free_count(const fait_frame_allocator_t *allocator);

#endif
