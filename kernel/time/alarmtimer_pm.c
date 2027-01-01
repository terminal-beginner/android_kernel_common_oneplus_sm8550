// SPDX-License-Identifier: GPL-2.0
/* Keep PM notifier dependencies out of the exported RTC type's translation unit. */
#include <linux/init.h>
#include <linux/suspend.h>

#include "alarmtimer_pm.h"

static int alarmtimer_pm_notify(struct notifier_block *nb,
				unsigned long action, void *unused)
{
	int ret;

	if (action != PM_SUSPEND_PREPARE)
		return NOTIFY_DONE;

	ret = alarmtimer_prepare_suspend();
	if (ret < 0)
		return notifier_from_errno(ret);

	return ret ? NOTIFY_OK : NOTIFY_DONE;
}

void __init alarmtimer_pm_notifier_setup(void)
{
	pm_notifier(alarmtimer_pm_notify, 0);
}
