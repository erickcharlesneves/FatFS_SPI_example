#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "ff.h"

// Função auxiliar para mapear FRESULT para string
static const char* FRESULT_str(FRESULT fr) {
    switch(fr) {
        case FR_OK: return "OK";
        case FR_DISK_ERR: return "Disk error";
        case FR_INT_ERR: return "Internal error";
        case FR_NOT_READY: return "Not ready";
        case FR_NO_FILE: return "No file";
        case FR_NO_PATH: return "No path";
        case FR_INVALID_NAME: return "Invalid name";
        case FR_DENIED: return "Denied";
        case FR_EXIST: return "Exists";
        case FR_INVALID_OBJECT: return "Invalid object";
        case FR_WRITE_PROTECTED: return "Write protected";
        case FR_INVALID_DRIVE: return "Invalid drive";
        case FR_NOT_ENABLED: return "Not enabled";
        case FR_NO_FILESYSTEM: return "No filesystem";
        case FR_MKFS_ABORTED: return "Mkfs aborted";
        case FR_TIMEOUT: return "Timeout";
        case FR_LOCKED: return "Locked";
        case FR_NOT_ENOUGH_CORE: return "Not enough core";
        case FR_TOO_MANY_OPEN_FILES: return "Too many open files";
        case FR_INVALID_PARAMETER: return "Invalid parameter";
        default: return "Unknown error";
    }
}

#define DEVICENAME "0:"  // Identificador do cartão SD

int main() {
    stdio_init_all();
    sleep_ms(4000);  // Aguarda 2 segundos para inicializar a conexão USB  
    printf("Iniciando teste do cartão SD...\n");

    // Debug: ler status do pin de detect (GP15)
    const uint DET_GPIO = 15;
    gpio_init(DET_GPIO);
    gpio_set_dir(DET_GPIO, GPIO_IN);
    // Se o socket não fornece pull, habilite pull-up interno para leitura estável
    gpio_pull_up(DET_GPIO);

    int det_lvl = gpio_get(DET_GPIO);
    printf("DEBUG: DET GP%u level = %d (1 = high, 0 = low)\n", DET_GPIO, det_lvl);
    if (det_lvl) {
        printf("Cartão SD não detectado! Verifique a conexão.\n");
        while (true) sleep_ms(1000);
    } else {
        printf("Cartão SD detectado.\n");
    }

    // Monta o sistema de arquivos do SD
    FATFS fs;
    FRESULT fr = f_mount(&fs, DEVICENAME, 1);
    if (fr != FR_OK) {
        printf("Erro em f_mount: %s (%d)\n", FRESULT_str(fr), fr);
        while (true) sleep_ms(1000);
    }
    printf("Cartão SD montado com sucesso.\n");

    // Abre ou cria o arquivo hello.txt na raiz do cartão SD
    FIL file;
    fr = f_open(&file, "hello.txt", FA_WRITE | FA_CREATE_ALWAYS);
    if (fr != FR_OK) {
        printf("Erro em f_open (hello.txt): %s (%d)\n", FRESULT_str(fr), fr);
        while (true) sleep_ms(1000);
    }
    printf("Arquivo 'hello.txt' aberto/criado com sucesso.\n");

    // Escreve "Hello world!" no arquivo
    const char *msg = "Hello world!\n";
    UINT bw;
    fr = f_write(&file, msg, strlen(msg), &bw);
    if (fr != FR_OK || bw != strlen(msg)) {
        printf("Erro em f_write: %s (%d)\n", FRESULT_str(fr), fr);
        f_close(&file);
        while (true) sleep_ms(1000);
    }
    printf("Mensagem escrita no arquivo com sucesso.\n");

    // Fecha o arquivo
    fr = f_close(&file);
    if (fr != FR_OK) {
        printf("Erro em f_close: %s (%d)\n", FRESULT_str(fr), fr);
        while (true) sleep_ms(1000);
    }
    printf("Arquivo fechado com sucesso.\n");

    printf("Teste do cartão SD concluído.\n");

    // Loop infinito para manter o programa executando
    while (true) {
        sleep_ms(1000);
    }
    
    return 0;
}