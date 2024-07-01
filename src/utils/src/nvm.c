//
// SPDX-License-Identifier: GPL-3.0-only (Firia Labs, 5/28/24)
//

#include <string.h>
#include "nvm.h"
#include "stm32f4xx_flash.h"
#include "nvs.h"
#include "nvs_config.h"
#include "FreeRTOS.h"
#include "semphr.h"

//begin and end addresses of the nonvolatile data section
//the actual data type doesn't matter much here.
extern uint8_t _start_nonvolatile_data;
extern uint8_t _end_nonvolatile_data;

static struct nvs_fs nvs;
static SemaphoreHandle_t storageMutex;

//Reserve space for novolatile memory storage
uint8_t nvm_storage[0x8000] __attribute__((section(".nonvolatile_data")));

static int32_t flash_sector(ssize_t address) {
    if (address < 0x8000000) {
        return -1;
    } else if (address < 0x8004000) {
        return FLASH_Sector_0; //0x4000
    } else if (address < 0x8008000) {
        return FLASH_Sector_1; //0x4000
    } else if (address < 0x800C000) {
        return FLASH_Sector_2; //0x4000
    } else if (address < 0x8010000) {
        return FLASH_Sector_3; //0x4000
    } else if (address < 0x8020000) {
        return FLASH_Sector_4; //0x10000
    } else if (address < 0x8040000) {
        return FLASH_Sector_5; //0x20000
    } else if (address < 0x8060000) {
        return FLASH_Sector_6; //0x20000
    } else if (address < 0x8080000) {
        return FLASH_Sector_7; //0x20000
    } else if (address < 0x80A0000) {
        return FLASH_Sector_8; //0x20000
    } else if (address < 0x80C0000) {
        return FLASH_Sector_9; //0x20000
    } else if (address < 0x80E0000) {
        return FLASH_Sector_10; //0x20000
    } else if (address < 0x8100000) {
        return FLASH_Sector_11; //0x20000
    } else {
        return -1;
    }
}
/**
 * @brief implementation of nvs_flash_erase
 * @param offset
 * @param size
 * @return
 */
int nvs_flash_erase(off_t offset, size_t size) {
    //since we initialize nvs with the absolute address of its flash sectors as the offset,
    //  offset should represent the absolute address of the sector to erase
    if ((uint8_t *)offset < &_start_nonvolatile_data || (uint8_t *)offset >= &_end_nonvolatile_data) {
        return -1;
    }
    int32_t sector = flash_sector(offset);
    FLASH_Unlock();
    FLASH_Status rc = FLASH_EraseSector(sector, VoltageRange_3);
    FLASH_Lock();
    return rc == FLASH_COMPLETE ? 0 : rc;
};

int nvs_flash_read(off_t offset, void *data, size_t len) {
    memcpy(data, (void *)offset, len);
    return 0;
}

int nvs_flash_write(off_t offset, const void *data, size_t len) {
    if ((uint8_t *)offset < &_start_nonvolatile_data || (uint8_t *)offset >= &_end_nonvolatile_data) {
        return -1;
    }
    FLASH_Unlock();
    FLASH_Status rc;
    for (size_t i = 0; i < len; i += 1) {
        rc = FLASH_ProgramByte(offset + i, ((uint8_t *) data)[i]);
        if (rc != FLASH_COMPLETE) {
            break;
        }
    }
    FLASH_Lock();
    return rc == FLASH_COMPLETE ? 0 : rc;
}

void nvm_init(void) {
    storageMutex = xSemaphoreCreateMutex();
    nvs.offset = (off_t)&_start_nonvolatile_data;
    nvs.sector_size = NVS_SECTOR_SIZE;
    nvs.sector_count = NVS_SECTOR_COUNT;
    FLASH_ClearFlag(FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR | FLASH_FLAG_PGSERR);
    xSemaphoreTake(storageMutex, portMAX_DELAY);
    nvs_mount(&nvs);
    xSemaphoreGive(storageMutex);
}

ssize_t nvm_read(uint16_t id, void *data, size_t size) {
    return nvs_read(&nvs, id, data, size);
}

ssize_t nvm_write(uint16_t id, const void *data, size_t size) {
    xSemaphoreTake(storageMutex, portMAX_DELAY);
    ssize_t rc = nvs_write(&nvs, id, data, size);
    xSemaphoreGive(storageMutex);
    return rc;
}

int nvm_erase(uint16_t id) {
    xSemaphoreTake(storageMutex, portMAX_DELAY);
    return nvs_delete(&nvs, id);
    xSemaphoreGive(storageMutex);
}