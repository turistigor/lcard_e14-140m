inc = include_directories('.', 'include')

# Установим файлы для сборки
src = [
    'main.cpp',
    'LcardAdcReader.h',
    'LcardAdcReader.cpp',
    'LcardAdcSettings.h',
    'LcardAdcSettings.cpp',
    'include/ioctl.h',
    'include/e140cmd.h',
    'include/ifc_ldev.h',
    'include/create.cpp',
    'include/create.h',
    'include/lguids.cpp',
]

current_dir = meson.current_source_dir()

# Добавим wlcomp64.lib
cpp = meson.get_compiler('cpp')
deps = cpp.find_library('wlcomp64', dirs : current_dir + '/lib', required : true)

# Тестовое приложение, выводит данные в консоль
lcardCmd_x64 = executable('lcardCmd_x64',
    sources: src, 
    include_directories: inc,
    dependencies : deps
)

# Добавим pybind11
pybind11 = subproject('pybind11')
pybind11_dep = pybind11.get_variable('pybind11_dep')

src_pybind = 'Pybind.cpp'

# Добавим python
pymod = import('python')
py = pymod.find_installation('python3')
py3_dep = py.dependency()

# pyd-файл
py.extension_module('lcard',
    install: true,
    sources: [src, src_pybind],
    include_directories: inc,
    subdir: current_dir,
    dependencies: [deps, pybind11_dep, py3_dep]
)