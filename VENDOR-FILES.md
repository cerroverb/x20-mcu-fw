# Vendor files (not included)

This repo holds the analysis only. The ASUS/ITE firmware image and update tool are not redistributed here. Get them from ASUS and verify the SHA-256 so you know your copy matches the one analyzed.

## Where to get it

- ASUS support site: the ROG Xbox Ally X device page, Driver & Tools, section BIOS & FIRMWARE, "ROG MCU Firmware Update tool" (version V322). Or install it through Armoury Crate SE.
- The download is `ROGMCUFWupdate_V322_18143_1.zip`. It unzips to `ASUSMCUFWUpdateTool_OneKey_RC74XA_V322.exe`, a self-extractor that contains the tool and the firmware payload `fw/FGA80101.RC74XA.322.bin`.

## SHA-256

```
30fb4cb99ebf18cc461f5a7718f4675665463ac6cb0537f165b1ce9d6d982657  ROGMCUFWupdate_V322_18143_1.zip
9ef600878d36078fce94fee4724e4b607464e854fad19aff456999930dde57f9  ASUSMCUFWUpdateTool_OneKey_RC74XA_V322.exe
b25c67916d7cbbba56d174cd96f41d13453cff0b2ef21348d25298a1c8155dcb  ASUSMCUFWUpdateTool.exe (inside the self-extractor)
384dd9654da1ebb5f816daba2c14aab2cfd122d787be2e4fe10d193da36ace12  fw/FGA80101.RC74XA.322.bin (256 KiB, both banks)
```

## Reproduce the bank images this repo analyzes

`fw/FGA80101.RC74XA.322.bin` is 262144 bytes, the two 128 KiB banks concatenated. Split it:

```
head -c 131072 FGA80101.RC74XA.322.bin > keyA.bin          # bank A, flash 0x00000-0x1ffff
tail -c 131072 FGA80101.RC74XA.322.bin > keyB.bin          # bank B, flash 0x20000-0x3bfff region
```

```
5d4dc0c38c508896ac5624c6c938e323e4191f533597bcad6dcacd75720a2ed2  keyA.bin  (bank A, == slot A)
c1664f484bab78d60440e4c2518b98b60d0446950d3de34031da5b832aa0c6b6  keyB.bin  (bank B, == slot B)
```

The disassembly and the data map in `decomp/` and `ana/` are taken from bank A (`keyA.bin`).
