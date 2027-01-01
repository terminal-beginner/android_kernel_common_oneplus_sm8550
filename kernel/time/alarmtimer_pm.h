/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _KERNEL_TIME_ALARMTIMER_PM_H
#define _KERNEL_TIME_ALARMTIMER_PM_H

#ifdef CONFIG_RTC_CLASS
/* 0: no device, 1: prepared, negative errno: abort suspend. */
int alarmtimer_prepare_suspend(void);
void __init alarmtimer_pm_notifier_setup(void);
#endif

#endif
