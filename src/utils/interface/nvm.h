//
// SPDX-License-Identifier: GPL-3.0-only (Firia Labs, 5/28/24)
//

#pragma once

#include <stdio.h>
#include <stdint.h>

ssize_t nvm_read(uint16_t id, void *data, size_t size);
ssize_t nvm_write(uint16_t id, const void *data, size_t size);
int nvm_erase(uint16_t id);
void nvm_init(void);


