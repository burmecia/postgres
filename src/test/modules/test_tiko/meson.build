# Copyright (c) 2022-2025, PostgreSQL Global Development Group

test_tiko_sources = files(
  'test_tiko.c',
)

if host_system == 'windows'
  test_tiko_sources += rc_lib_gen.process(win32ver_rc, extra_args: [
    '--NAME', 'test_tiko',
    '--FILEDESC', 'test_tiko - Tiko tests',])
endif

test_tiko = shared_module('test_tiko',
  test_tiko_sources,
  kwargs: pg_test_mod_args,
)
test_install_libs += test_tiko

test_install_data += files(
  'test_tiko.control',
  'test_tiko--1.0.sql',
)

tests += {
  'name': 'test_tiko',
  'sd': meson.current_source_dir(),
  'bd': meson.current_build_dir(),
  'regress': {
    'sql': [
      'test_tiko',
    ],
  },
}