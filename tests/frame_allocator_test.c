#include "frame_allocator.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint8_t bitmap[2] = {0u, 0u};
    fait_frame_allocator_t allocator = {0};
    uint64_t first = 0u;
    uint64_t second = 0u;

    assert(!fait_frame_allocator_init(&allocator, bitmap, sizeof(bitmap), 0x1001u, 9u));
    assert(!fait_frame_allocator_init(&allocator, bitmap, 1u, 0x1000u, 9u));
    assert(fait_frame_allocator_init(&allocator, bitmap, sizeof(bitmap), 0x1000u, 9u));
    assert(fait_frame_free_count(&allocator) == 9u);

    assert(fait_frame_alloc(&allocator, &first));
    assert(first == 0x1000u);
    assert(fait_frame_alloc(&allocator, &second));
    assert(second == 0x2000u);
    assert(fait_frame_free_count(&allocator) == 7u);

    assert(!fait_frame_free(&allocator, first + 1u));
    assert(!fait_frame_free(&allocator, 0x9000u));
    assert(fait_frame_free(&allocator, first));
    assert(!fait_frame_free(&allocator, first)); /* double free */
    assert(fait_frame_free_count(&allocator) == 8u);

    assert(fait_frame_alloc(&allocator, &first));
    assert(first == 0x1000u);

    for (size_t i = 0u; i < 7u; ++i) {
        uint64_t address = 0u;
        assert(fait_frame_alloc(&allocator, &address));
    }
    assert(fait_frame_free_count(&allocator) == 0u);
    assert(!fait_frame_alloc(&allocator, &first));

    puts("FAIT frame allocator tests: PASS");
    return 0;
}
