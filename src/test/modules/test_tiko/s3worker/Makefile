# src/test/modules/test_tiko/Makefile

MODULE_big = libs3worker
OBJS =
PGFILEDESC = "s3worker - Tiko s3worker tests"

EXTENSION = 
DATA = 

ifdef USE_PGXS
PG_CONFIG = pg_config
PGXS := $(shell $(PG_CONFIG) --pgxs)
include $(PGXS)
else
subdir = src/test/modules/test_tiko
top_builddir = ../../../../..
include $(top_builddir)/src/Makefile.global
include $(top_srcdir)/contrib/contrib-global.mk
endif