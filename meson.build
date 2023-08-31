project('stw-probe-lcard',
        ['cpp'],
        default_options : ['cpp_std=c++20', 'b_ndebug=if-release'],
        version: '0.1.0')

# Установим файлы для сборки
includes = include_directories('src', 'include')
src = [
    'src/LcardAdcReader.h',
    'src/LcardAdcReader.cpp',
    'src/stw-probe-lcard.cpp',
    'include/Lusbapi.h',
    'include/LusbapiTypes.h',
    'src/Pybind.cpp'
]

project_dir = meson.project_source_root()


# Добавим Lusbapi.lib
cpp = meson.get_compiler('cpp')
deps = cpp.find_library('Lusbapi', dirs : project_dir + '/include', required : true)


#lcard = executable('lcard',
   # sources: src, 
   # include_directories: includes,
   # dependencies : deps
#)

# Добавим pybind11
pybind11 = subproject('pybind11')
pybind11_dep = pybind11.get_variable('pybind11_dep')


# Добавим python
pymod = import('python')
py = pymod.find_installation('python3')

py.extension_module('lcard',
    install: true,
    sources: src, 
    subdir: project_dir,
    include_directories: includes,
    dependencies : [deps, pybind11_dep]
)

