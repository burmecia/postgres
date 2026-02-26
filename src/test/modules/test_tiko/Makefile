# src/test/modules/test_tiko/Makefile

MODULE_big = test_tiko
OBJS = \
	$(WIN32RES) \
	test_tiko.o
PGFILEDESC = "test_tiko - Tiko tests"

EXTENSION = test_tiko
DATA = test_tiko--1.0.sql

REGRESS = test_tiko

EXTRA_INSTALL = src/test/modules/test_tiko/s3worker

# Need to include the S3 header and link properly
PG_CPPFLAGS = -I$(srcdir)/../../../backend/storage/smgr
SHLIB_LINK = $(libpq_pgport)

ifdef USE_PGXS
PG_CONFIG = pg_config
PGXS := $(shell $(PG_CONFIG) --pgxs)
include $(PGXS)
else
subdir = src/test/modules/test_tiko
top_builddir = ../../../..
include $(top_builddir)/src/Makefile.global
include $(top_srcdir)/contrib/contrib-global.mk
endif