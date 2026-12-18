project(
  'discord_overlay_fix',
  'c',
  version: '0.1.0',
  meson_version: '>=1.1.0',
  default_options: [
    'c_std=gnu11',
    'warning_level=2',
    'buildtype=release',
  ],
)

cc = meson.get_compiler('c')

wayland_client_dep = dependency('wayland-client', version: '>=1.20')
threads_dep = dependency('threads')
dl_dep = cc.find_library('dl', required: false)

preload_lib = shared_library(
  'discord_overlay_fix',
  files('discord_overlay_fix.c'),
  dependencies: [wayland_client_dep, threads_dep, dl_dep],
  gnu_symbol_visibility: 'default',
  install: true,
  install_dir: get_option('libdir'),
)

summary({
  'C compiler': cc.get_id(),
  'Wayland client': wayland_client_dep.version(),
  'Library': preload_lib.full_path(),
}, section: 'discord_overlay_fix')
