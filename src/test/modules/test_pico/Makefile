# src/test/modules/test_pico/Makefile

MODULE_big = test_pico
OBJS = \
	$(WIN32RES) \
	test_pico.o
PGFILEDESC = "test_pico - Pico tests"

EXTENSION = test_pico
DATA = test_pico--1.0.sql

REGRESS = test_pico

EXTRA_INSTALL = src/test/modules/test_pico/s3worker

# Need to include the S3 header and link properly
PG_CPPFLAGS = -I$(srcdir)/../../../backend/storage/smgr
SHLIB_LINK = $(libpq_pgport)

ifdef USE_PGXS
PG_CONFIG = pg_config
PGXS := $(shell $(PG_CONFIG) --pgxs)
include $(PGXS)
else
subdir = src/test/modules/test_pico
top_builddir = ../../../..
include $(top_builddir)/src/Makefile.global
include $(top_srcdir)/contrib/contrib-global.mk
endif