inc = include_directories('api_cpp', 'wlcomp_x64/include')

# Установим файлы для сборки
src = [
    'tests/check_cpp.cpp',

    'api_cpp/LcardAdcReader.h',
    'api_cpp/LcardAdcReader.cpp',
    'api_cpp/LcardAdcSettings.h',
    'api_cpp/LcardAdcSettings.cpp',

    'wlcomp_x64/include/ioctl.h',
    'wlcomp_x64/include/e140cmd.h',
    'wlcomp_x64/include/ifc_ldev.h',
    'wlcomp_x64/include/create.cpp',
    'wlcomp_x64/include/create.h',
    'wlcomp_x64/include/lguids.cpp',
]

current_dir = meson.current_source_dir()

# Добавим wlcomp64.lib
cpp = meson.get_compiler('cpp')
deps = cpp.find_library('wlcomp64', dirs : current_dir + '/wlcomp_x64/lib', required : true)

# Тестовое приложение, выводит данные в консоль
lcardCmd_x64 = executable('lcardCmd_x64',
    sources: src, 
    include_directories: inc,
    dependencies : deps
)

# Добавим pybind11
pybind11 = subproject('pybind11')
pybind11_dep = pybind11.get_variable('pybind11_dep')

src_pybind = 'api_py/Pybind.cpp'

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