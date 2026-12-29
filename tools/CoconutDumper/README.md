# Coconut Dumper

Copies an IHU to a USB drive (FAT32) for [Coconut](https://github.com/ACPIAML/Coconut). It only reads
from the IHU.

Plug in the drive, open the tile and press **Dump**. The hard disk
is only dumped with **Include hard disk**. Without it, navigation and voice recognition won't work in
Coconut. The button in the corner selects everything else, or only some partitions of the hard disk.
A dump that was stopped, or lost its drive, continues with **Resume**, after the last finished part.

| On the drive | |
| --- | --- |
| `qspi/qspi.bin` | QSPI flash |
| `emmc/EMMC.img.000`... | Whole eMMC |
| `hdd/DISK.qcow2.000`... | Hard disk without its unused space, or with only some partitions |
| `hdd/DISK.img.000`... | Whole hard disk, with **Skip unused space** off |
| `system/` | Disks, registry, drivers, processes, backup memory |
| `manifest.csv` | Every part with its SHA-256, and what couldn't be read |

Coconut opens `.img.000` as it is. The parts of a `.qcow2` have to be joined first:

```powershell
cmd /c copy /b DISK.qcow2.000+DISK.qcow2.001+DISK.qcow2.002 HDD.qcow2
```

## What can't be read

The IHU's disk drivers refuse some areas: about 1 MB of data after the partition table of the eMMC, and
the last 8 MB of the hard disk. They are filled with zeros and are `locked` in the manifest.
`unreadable` is a real disk error.

## Adding something to dump

Add a kind to `Item` in `Engine.h`, an item in `Engine::Scan` and a case in `Engine::RunItem`. It shows up
in the options by itself. Anything that has sectors can be a `SectorSource`, and `CopyParts` does the rest.
