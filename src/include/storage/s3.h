#ifndef PICO_H
#define PICO_H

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

#endif /* PICO_H */
