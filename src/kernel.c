#include <stdint.h>

#define COM1 0x3F8u

static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static void serial_init(void)
{
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xC7);
    outb(COM1 + 4, 0x0B);
}

static void serial_write_char(char c)
{
    for (uint32_t spin = 0; spin < 1000000u; ++spin) {
        if ((inb(COM1 + 5) & 0x20u) != 0u) {
            outb(COM1, (uint8_t)c);
            return;
        }
    }
}

static void serial_write(const char *text)
{
    while (*text != '\0') {
        if (*text == '\n') {
            serial_write_char('\r');
        }
        serial_write_char(*text++);
    }
}

__attribute__((noreturn))
void kernel_main(void)
{
    serial_init();
    serial_write("\nFAIT LINUX kernel booted.\n");
    serial_write("Independent by design.\n");
    serial_write("Milestone: early x86_64 entry and serial output.\n");

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
