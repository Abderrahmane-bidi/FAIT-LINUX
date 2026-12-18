#include "frame_allocator.h"

#define FAIT_PAGE_SIZE 4096u

static bool bit_is_set(const uint8_t *bitmap, size_t index)
{
    return (bitmap[index / 8u] & (uint8_t)(1u << (index % 8u))) != 0u;
}

static void bit_set(uint8_t *bitmap, size_t index)
{
    bitmap[index / 8u] |= (uint8_t)(1u << (index % 8u));
}

static void bit_clear(uint8_t *bitmap, size_t index)
{
    bitmap[index / 8u] &= (uint8_t)~(uint8_t)(1u << (index % 8u));
}

bool fait_frame_allocator_init(
    fait_frame_allocator_t *allocator,
    uint8_t *bitmap,
    size_t bitmap_bytes,
    uint64_t base_address,
    size_t frame_count)
{
    size_t required_bytes;

    if (allocator == NULL || bitmap == NULL || frame_count == 0u) {
        return false;
    }
    if ((base_address % FAIT_PAGE_SIZE) != 0u) {
        return false;
    }
    if (frame_count > (SIZE_MAX - 7u)) {
        return false;
    }

    required_bytes = (frame_count + 7u) / 8u;
    if (bitmap_bytes < required_bytes) {
        return false;
    }
    if ((uint64_t)frame_count > (UINT64_MAX - base_address) / FAIT_PAGE_SIZE) {
        return false;
    }

    for (size_t i = 0u; i < required_bytes; ++i) {
        bitmap[i] = 0xFFu;
    }

    /* Padding bits beyond frame_count must never be allocated. */
    if ((frame_count % 8u) != 0u) {
        uint8_t valid_mask = (uint8_t)((1u << (frame_count % 8u)) - 1u);
        bitmap[required_bytes - 1u] &= valid_mask;
    }

    allocator->bitmap = bitmap;
    allocator->frame_count = frame_count;
    allocator->free_count = frame_count;
    allocator->search_hint = 0u;
    allocator->base_address = base_address;
    allocator->initialized = true;
    return true;
}

bool fait_frame_alloc(fait_frame_allocator_t *allocator, uint64_t *address)
{
    size_t start;

    if (allocator == NULL || address == NULL || !allocator->initialized ||
        allocator->free_count == 0u) {
        return false;
    }

    start = allocator->search_hint;
    for (size_t scanned = 0u; scanned < allocator->frame_count; ++scanned) {
        size_t index = start + scanned;
        if (index >= allocator->frame_count) {
            index -= allocator->frame_count;
        }

        if (bit_is_set(allocator->bitmap, index)) {
            bit_clear(allocator->bitmap, index);
            allocator->free_count--;
            allocator->search_hint = index + 1u;
            if (allocator->search_hint == allocator->frame_count) {
                allocator->search_hint = 0u;
            }
            *address = allocator->base_address +
                       ((uint64_t)index * FAIT_PAGE_SIZE);
            return true;
        }
    }

    return false;
}

bool fait_frame_free(fait_frame_allocator_t *allocator, uint64_t address)
{
    uint64_t offset;
    uint64_t frame_index;

    if (allocator == NULL || !allocator->initialized ||
        address < allocator->base_address) {
        return false;
    }

    offset = address - allocator->base_address;
    if ((offset % FAIT_PAGE_SIZE) != 0u) {
        return false;
    }

    frame_index = offset / FAIT_PAGE_SIZE;
    if (frame_index >= allocator->frame_count) {
        return false;
    }

    if (bit_is_set(allocator->bitmap, (size_t)frame_index)) {
        return false; /* Reject a double free. */
    }

    bit_set(allocator->bitmap, (size_t)frame_index);
    allocator->free_count++;
    if ((size_t)frame_index < allocator->search_hint) {
        allocator->search_hint = (size_t)frame_index;
    }
    return true;
}

size_t fait_frame_free_count(const fait_frame_allocator_t *allocator)
{
    if (allocator == NULL || !allocator->initialized) {
        return 0u;
    }
    return allocator->free_count;
}
