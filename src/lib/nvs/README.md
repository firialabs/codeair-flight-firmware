# NVS

Non-volatile storage in flash, from the Zephyr project's NVS subsystem
(`subsys/fs/nvs`), with Zephyr's kernel and device dependencies replaced by
the small platform API in `nvs_flash.h`. Used for CodeAIR's parameter and
configuration storage (`src/utils/src/nvm.c`, `src/hal/src/storage_nvm.c`).

Licensed under the Apache License, Version 2.0 (SPDX: Apache-2.0), as each
file states; the Zephyr copyright holders are named in each file. The
full text is in LICENSE beside this file. Apache-2.0
code may be combined into a GPLv3 work such as this firmware.
