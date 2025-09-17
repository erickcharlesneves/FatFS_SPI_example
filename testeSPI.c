// spi_miso_test.c
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"

int main() {
    stdio_init_all();
    sleep_ms(2000);
    printf("\n=== SPI MISO / CS quick test ===\n");

    // SPI0 pins (conforme hw_config.c)
    const uint miso = 1;
    const uint mosi = 0;
    const uint sck  = 18;
    const uint cs   = 14;

    // init SPI
    spi_init(spi0, 400000); // mantenha 400kHz para testar
    spi_set_format(spi0, 8, 0, 0, SPI_MSB_FIRST); // modo 0
    gpio_set_function(miso, GPIO_FUNC_SPI);
    gpio_set_function(mosi, GPIO_FUNC_SPI);
    gpio_set_function(sck, GPIO_FUNC_SPI);

    // init CS como GPIO (controlamos manualmente)
    gpio_init(cs);
    gpio_set_dir(cs, GPIO_OUT);
    gpio_put(cs, 1); // CS inativo (HIGH)

    // small delay
    sleep_ms(100);

    for (int round = 0; round < 10; ++round) {
        uint8_t tx = 0xFF;
        uint8_t rx = 0;
        gpio_put(cs, 0); // ativa CS (LOW)
        spi_write_read_blocking(spi0, &tx, &rx, 1);
        gpio_put(cs, 1); // desativa CS
        printf("r%d: RX = 0x%02X\n", round, rx);
        sleep_ms(200);
    }

    printf("Se os RXs são 0xFF ou 0xFF/valor variando, MISO está funcionando.\n"
           "Se todos os RXs forem 0x00, MISO está preso em zero (curto) ou não alimentado.\n");
    while (1) sleep_ms(1000);
}
