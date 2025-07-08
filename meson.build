project('Audacious-RPC', 'cpp',
        version : '1.0.0',
        default_options : ['warning_level=3', 'cpp_std=gnu++17'])

cmake = import('cmake')

lib_args = ['-DBUILDING_MESON_LIBRARY']

audacious_req = '>= 4.4'
audacious_dep = dependency('audacious', version: audacious_req, required: true)
opt_var = cmake.subproject_options()
opt_var.add_cmake_defines({'BUILD_SHARED_LIBS': true, 'BUILD_EXAMPLES': false, 'CLANG_FORMAT_SUFFIX': 'none', 'USE_STATIC_CRT': true})
discord_proj = cmake.subproject('discord-rpc', options: opt_var)
rpc_dep = discord_proj.dependency('discord-rpc')
shared_library('Audacious_RPC', 'main.cpp',
               install : true,
               cpp_args : lib_args,
               dependencies : [audacious_dep, rpc_dep]
)