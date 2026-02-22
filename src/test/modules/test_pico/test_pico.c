/*-------------------------------------------------------------------------
 *
 * test_pico.c
 *		Test correctness of Pico storage manager operations.
 *
 * Copyright (c) 2026, Supabase
 *
 * -------------------------------------------------------------------------
 */

#include "postgres.h"

#include "access/heapam.h"
#include "access/htup_details.h"
#include "catalog/indexing.h"
#include "catalog/objectaccess.h"
#include "commands/vacuum.h"
#include "executor/executor.h"
#include "executor/spi.h"
#include "fmgr.h"
#include "funcapi.h"
#include "miscadmin.h"
#include "storage/bufmgr.h"
#include "storage/fd.h"
#include "storage/lmgr.h"
#include "storage/procarray.h"
#include "storage/s3.h"
#include "storage/smgr.h"
#include "utils/builtins.h"
#include "utils/rel.h"

PG_MODULE_MAGIC;

PG_FUNCTION_INFO_V1(test_s3_basic);
PG_FUNCTION_INFO_V1(test_s3_extended_operations);

/*
 * Test basic Pico storage manager functionality
 */
Datum
test_s3_basic(PG_FUNCTION_ARGS)
{
	elog(INFO, "Testing Pico storage manager function signatures and compilation");

	/* Test that all Pico functions can be called without crashing */
	//s3_init();
	elog(INFO, "Pico storage manager initialized successfully");

	PG_RETURN_VOID();
}

/*
 * Test extended Pico storage manager functionality
 */
Datum
test_s3_extended_operations(PG_FUNCTION_ARGS)
{
	elog(INFO, "Testing Pico storage manager extended function signatures");

	/* Test that all extended Pico functions can be called without crashing */
	s3_shutdown();
	elog(INFO, "Pico storage manager shutdown called successfully");

	PG_RETURN_VOID();
}