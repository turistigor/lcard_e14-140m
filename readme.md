
# Building lcard

## Supported compilers

| OS      | Compiler |   
|---------|----------|   
| Windows | MSVC 19 (x86) |   

## Requirements

To work with the project, you will need to install:

- Python 3 (x86)
- Ninja
- Meson

## Windows

### Compilers used

CMake and Meson are used to build the project

| Build system | Version |
|--------------|---------|
|     Meson    |  1.0.0  |


### Installing and Configuring Meson

For Meson to work, you will need to install

- [Python 3 (x86)](https://www.python.org/downloads/windows/)
- [Ninja](https://github.com/ninja-build/ninja/releases)

You can install Meson using the installer by downloading it from the link:

- [Meson 1.0.0](https://github.com/mesonbuild/meson/releases/tag/1.0.0)


### Installing requirements

You should also install:
- python 3 dependencies:
```
pip install oyaml pyzpaq
```
- OS driver:
    - windows: https://www.lcard.ru/download/lcomp.exe
    - linux: ???

## Build

The project is assembled using build system Meson:

1) In the terminal, go to the root directory of the project

2) Enter the commands sequentially

```
meson setup -Dbuildtype=release build-release
meson compile -C build-release
meson install -C build-release 
```

## Lcard
- [Структурированная информация о софте, доки и примеры](https://www.lcard.ru/support/developer)
- [github](https://gitlab.com/l-card)
- [python github](https://github.com/GlendenCrunch/lcard-python)
- [Слабо структурированное файловое хранилище](https://www.lcard.ru/download/)
- [Вопросы по программному обеспечению изделий л кард](https://www.lcard.ru/support/download)
