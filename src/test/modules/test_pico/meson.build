# Copyright (c) 2022-2025, PostgreSQL Global Development Group

test_pico_sources = files(
  'test_pico.c',
)

if host_system == 'windows'
  test_pico_sources += rc_lib_gen.process(win32ver_rc, extra_args: [
    '--NAME', 'test_pico',
    '--FILEDESC', 'test_pico - Pico tests',])
endif

test_pico = shared_module('test_pico',
  test_pico_sources,
  kwargs: pg_test_mod_args,
)
test_install_libs += test_pico

test_install_data += files(
  'test_pico.control',
  'test_pico--1.0.sql',
)

tests += {
  'name': 'test_pico',
  'sd': meson.current_source_dir(),
  'bd': meson.current_build_dir(),
  'regress': {
    'sql': [
      'test_pico',
    ],
  },
}