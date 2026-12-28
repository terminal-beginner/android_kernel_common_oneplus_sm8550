/* SPDX-License-Identifier: GPL-2.0 */
/* Fresh16 experimental CFS side storage. Public scheduler layouts stay intact. */
#ifndef _DS_BANDWIDTH_H
#define _DS_BANDWIDTH_H
#ifdef CONFIG_DS_CFS_BANDWIDTH
struct ds_cfs_bandwidth {
	raw_spinlock_t		lock;
	ktime_t			period;
	u64			quota;
	u64			runtime;
	u64			burst;
	s64			hierarchical_quota;

	u8			idle;
	u8			period_active;
	u8			slack_started;
	struct hrtimer		period_timer;
	struct hrtimer		slack_timer;
	struct list_head	throttled_cfs_rq;

	/* Statistics: */
	int			nr_periods;
	int			nr_throttled;
	u64			throttled_time;
};

struct ds_cfs_rq_bw {
	int			runtime_enabled;
	s64			runtime_remaining;

	u64			throttled_clock;
	u64			throttled_clock_pelt;
	u64			throttled_clock_pelt_time;
	int			throttled;
	int			throttle_count;
	struct list_head	throttled_list;
	struct cfs_rq *owner;
};

/* Private allocation wrappers: original objects are first members.
 * Lifetime and RCU destruction are identical to the original scheduler objects.
 */
struct ds_task_group {
	struct task_group tg;
	struct ds_cfs_bandwidth bw;
};
struct ds_cfs_rq {
	struct cfs_rq rq;
	struct ds_cfs_rq_bw bw;
};

extern struct ds_cfs_bandwidth ds_root_tg_bw;
DECLARE_PER_CPU(struct ds_cfs_rq_bw, ds_root_rq_bw);

static inline struct ds_cfs_bandwidth *ds_tg_bw(struct task_group *tg)
{
	if (tg == &root_task_group)
		return &ds_root_tg_bw;
	return &container_of(tg, struct ds_task_group, tg)->bw;
}

static inline struct ds_cfs_rq_bw *ds_cfs_rq_bw(struct cfs_rq *cfs_rq)
{
	if (cfs_rq->tg == &root_task_group)
		return &per_cpu(ds_root_rq_bw, cpu_of(rq_of(cfs_rq)));
	return &container_of(cfs_rq, struct ds_cfs_rq, rq)->bw;
}
#else
#define ds_tg_bw(tg) (&(tg)->cfs_bandwidth)
#define ds_cfs_rq_bw(rq) (rq)
#endif
#endif
