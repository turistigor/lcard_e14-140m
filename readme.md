# Adc Lcard E14-140M
C++ and Python API for the Lcard E14-140M devices.


## The table of content

Steps to build a library with the API:
- Setup [requirements](#requirements)
- [Compile](#compile) the library
- [Create a whl-package](#deploy)

Additional information:
- [Development](#development)
- [Lcard secret knowledge](#lcard-secret-knowledge)

### Requirements

To work with the project, you will need to install:
- [Compiler](#supported-compilers)
- [Python 3 (x86)](https://www.python.org/downloads/windows/)
- [Ninja](https://github.com/ninja-build/ninja/releases)
- [Meson 1.0.0](https://github.com/mesonbuild/meson/releases/tag/1.0.0)
- [Python dependencies](#python-dependencies)
- [Lcard drivers](#lcard-drivers)

### Supported compilers

| OS      | Compiler |   
|---------|----------|   
| Windows | MSVC 19 (x86) |

### Python dependencies
```
pip install oyaml pyzpaq
```

### Lcard drivers
- OS driver:
    - windows: [lcomp](https://www.lcard.ru/download/lcomp.exe)
    - linux:
        - install the following packages from [here](https://build.opensuse.org/project/show/home:l-card) or from [here](https://download.opensuse.org/repositories/home:/l-card/):
            - [lcomp-dkms](https://build.opensuse.org/package/show/home:l-card/lcomp-dkms)
            - [liblcomp](https://build.opensuse.org/package/show/home:l-card/liblcomp)
            - [liblcomp-dev](https://download.opensuse.org/repositories/home:/l-card/Debian_9.0/amd64/liblcomp1-dev_1.58.2_amd64.deb)

## Compile

The project is assembled using build system Meson:

```
cd <project_dir>
meson setup -Dbuildtype=release build-release
meson compile -C build-release
meson install -C build-release 
cd build-release/deploy
poetry build
```

## Deploy

The result of executing the command "Poetry build" is the package *.whl:
"lcard-e14-140m-0.1.0-cp310-cp310-manylinux_2_36_x86_64.whl"

Where, the wheel file name is - {distribution}-{version}-{build tag}-{python tag}-{abi tag}-{platform tag}.whl
Here "platform tag" means - wheel tagged manylinux_x_y shall work on any distro linux based on glibc>=x.y

## Development
### Format
To run clang-format run the command:
```shell
clang-format -i ./src/**/*.cpp ./src/**/*.h
```

[Usefull tool](https://zed0.co.uk/clang-format-configurator/) to visualize settings.

## Lcard secret knowledge
The ADC device has a buffer (`HWB`). The program has its own buffer (big ring buffer, `BRB`). The ADC can be configured to use 16 or 32 physical channels. A user can configure the application to read some of them through the logical channels. Example: physical channels 5 and 6 can be read from logical channels 0 and 1.

`BRB structure`:

```mermaid
block-beta
columns 5
    IrqStep_1
    IrqStep_2
    block: IrqStep_3
        HWB_1
        HWB_2
        HWB_s["..."]
    end
    block: IrqStep_4
        ch_1_1["ch_0"]
        ch_1_2["ch_1"]
        ch_1_s["..."]
        ch_2_1["ch_0"]
        ch_2_2["ch_1"]
        ch_2_s["..."]
    end
    IrqSteps["..."]
```

`ch_x` - measure from the ADC logical channel, x - logical number.

`IrqStep` - a copy of the HWB buffer in the PC RAM. Its size `MUST` be: 
- equal with HWB size, otherwise Windows falls with smth like BSOD;
- is a multiple of logical channels count;
- is a multiple of 32;

Example:
- ADC was configured to use 32 physical channels;
- the user configured its application to use 3 logical channels;
- then IrqStep can be: 3 x 32, (3 x 32) x 2 , etc.

There are several parameters which manage mentioned buffers. They are declared in the [`ADC_PAR` structure](./src/wlcomp_x64/include/ioctl.h):
- `FIFO` - the size of the HWB;
- `IrqStep` - same as described above;
- `Pages` - count of IreqSteps in ths BRB, `MUST` be greater than 1, otherwise BSB reading failed.


### References:
- Well-structured software information, [доки и примеры](https://www.lcard.ru/support/developer)
- [How to use Linux repos](https://www.lcard.ru/download/lcard_linux_distributions.pdf) 
- Source codes [github ](https://gitlab.com/l-card)
- Python examples [github](https://github.com/GlendenCrunch/lcard-python)
- Weak-structured [files: manuals, libs, drivers, etc.](https://www.lcard.ru/download/)
- [FAQ](https://www.lcard.ru/support/download)