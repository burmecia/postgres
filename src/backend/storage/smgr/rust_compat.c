/*
 * rust_compat.c - Compatibility layer for Rust FFI calls
 *
 * This file provides C implementations of functions that can be called from Rust
 * to access PostgreSQL functionality like logging.
 */

#include "postgres.h"
#include "utils/elog.h"
#include "storage/lwlock.h"
#include "miscadmin.h"
#include "storage/condition_variable.h"

/*
 * rust_pg_log - Log a message from Rust code using PostgreSQL's elog system
 *
 * This function wraps elog to be callable from Rust code.
 */
void
rust_pg_log(int elevel, const char *message)
{
	elog(elevel, "%s", message);
}

/*
 * rust_get_addin_shmem_init_lock - Get pointer to AddinShmemInitLock
 *
 * Returns a pointer to the AddinShmemInitLock LWLock, which is used to
 * synchronize initialization of add-in shared memory structures.
 */
LWLock *
rust_get_addin_shmem_init_lock(void)
{
    return AddinShmemInitLock;
}

/*
 * rust_check_for_interrupts - Process pending interrupts
 *
 * Wrapper for CHECK_FOR_INTERRUPTS macro to be callable from Rust.
 * This checks for and processes:
 * - Query cancel (SIGINT)
 * - Shutdown (SIGTERM from postmaster)
 * - Configuration reload (SIGHUP)
 * - Various timeout handlers
 * - Client connection loss
 */
void
rust_check_for_interrupts(void)
{
	CHECK_FOR_INTERRUPTS();
}

