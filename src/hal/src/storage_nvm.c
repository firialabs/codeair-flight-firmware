/**
 * ,---------,       ____  _ __
 * |  ,-^-,  |      / __ )(_) /_______________ _____  ___
 * | (  O  ) |     / __  / / __/ ___/ ___/ __ `/_  / / _ \
 * | / ,--´  |    / /_/ / / /_/ /__/ /  / /_/ / / /_/  __/
 *    +------`   /_____/_/\__/\___/_/   \__,_/ /___/\___/
 *
 * Crazyflie control firmware
 *
 * Copyright (C) 2019 - 2020 Bitcraze AB
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, in version 3.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 *
 *
 * storage.c: Key/Buffer persistent storage
 *
 */

#include "storage.h"
#include "param.h"

#include "kve/kve.h"


#include "i2cdev.h"
#include "eeprom.h"

#include <string.h>

#define TRACE_MEMORY_ACCESS 0

#if !TRACE_MEMORY_ACCESS
#define DEBUG_MODULE "STORAGE"
#endif
#include "debug.h"
#include "nvs.h"
#include "nvm.h"

// Memory organization

// Low level memory access

#define STORAGE_FIRST_ID 2 // not using 0, and ID 1 is for config
#define STORAGE_MAX_ENTRIES 10000

// at init, we'll scan through the nvm entries to find the max id, then keep it updated
static uint16_t max_storage_id;

static bool isInit = false;

static int32_t findIdForKey(const char* key) {
    for (int i = STORAGE_FIRST_ID; i <= max_storage_id; i++) {
        char k[30];
        ssize_t length = nvm_read(i, k, 30);
        if (length > 0 && strcmp(k, key) == 0) {
            return i;
        }
    }
    return -1;
}

void storageInit()
{
    max_storage_id = STORAGE_FIRST_ID;
    for (int i = STORAGE_MAX_ENTRIES + STORAGE_FIRST_ID; i > STORAGE_FIRST_ID;) {
        i -= 1;
        ssize_t length = nvm_read(i, NULL, 0);
        if (length > 0) {
            max_storage_id = i;
            break;
        }
    }
    isInit = true;
}

bool storageTest()
{
    bool pass = true;
    DEBUG_PRINT("Storage check %s.\n", pass?"[OK]":"[FAIL]");
    return pass;
}

bool storageStore(const char* key, const void* buffer, size_t length)
{
    if (!isInit) {
        return false;
    }

    if (max_storage_id >= STORAGE_MAX_ENTRIES + STORAGE_FIRST_ID - 1) {
        DEBUG_PRINT("Error: Storage full!\n");
        return false;
    }

    struct {
        char key[30];
        uint8_t data[length];
    } sv;

    strncpy(sv.key, key, 30);
    memcpy(sv.data, buffer, length);

    // See if this particular key is already in storage
    int32_t id = findIdForKey(key);
    ssize_t written = 0;
    if (id >= STORAGE_FIRST_ID) {
        //reuse id
        written = nvm_write(id, &sv, sizeof(sv));
    } else {
        //increment max and store new key there
        max_storage_id += 1;
        written = nvm_write(max_storage_id, &sv, sizeof(sv));
    }

    return written == sizeof(sv);
}


bool storageForeach(const char *prefix, storageFunc_t func)
{
    if (!isInit) {
        return 0;
    }

    for (int i = STORAGE_FIRST_ID; i <= max_storage_id; i++) {
        char k[30];
        // Try to read just the key
        ssize_t length = nvm_read(i, k, 30);
        // If we got something, compare beginning of key to prefix
        if (length > 0 && strncmp(k, prefix, strlen(prefix)) == 0) {
            struct {
                char key[30];
                uint8_t data[length-30];
            } sv;
            length = nvm_read(i, &sv, sizeof(sv));
            if (length > 0) {
                if (!func(sv.key, sv.data, length - 30)) {
                    return false;
                }
            }
        }
    }
    return true;
}

size_t storageFetch(const char *key, void* buffer, size_t length)
{
  if (!isInit) {
    return 0;
  }

  int32_t id = findIdForKey(key);

  if (id < 0) {
    return 0;
  }

  struct {
      char key[30];
      uint8_t data[length];
  } sv;

  ssize_t result = nvm_read(id, &sv, sizeof(sv));

  return result-30;
}

bool storageDelete(const char* key)
{
  if (!isInit) {
    return false;
  }

  int32_t id = findIdForKey(key);

  if (id < 0) {
    return false;
  }

  return nvm_erase(id) == 0;
}

bool storageReformat() {
    return true;
}

void storagePrintStats()
{
#if 0
  kveStats_t stats;


  //kveGetStats(&kve, &stats);



  DEBUG_PRINT("Used storage: %d item stored, %d Bytes/%d Bytes (%d%%)\n", stats.totalItems, stats.itemSize, stats.totalSize, (stats.itemSize*100)/stats.totalSize);
  DEBUG_PRINT("Fragmentation: %d%%\n", stats.fragmentation);
  DEBUG_PRINT("Efficiency: Data: %d Bytes (%d%%), Keys: %d Bytes (%d%%), Metadata: %d Bytes (%d%%)\n",
    stats.dataSize, (stats.dataSize*100)/stats.totalSize,
    stats.keySize, (stats.keySize*100)/stats.totalSize,
    stats.metadataSize, (stats.metadataSize*100)/stats.totalSize);
#endif
}

static bool storageStats;

static void printStats(void)
{
  if (storageStats) {
    storagePrintStats();

    storageStats = false;
  }
}

static bool reformatValue;

static void doReformat(void)
{
  if (reformatValue) {
    storageReformat();
  }
}

PARAM_GROUP_START(system)

/**
 * @brief Set to nonzero to dump CPU and stack usage to console
 */
PARAM_ADD_WITH_CALLBACK(PARAM_UINT8, storageStats, &storageStats, printStats)

/**
 * @brief Set to nonzero to re-format the storage. Warning: all data will be lost!
 */
PARAM_ADD_WITH_CALLBACK(PARAM_UINT8, storageReformat, &reformatValue, doReformat)

PARAM_GROUP_STOP(system)
