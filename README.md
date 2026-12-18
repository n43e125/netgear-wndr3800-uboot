# Netgear WNDR3800 U-Boot

A playground for U-Boot on the Netgear WNDR3800 router.

| Version | Details |
| --- | --- |
| **Current Version** | **2008.10: Rebased to U-Boot 2008.10 with Netgear-specific changes merged.**<br>&bull; Replace board spcific Lzma implementation with upstream one.<br>&bull; Tidy up Bootstrap. |
| **History Versions** | **1.3.4: Rebased to U-Boot 1.3.4 with Netgear-specific changes merged.**<br>&bull; Fixed several compiler warnings.<br>&bull; Adapted AR7100-series `CFG_HZ` and `CFG_MIPS_TIMER_FREQ`.<br><br>**1.3.3: Rebased to U-Boot 1.3.3 with Netgear-specific changes merged.**<br>&bull; Move some board-specific assembler into separate files.<br>&bull; Fixed net/net.c: validate IPv4 checksum using actual header length.<br>&bull; Changed start.S cache initialization back to mips_cache_reset.<br>&bull; Changed the cache flush call in cmd_bootm.c for AR7100 and AR7240.<br><br>**1.3.2: Rebased OEM source changes to U-Boot 1.3.2.**<br><br>**1.3.1: Rebased OEM source changes to U-Boot 1.3.1.**<br>&bull; Adapted board/ar7100, cpu/mips, and fs/squashfs Makefile style.<br>&bull; Adjusted object lists in some Netgear-modified Makefiles.<br><br>**1.3.0: Rebased OEM source changes to U-Boot 1.3.0.**<br>&bull; Changed the object linking order by moving common/libcommon.a downwards to match official U-Boot linking order.<br>&bull; Removed the unused conditional linking parameter KERNELVER.<br>&bull; Updated Netgear command definitions from CONFIG_COMMANDS and CFG_CMD_ to CONFIG_CMD_XXX.<br>&bull; Fixed compiler warnings in Netgear-specific implementations.<br><br>**1.1.5: Rebased the OEM changes to official U-Boot 1.1.5.** |
| **Original Version** | **1.1.4: The first build of the initial source.** |

## Contents

- [Netgear WNDR3800 U-Boot](#netgear-wndr3800-u-boot)
  - [Contents](#contents)
  - [Device layout](#device-layout)
  - [Source](#source)
  - [Toolchain](#toolchain)
  - [Build](#build)
  - [Flashing](#flashing)
  - [Boot log](#boot-log)

## Device layout

| Component | Size / location |
|:--|:--|
| NOR flash | 16 MiB |
| RAM | 128 MiB |
| U-Boot | 320 KiB at the start of flash |
| U-Boot environment (`uboot_env`) | 128 KiB, immediately after U-Boot |

See the [OpenWrt WNDR3800 device page](https://openwrt.org/toh/netgear/wndr3800) for additional device information.

## Source

The source comes from the U-Boot directory in Netgear's GPL release:
[`WNDR3800-V1.0.0.52_gpl_src/u-boot/`](https://www.downloads.netgear.com/files/GPL/WNDR3800-V1.0.0.52_gpl_src.tar.bz2.zip).
The archive contains both Linux and U-Boot source. The download link may no longer work.

## Toolchain

- GCC 3.4.4
- uClibc 0.9.28

The toolchain is built as part of the full `WNDR3800-V1.0.0.52_gpl_src/` project.
A prebuilt archive, `staging_dir_mips-gcc-3.4.4-uclibc-0.9.28.tar.xz`, is available in the `toolchains/` directory of the repository. Extract it outside this repository, for example to a sibling directory:

```text
../staging_dir_mips-gcc-3.4.4-uclibc-0.9.28
```

Add the toolchain's `bin` directory to `PATH` before building.

## Build

Run these commands from the repository root:

```sh
export BUILD_TOPDIR="$(pwd)"
export STAGING_DIR="$BUILD_TOPDIR/tmp"

make distclean
make hw29763654p16p128_config
make CROSS_COMPILE=mips-linux-

# Create a 320 KiB flash image padded with 0xFF.
IMAGE="$(basename "$PWD").bin"
head -c 327680 /dev/zero | tr '\000' '\377' > "$IMAGE"

# Copy U-Boot into the image without truncating the padded file.
dd conv=notrunc if=u-boot.bin of="$IMAGE"
```

The resulting image is named after the repository directory (for example, `netgear-wndr3800-uboot.bin`).

The repository also includes the prebuilt image, `netgear-wndr3800-uboot.bin`, and linker map, `u-boot.map` in `artifacts/` directory.

## Flashing

> **Warning:** Writing U-Boot to flash can brick the router if the image or flash address is wrong. Verify the target model and image, and keep a recovery plan before proceeding.

If a working U-Boot is available, it can be used to flash the new image. The following is an example session; it assumes the router is `192.168.1.1` and the TFTP server is `192.168.1.2`:

<pre><code>ar7100> <strong>setenv ipaddr 192.168.1.1</strong>
ar7100> <strong>setenv serverip 192.168.1.2</strong>
ar7100> <strong>ping ${serverip}</strong>
Trying eth0
: unit 0 phy is up...RGMii 1000Mbps full duplex
#259:ag7100_set_mac_from_link
: pll reg 0x18050010: 0x11110000  
: cfg_1: 0x1ff0000
: cfg_2: 0x3ff
: cfg_3: 0x8001ff
: cfg_4: 0xffff
: cfg_5: 0x2fffef
: done cfg2 0x7215 ifctl 0x40605060 miictrl 0x22 
Using eth0 device
host 192.168.1.2 is alive
ar7100> <strong>tftp 0x80060000 netgear-wndr3800-uboot.bin</strong>
Trying eth0
: unit 0 phy is up...RGMii 1000Mbps full duplex
#259:ag7100_set_mac_from_link
: pll reg 0x18050010: 0x11110000  
: cfg_1: 0x1ff0000
: cfg_2: 0x3ff
: cfg_3: 0x8001ff
: cfg_4: 0xffff
: cfg_5: 0x2fffef
: done cfg2 0x7215 ifctl 0x40605060 miictrl 0x22 
Using eth0 device
TFTP from server 192.168.1.2; our IP address is 192.168.1.1
Filename 'netgear-wndr3800-uboot.bin'.
Load address: 0x80060000
Loading: #######################
done
Bytes transferred = 327680 (50000 hex)
ar7100> <strong>erase 0xbf000000 +50000</strong>
Erase Flash from 0xbf000000 to 0xbf04ffff in Bank # 1 
First 0x0 last 0x4 sector size 0x10000
   4
Erased 5 sectors
ar7100> <strong>cp.b 0x80060000 0xbf000000 0x50000</strong>
Copy to Flash... write addr: bf000000
done
ar7100> <strong>reset</strong>

Resetting...
</code></pre>

## Boot log

```text
U-Boot 2008.10-00002-gb14cb93c8d2 (Dec 18 2026 - 20:33:55)

DNI HW ID: 29763654 flash 16MB RAM 128MB (ar7100) U-boot dni25 V0.1
DRAM:  b8050000: 0xc0140180
128 MB
Top of RAM usable for U-Boot at: 88000000
Reserving 270k for U-Boot at: 87fbc000
Reserving 192k for malloc() at: 87f8c000
Reserving 44 Bytes for Board Info at: 87f8bfd4
Reserving 36 Bytes for Global Data at: 87f8bfb0
Reserving 128k for boot params() at: 87f6bfb0
Stack Pointer at: 87f6bf98
Now running in RAM - U-Boot at: 87fbc000
id read 0x100000ff
flash size 16MB, sector count = 256
Flash: 16 MB
In:    serial
Out:   serial
Err:   serial
Net:   ag7100_enet_initialize...
CHH:mac: 0 if: 2
CHH:mac:verify: 0 if: 00000002
: cfg1 0xf cfg2 0x7014
in rtl8366s_phy_setup mac=0
after rtl8366s_initChip ret=0
eth0: 04:a1:51:b7:67:7b
eth0 up
CHH:mac: 1 if: 1
CHH:mac:verify: 1 if: 00000001
: cfg1 0xf cfg2 0x7014
in rtl8366s_phy_setup mac=1
eth1: 04:a1:51:b7:67:7c
eth1 up
eth0, eth1
Trying eth0
: unit 0 phy is up...RGMii 1000Mbps full duplex
#259:ag7100_set_mac_from_link
: pll reg 0x18050010: 0x11110000  
: cfg_1: 0x1ff0000
: cfg_2: 0x3ff
: cfg_3: 0x8001ff
: cfg_4: 0xffff
: cfg_5: 0xfffef
: done cfg2 0x7215 ifctl 0x40605060 miictrl 0x22 

 Client starts...[Listening] for ADVERTISE...TTT
Retry count exceeded; boot the image as usual

 nmrp server is stopped or failed !
Hit any key to stop autoboot:  0 
ar7100>
```
