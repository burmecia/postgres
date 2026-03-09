#ifndef S3_H
#define S3_H

#include "access/xlogdefs.h"
#include "storage/aio_types.h"
#include "storage/block.h"
#include "storage/smgr.h"

extern void s3_init(void);
extern void s3_shutdown(void);
extern void s3_open(SMgrRelation reln);
extern void s3_close(SMgrRelation reln, ForkNumber forknum);
extern void s3_create(SMgrRelation reln, ForkNumber forknum, bool isRedo);
extern bool s3_exists(SMgrRelation reln, ForkNumber forknum);
extern void s3_unlink(RelFileLocatorBackend rlocator, ForkNumber forknum, bool isRedo);
extern void s3_extend(SMgrRelation reln, ForkNumber forknum,
                      BlockNumber blocknum, const void *buffer, bool skipFsync);
extern void s3_zeroextend(SMgrRelation reln, ForkNumber forknum,
                          BlockNumber blocknum, int nblocks, bool skipFsync);
extern bool s3_prefetch(SMgrRelation reln, ForkNumber forknum,
                        BlockNumber blocknum, int nblocks);
extern uint32 s3_maxcombine(SMgrRelation reln, ForkNumber forknum,
                            BlockNumber blocknum);
extern void s3_readv(SMgrRelation reln, ForkNumber forknum, BlockNumber blocknum,
                     void **buffers, BlockNumber nblocks);
extern void s3_startreadv(PgAioHandle *ioh,
                          SMgrRelation reln, ForkNumber forknum, BlockNumber blocknum,
                          void **buffers, BlockNumber nblocks);
extern void s3_writev(SMgrRelation reln, ForkNumber forknum,
                      BlockNumber blocknum,
                      const void **buffers, BlockNumber nblocks, bool skipFsync);
extern void s3_writeback(SMgrRelation reln, ForkNumber forknum,
                         BlockNumber blocknum, BlockNumber nblocks);
extern BlockNumber s3_nblocks(SMgrRelation reln, ForkNumber forknum);
extern void s3_truncate(SMgrRelation reln, ForkNumber forknum,
                        BlockNumber curnblk, BlockNumber nblocks);
extern void s3_immedsync(SMgrRelation reln, ForkNumber forknum);
extern void s3_registersync(SMgrRelation reln, ForkNumber forknum);
extern int s3_fd(SMgrRelation reln, ForkNumber forknum, BlockNumber blocknum, uint32 *off);

/*
 * Called from pgaio_io_perform_synchronously() for PGAIO_OP_S3_READV.
 * Runs inside START_CRIT_SECTION -- must NOT elog(ERROR).
 * Returns nblocks * BLCKSZ on success, or -errno on failure.
 */
extern ssize_t s3_io_perform_read(struct iovec *iov, int iov_length,
								  Oid spc_oid, Oid db_oid,
								  RelFileNumber rel_number,
								  ForkNumber fork_number,
								  BlockNumber block_number,
								  int nblocks);

/*
 * Called from pgaio_io_perform_synchronously() for PGAIO_OP_S3_WRITEV.
 * Runs inside START_CRIT_SECTION -- must NOT elog(ERROR).
 * Returns nblocks * BLCKSZ on success, or -errno on failure.
 */
extern ssize_t s3_io_perform_write(struct iovec *iov, int iov_length,
								   Oid spc_oid, Oid db_oid,
								   RelFileNumber rel_number,
								   ForkNumber fork_number,
								   BlockNumber block_number,
								   int nblocks);

/*
 * Called from CheckPointGuts() after CheckPointBuffers() has written all
 * dirty shared buffer pool pages into the local cache via s3_writev().
 *
 * Flushes every dirty cache chunk to the S3-sim backing files, writes a
 * versioned copy to the standard-bucket sim, and uploads a delta manifest
 * + pg_state archive for PITR.  The checkpoint_lsn argument is the redo
 * pointer (checkPointRedo) passed by CheckPointGuts — used as the S3 key
 * suffix and as the LSN recorded in the delta manifest.
 *
 * No-op when the cache is unavailable (initdb, single-user mode).
 */
extern void s3_checkpoint_flush(TimeLineID timeline_id, XLogRecPtr checkpoint_lsn);

#endif /* S3_H */
