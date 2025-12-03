project('Audacious-RPC', 'cpp',
        version : '1.0.0',
        default_options : ['warning_level=1', 'c_std=gnu99', 'cpp_std=gnu++17'])

cmake = import('cmake')

lib_args = ['-DBUILDING_MESON_LIBRARY']

audacious_req = '>= 4.4'
audacious_dep = dependency('audacious', version: audacious_req, required: true)
opt_var = cmake.subproject_options()
opt_var.add_cmake_defines({'CMAKE_POSITION_INDEPENDENT_CODE': true, 'BUILD_EXAMPLES': false, 'CLANG_FORMAT_SUFFIX': 'none', 'USE_STATIC_CRT': true})
discord_proj = cmake.subproject('discord-rpc', options: opt_var)
rpc_dep = discord_proj.dependency('discord-rpc')
intl_dep = dependency('intl', required: false)
audqt_dep = declare_dependency(link_args: [
    '-L@0@'.format(audacious_dep.get_variable(pkgconfig: 'lib_dir')),
    '-laudqt'
])

#plugin path is probably different on different distros, install mainly for development on arch
shared_library('Audacious_RPC', 'plugin.cpp',
    install : true,
    cpp_args : lib_args,
    dependencies : [audacious_dep, rpc_dep, intl_dep, audqt_dep],
    install_dir: '/lib64/audacious/General'
)