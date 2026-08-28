#ifndef TIKO_H
#define TIKO_H

#include "access/xlogdefs.h"
#include "storage/aio_types.h"
#include "storage/block.h"
#include "storage/smgr.h"

extern void tiko_init(void);
extern void tiko_shutdown(void);
extern void tiko_open(SMgrRelation reln);
extern void tiko_close(SMgrRelation reln, ForkNumber forknum);
extern void tiko_create(SMgrRelation reln, ForkNumber forknum, bool isRedo);
extern bool tiko_exists(SMgrRelation reln, ForkNumber forknum);
extern void tiko_unlink(RelFileLocatorBackend rlocator, ForkNumber forknum, bool isRedo);
extern void tiko_extend(SMgrRelation reln, ForkNumber forknum,
                      BlockNumber blocknum, const void *buffer, bool skipFsync);
extern void tiko_zeroextend(SMgrRelation reln, ForkNumber forknum,
                          BlockNumber blocknum, int nblocks, bool skipFsync);
extern bool tiko_prefetch(SMgrRelation reln, ForkNumber forknum,
                        BlockNumber blocknum, int nblocks);
extern uint32 tiko_maxcombine(SMgrRelation reln, ForkNumber forknum,
                            BlockNumber blocknum);
extern void tiko_readv(SMgrRelation reln, ForkNumber forknum, BlockNumber blocknum,
                     void **buffers, BlockNumber nblocks);
extern void tiko_startreadv(PgAioHandle *ioh,
                          SMgrRelation reln, ForkNumber forknum, BlockNumber blocknum,
                          void **buffers, BlockNumber nblocks);
extern void tiko_writev(SMgrRelation reln, ForkNumber forknum,
                      BlockNumber blocknum,
                      const void **buffers, BlockNumber nblocks, bool skipFsync);
extern void tiko_writeback(SMgrRelation reln, ForkNumber forknum,
                         BlockNumber blocknum, BlockNumber nblocks);
extern BlockNumber tiko_nblocks(SMgrRelation reln, ForkNumber forknum);
extern void tiko_truncate(SMgrRelation reln, ForkNumber forknum,
                        BlockNumber curnblk, BlockNumber nblocks);
extern void tiko_immedsync(SMgrRelation reln, ForkNumber forknum);
extern void tiko_registersync(SMgrRelation reln, ForkNumber forknum);
extern int tiko_fd(SMgrRelation reln, ForkNumber forknum, BlockNumber blocknum, uint32 *off);

/*
 * Called from pgaio_io_perform_synchronously() for PGAIO_OP_TIKO_READV.
 * Runs inside START_CRIT_SECTION -- must NOT elog(ERROR).
 * Returns nblocks * BLCKSZ on success, or -errno on failure.
 */
extern ssize_t tiko_io_perform_read(struct iovec *iov, int iov_length,
								  Oid spc_oid, Oid db_oid,
								  RelFileNumber rel_number,
								  ForkNumber fork_number,
								  BlockNumber block_number,
								  int nblocks,
								  bool is_local_buffer);
/*
 * Called from pgaio_io_perform_synchronously() for PGAIO_OP_TIKO_WRITEV.
 * Runs inside START_CRIT_SECTION -- must NOT elog(ERROR).
 * Returns nblocks * BLCKSZ on success, or -errno on failure.
 */
extern ssize_t tiko_io_perform_write(struct iovec *iov, int iov_length,
								   Oid spc_oid, Oid db_oid,
								   RelFileNumber rel_number,
								   ForkNumber fork_number,
								   BlockNumber block_number,
								   int nblocks);

/*
 * Called from CheckPointGuts() after CheckPointBuffers() has written all
 * dirty shared buffer pool pages into the local cache via tiko_writev().
 *
 * Flushes every dirty cache chunk to the Tiko-sim backing files, writes a
 * versioned copy to the standard-bucket sim, and commits a SegmentCheckpoint
 * (dirty chunks + relfork meta) to the timeline segment for PITR.  The
 * checkpoint_lsn argument is the redo pointer (checkPointRedo) passed by
 * CheckPointGuts — used as the Tiko key suffix and as the LSN recorded in
 * the segment checkpoint.
 *
 * No-op when the cache is unavailable (initdb, single-user mode).
 */
extern void tiko_perform_checkpoint(TimeLineID timeline_id,
                                    XLogRecPtr checkpoint_lsn,
                                    XLogRecPtr redo_lsn,
                                    int flags,
                                    bool shutdown);

#endif /* TIKO_H */
