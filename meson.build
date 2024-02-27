project('stw-probe-lcard',
        ['c','cpp'],
        default_options : ['c_std=c99', 'cpp_std=c++20', 'b_ndebug=if-release'],
        version: '0.1.0')

build_dir = meson.current_build_dir()

install_data('deploy/__init__.py', install_dir : build_dir + '/deploy/stw_probe_lcard')
install_data('deploy/build.py', install_dir : build_dir + '/deploy')
install_data('deploy/readme.md', install_dir :  build_dir + '/deploy')
install_data('deploy/.gitignore', install_dir : build_dir)
install_data('deploy/pyproject.toml', install_dir :  build_dir + '/deploy')

cpu_family = build_machine.cpu_family()
lib_type = get_option('lib_type')
if lib_type == 'lusbapi'
        assert(cpu_family == 'x86')
        subdir('Lusbapi_x86')
elif lib_type == 'wlcomp'
        subdir('wlcomp_x64')
endif