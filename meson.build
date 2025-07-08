cmake = import('cmake')

project('Audacious-RPC', 'cpp',
        version : '1.0.0',
        default_options : ['warning_level=3', 'cpp_std=gnu++17'])

lib_args = ['-DBUILDING_MESON_LIBRARY']

audacious_req = '>= 4.4'
audacious_dep = dependency('audacious', version: audacious_req, required: true)
discord_proj = cmake.subproject()
discord_dep =

shared_library('Audacious_RPC', 'main.cpp',
               install : true,
               cpp_args : lib_args,
               dependencies : audacious_dep
)