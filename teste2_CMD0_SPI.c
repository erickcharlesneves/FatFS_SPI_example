// spi_cmd0_test.c (use somente se o teste anterior não mostrou 0x00 fixo)
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include <string.h>

static uint8_t spi_transfer_one(uint8_t b) {
    uint8_t rx;
    spi_write_read_blocking(spi0, &b, &rx, 1);
    return rx;
}

int main() {
    stdio_init_all();
    sleep_ms(2000);
    const uint miso = 9, mosi = 8, sck = 18, cs = 22;
    spi_init(spi0, 400000);
    spi_set_format(spi0, 8, 0, 0, SPI_MSB_FIRST);
    gpio_set_function(miso, GPIO_FUNC_SPI);
    gpio_set_function(mosi, GPIO_FUNC_SPI);
    gpio_set_function(sck, GPIO_FUNC_SPI);
    gpio_init(cs); gpio_set_dir(cs, GPIO_OUT); gpio_put(cs, 1);

    // send >74 clocks first
    gpio_put(cs, 1);
    for (int i = 0; i < 10; ++i) spi_transfer_one(0xFF);
    sleep_ms(10);

    // CMD0 packet: 0x40 | 0, arg=0, crc=0x95
    uint8_t cmd0[] = {0x40, 0x00,0x00,0x00,0x00, 0x95};

    // assert CS low and send CMD0
    gpio_put(cs, 0);
    for (int i=0;i<6;i++) spi_transfer_one(cmd0[i]);

    // read up to 8 bytes for response (R1 may come within 8 bytes)
    uint8_t resp = 0xFF;
    for (int i=0;i<8;i++) {
        resp = spi_transfer_one(0xFF);
        printf("resp byte %d = 0x%02X\n", i, resp);
        if ((resp & 0x80) == 0) break; // R1 received when bit7==0
    }
    gpio_put(cs, 1);
    printf("Final response: 0x%02X\n", resp);
    while (1) sleep_ms(1000);
}
