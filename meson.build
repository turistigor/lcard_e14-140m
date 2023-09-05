project('stw-probe-lcard',
        ['c','cpp'],
        default_options : ['c_std=c99', 'cpp_std=c++20', 'b_ndebug=if-release'],
        version: '0.1.0')

cpu_family = build_machine.cpu_family()
lib_type = get_option('lib_type')
if lib_type == 'lusbapi'
        assert(cpu_family == 'x86')
        subdir('Lusbapi_x86')
elif lib_type == 'wlcomp'
        subdir('wlcomp_x64')
endif