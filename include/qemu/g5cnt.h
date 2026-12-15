/*
 * qemu-g5 #444 throwaway counters (NOT FOR UPSTREAM).
 *
 * Plain process-wide counters, read by the ppc_g5_mtrap trace event so that
 * the work done between two guest Mach traps can be taken as a difference.
 */
#ifndef QEMU_G5CNT_H
#define QEMU_G5CNT_H

#include "qemu/atomic.h"

enum {
    G5CNT_TB_GEN,          /* tb_gen_code */
    G5CNT_TB_INVAL,        /* tb_phys_invalidate */
    G5CNT_TB_FLUSH,        /* tb_flush__exclusive_or_serial */
    G5CNT_FLUSH_LOCAL,     /* tlb_flush_by_mmuidx */
    G5CNT_FLUSH_SYNCED,    /* tlb_flush_by_mmuidx_all_cpus_synced */
    G5CNT_FLUSH_PAGE,      /* tlb_flush_page_by_mmuidx */
    G5CNT_FLUSH_PAGE_SYNCED, /* tlb_flush_page_by_mmuidx_all_cpus_synced */
    G5CNT_EXCL,            /* start_exclusive (outermost) */
    G5CNT_EXCL_NS,         /* host ns spent waiting in start_exclusive */
    G5CNT_EXCP,            /* powerpc_excp */
    G5CNT_EXCP_MEM,        /* ISI, DSI, ISEG, DSEG */
    G5CNT_NB
};

extern uint64_t g5cnt[G5CNT_NB];

#define G5CNT_CPUS 2
extern uint64_t g5cnt_tb_gen_cpu[G5CNT_CPUS];
extern uint64_t g5cnt_tb_gen_ns_cpu[G5CNT_CPUS];

static inline void g5cnt_inc(int i)
{
    qatomic_inc(&g5cnt[i]);
}

#endif
