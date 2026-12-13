# PocketPuTTY – Skywing Historical Archive

## About

This repository is an unofficial historical source code archive of **PocketPuTTY**, an open-source SSH and terminal emulator for Windows CE and Windows Mobile, based on the original PuTTY project.

This distribution includes contributions and fixes from Ken Johnson (Skywing), Masaki Saeki (AQUARIUM), and other PocketPuTTY contributors.

The source code was recovered from the Internet Archive (Wayback Machine) and is being republished to preserve this historical software and make it freely accessible to the community.

## Project Goals

- Preserve historical PocketPuTTY source code.
- Prevent the loss of valuable open-source software.
- Provide unrestricted public access to the recovered source code.
- Preserve the original documentation, licensing information, and contributor credits.
- Support developers, researchers, and retrocomputing enthusiasts working with Windows CE and Windows Mobile devices.
- Provide a reference for future maintenance and development of legacy terminal emulators.

This repository does not require payment, membership, subscriptions, or special access permissions from the repository maintainer.

Everyone is welcome to download, clone, study, and fork this repository under the applicable license terms.

## Source Code Recovery

The original distribution was recovered from an archived copy of Ken Johnson's (Skywing) website.

**Original website:**

http://www.nynaeve.net/

**Original download URL:**

http://www.nynaeve.net/Skywing/PocketPuTTY.zip

**Original archive filename:**

`PocketPuTTY.zip`

**Internet Archive reference:**

[Archived PocketPuTTY.zip – Wayback Machine](https://web.archive.org/web/20160317011630*/http://www.nynaeve.net/Skywing/PocketPuTTY.zip)

The archived distribution is preserved here to reduce the risk of permanent source code loss and to ensure its continued availability independently of the original hosting infrastructure.

## Original Contributors

According to the original `README.txt` included in the recovered distribution, this version contains source code and contributions from:

| Author or project | Contribution |
|---|---|
| Simon Tatham and the PuTTY development team | Original PuTTY source code |
| Aleš Berka and the PocketPuTTY development team | PocketPuTTY project and Windows CE port |
| Masaki Saeki (AQUARIUM) | Significant contributions and improvements |
| Ken Johnson (Skywing) | Fixes and contributions |
| Other contributors | Additional development and improvements |

All credit belongs to the respective original authors and contributors.

The maintainer of this archive does not claim authorship or exclusive ownership of the recovered software.

The original contributor information has been retained in [README.txt](README.txt).

## Version Information

The recovered Visual Studio project contains build configurations referencing the following PocketPuTTY development snapshot:

```text
Development snapshot 2007-02-28:r13
```

Compiler definitions:

```text
SNAPSHOT=2007-02-28
SVN_REV=13
```

These identifiers represent the snapshot referenced by the project configuration. They do not necessarily indicate the date of all subsequent modifications included in this distribution.

## Repository Contents

The recovered distribution includes:

- PocketPuTTY source code written in C.
- PuTTY terminal emulation engine.
- SSH protocol implementation.
- Telnet and raw connection support.
- Serial communication source code.
- Unicode and UTF-8 support.
- Windows CE and Windows Mobile platform-specific implementation.
- Microsoft Visual Studio 2005 project and solution files.
- ARMV4 and ARMV4I build configurations.
- Original executable.
- Original documentation and license information.

## Repository Structure

```text
pocketputty-skywing/
├── LICENSE.TXT
├── README.txt
├── README.md
├── PocketPuTTY.exe
├── terminal.c
├── terminal.h
├── ssh.c
├── ssh.h
├── settings.c
├── version.c
├── ...
└── wince/
    ├── resources/
    ├── vs2k5/
    │   ├── putty.sln
    │   └── putty.vcproj
    ├── wince_window.c
    ├── wince_device.c
    ├── wince_device.h
    ├── wince_net.c
    ├── wince_ucs.c
    ├── wince_aygshell.c
    └── ...
```

## Build Environment

The recovered source code includes a Microsoft Visual Studio 2005 project.

The original project files are located in:

```text
wince/vs2k5/putty.sln
wince/vs2k5/putty.vcproj
```

The project contains configurations for the following platforms:

| Target platform | Architecture |
|---|---|
| Smartphone 2003 | ARMV4 |
| Pocket PC 2003 | ARMV4 |
| Windows Mobile 5.0 Pocket PC SDK | ARMV4I |
| Windows Mobile 6 Professional SDK | ARMV4I |

The original development environment and corresponding Microsoft SDKs may be required to build the software.

Compatibility with other development environments, including Visual Studio 2008, has not yet been verified by the archive maintainer.

## Download and Clone

The complete source code is publicly available through GitHub.

To clone the repository:

```bash
git clone https://github.com/dszlage/pocketputty-skywing.git
```

To create a complete Git mirror for archival purposes:

```bash
git clone --mirror https://github.com/dszlage/pocketputty-skywing.git
```

Independent mirrors and archival copies are encouraged, subject to the applicable license terms.

## Preservation Policy

This repository is intended primarily for historical software preservation.

The original recovered source code, documentation, copyright notices, and license information should be preserved wherever possible.

The original files:

- `README.txt`
- `LICENSE.TXT`

have been retained.

This `README.md` has been added by the archive maintainer to document the origin, purpose, and contents of the repository.

Historical preservation and active software development are treated as separate activities. Future modifications should be clearly distinguished from the recovered historical distribution.

## License

The recovered distribution includes the original MIT license.

See [LICENSE.TXT](LICENSE.TXT) for the complete license text and copyright notices.

The license permits use, copying, modification, merging, publication, distribution, sublicensing, and sale of the software, provided that the applicable copyright and permission notices are retained.

All copyright and other intellectual property rights remain with their respective owners.

## Historical References

### PuTTY

https://www.chiark.greenend.org.uk/~sgtatham/putty/

### Original PocketPuTTY Project

http://www.pocketputty.net/

https://sourceforge.net/projects/pocketputty/

### Ken Johnson (Skywing)

http://www.nynaeve.net/

http://www.valhallalegends.com/Skywing

### Masaki Saeki (AQUARIUM)

http://www2h.biglobe.ne.jp/~m-saeki/junk/PocketPuTTY.html

### Internet Archive

https://web.archive.org/

### Related Historical Source Code Archive

https://github.com/HPC-Factor/pocketputty-source

Some historical websites may no longer be available directly. Archived copies may be accessible through the Internet Archive.

## Security Notice

PocketPuTTY is historical software containing legacy SSH protocol implementations and cryptographic algorithms.

It should not be assumed to meet current security standards.

Modern SSH servers may reject connections from this client because of unsupported or deprecated cryptographic algorithms.

The recovered executable has not been independently rebuilt or security-audited by the archive maintainer.

Use this software at your own risk, particularly when connecting to production systems.

## Disclaimer

This is an unofficial historical archive.

It is not affiliated with or endorsed by the original PuTTY developers, PocketPuTTY developers, Ken Johnson, Masaki Saeki, Microsoft, or other original contributors.

The software is provided under the terms of its original license, without warranty.

## Acknowledgements

Special thanks to all original developers and contributors who made PocketPuTTY possible, and to the Internet Archive for preserving historical software and websites that might otherwise have been lost.

Open-source software preservation helps ensure that valuable technical knowledge remains available to future generations.

**Preserved for the community. Freely accessible to everyone.**
