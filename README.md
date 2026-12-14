# CodeAIR flight firmware

The firmware for the flight controller of [CodeAIR](https://firialabs.com), Firia Labs'
educational drone. It is a fork of Bitcraze's
[crazyflie-firmware](https://github.com/bitcraze/crazyflie-firmware), with Firia Labs' changes for
CodeAIR's hardware on top, and it is licensed under the GNU General Public License, version 3.

CodeAIR has two processors. An ESP32-S3 runs CircuitPython and the student's programs; an
STM32F405 flight controller runs this firmware and flies the drone. The CodeAIR firmware image
that BitsWorkbench and CodeSpace write to the drone is the ESP32-S3's, and it carries a build of
this firmware inside it. When the drone starts, it checks the flight controller's version and,
if it differs, writes the copy it carries.

This repository is the complete corresponding source for the flight controller firmware in every
CodeAIR firmware image Firia Labs has published.

## Releases

| Tag | Reports itself as | In the CodeAIR firmware images |
|---|---|---|
| `CodeAIR-1.1.1` (branch `codeair-1.1.1`) | `CodeAIR 1.1.1` | November 4, 2026 and later (`codeair_11042026.bin`, `codeair_11122026.bin`, `codeair_12092026.bin`) |
| `CodeAIR-1.1` | `CodeAIR 1.1` | September 29, 2024 to July 4, 2026 |

## What Firia Labs changed

Everything is in three commits on top of Bitcraze's commit
[`d9ee34a7`](https://github.com/bitcraze/crazyflie-firmware/commit/d9ee34a78cecf2eaf8b05e0b54487cff0c7b4590)
(the 2023.11 release plus later fixes on Bitcraze's master):

1. **Add the CodeAIR platform**: CodeAIR's pinout for the motors, I2C, SPI, UARTs and
   interrupts (syslink, the link to the ESP32-S3, on UART3); a CodeAIR sensor implementation for
   the BMI088 and BMP390; the built-in optical flow (PMW3901) and ranging (VL53L1X) sensors as
   two decks, airFlow and airRanger; parameter storage in flash through Zephyr's NVS library
   (in `src/lib/nvs`, Apache-2.0); and a build that starts at the beginning of flash with no
   Crazyflie bootloader.
2. **CodeAIR 1.1**: the production board revision, with motor 1 on PB8.
3. **CodeAIR 1.1.1**: the flight controller no longer fails its self-test on boards without the
   BMP390 pressure sensor.

The Crazyflie 2 targets still build, but this fork is maintained for CodeAIR only.

## Build it

The released builds were made with Ubuntu 22.04's `gcc-arm-none-eabi` (GCC 10.3.1, package
`15:10.3-2021.07-4`). Other compiler versions build working firmware that differs in its bytes.

```bash
git clone --recursive -b codeair-1.1.1 https://github.com/firialabs/codeair-flight-firmware.git
cd codeair-flight-firmware
make codeair_b_defconfig
make -j8
```

The firmware is `build/codeair_b.bin`. More on building, flashing and debugging:
[docs/building-and-flashing/build_codeair.md](docs/building-and-flashing/build_codeair.md).

## Check it against a CodeAIR firmware image

`tools/codeair/codeair_image.py` takes the flight controller firmware out of a CodeAIR firmware
image and compares it with your build, byte for byte:

```bash
python3 tools/codeair/codeair_image.py compare codeair_12092026.bin build/codeair_b.bin
```

The build stamps the git commit it was built from into the firmware (12 characters of the commit
id and the same id as two numbers), with the branch name, the nearest tag and whether git saw
uncommitted changes. The released binaries were built from Firia Labs' own repository before this
one was published, so they carry that repository's commit ids: `69ccb22f1955` for 1.1.1 and
`f5e7506ba281` for 1.1. Built from the branch `codeair-1.1.1` with the compiler above, your build
of 1.1.1 differs from the released one in at most those 18 bytes of the version stamp and nowhere
else. To check 1.1 the same way, build its tag from a branch named `develop` in a clone made with
`--no-tags`, the way the original was built, so the branch and tag names in its stamp have the
same length. The released 1.1 also has the stamp's "modified" flag set, one byte more.

## License

GNU General Public License, version 3 (`LICENSE.txt`). Each source file states its own notice;
the NVS library in `src/lib/nvs` is under the Apache License 2.0, and the other libraries under
`vendor/` and `src/lib/` keep their own licenses.

Firia Labs and CodeAIR are trademarks of Firia Labs. Crazyflie and Bitcraze are trademarks of
Bitcraze AB; this fork is not made or endorsed by Bitcraze. Bitcraze's own documentation for the
firmware this fork is based on is at https://www.bitcraze.io/documentation/.

Questions about CodeAIR: support@firialabs.com.
