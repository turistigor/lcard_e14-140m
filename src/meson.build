# Тестовое приложение, выводит данные в консоль

src_test_bin = [
    'tests/check_cpp.cpp',

    'api_cpp/LcardAdcReader.cpp',
    'api_cpp/LcardAdcSettings.cpp',
]

# Добавим библиотеку lcomp
if build_machine.system() == 'windows'
    lcomp_dir = 'lcomp/windows'
    lcomp_lib_name = 'wlcomp64'
    src_test_bin += 'lcomp/windows/bindings.cpp'
elif build_machine.system() == 'linux'
    lcomp_dir = 'lcomp/linux'
    lcomp_lib_name = 'lcomp'
    src_test_bin += 'lcomp/linux/bindings.cpp'
endif
inc_dirs = include_directories(
    'api_cpp', lcomp_dir, lcomp_dir + '/include', 'utils', 
)

cpp = meson.get_compiler('cpp')
current_dir = meson.current_source_dir()
lcomp_lib_dir = current_dir + '/' + lcomp_dir + '/lib'
lcomp_deps = cpp.find_library(lcomp_lib_name, dirs: lcomp_lib_dir, required: true)

lcardCmd_x64 = executable('lcardCmd_x64',
    sources: src_test_bin, 
    include_directories: inc_dirs,
    dependencies : lcomp_deps
)

# Сборка pyd-файла при помощи pybind
# Добавим pybind11
pybind11 = subproject('pybind11')
pybind11_deps = pybind11.get_variable('pybind11_dep')

# Добавим python
pymod = import('python')
py = pymod.find_installation('python3')
py3_deps = py.dependency()

# pyd-файл
src_pyd = [
    'api_py/Pybind.cpp',

    'api_cpp/LcardAdcReader.cpp',
    'api_cpp/LcardAdcSettings.cpp',
]
if build_machine.system() == 'windows'
    src_pyd += 'lcomp/windows/bindings.cpp'
elif build_machine.system() == 'linux'
    src_pyd += 'lcomp/linux/bindings.cpp'
endif

# Настройка deploy
build_dir = meson.project_build_root()
source_root = meson.source_root()

install_data(source_root + '/deploy/__init__.py', install_dir : build_dir + '/deploy/lcard_e14_140m')
install_data(source_root + '/deploy/build.py', install_dir : build_dir + '/deploy')
install_data(source_root + '/deploy/readme.md', install_dir :  build_dir + '/deploy')
install_data(source_root + '/deploy/.gitignore', install_dir : build_dir)
install_data(source_root + '/deploy/pyproject.toml', install_dir :  build_dir + '/deploy')

py.extension_module(
    'lcard',
    install: true,
    install_dir : build_dir + '/deploy/lcard_e14_140m',
    sources: src_pyd,
    include_directories: inc_dirs,
    dependencies: [lcomp_deps, pybind11_deps, py3_deps]
)
