project('rvc_2026', 'c', version : '2.3.260718', default_options : ['c_std=c11', 'warning_level=2'])

c = meson.get_compiler('c')
deps = [dependency('threads'), dependency('m')]

executable('rvc_2026', 'bin/main.c', 'src/events.c', dependencies : deps, install : true)
