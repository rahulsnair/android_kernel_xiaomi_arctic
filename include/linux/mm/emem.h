/* SPDX-License-Identifier: GPL-2.0*/

#ifndef __ENHANCE_MEMINFO
#define __ENHANCE_MEMINFO

void unisoc_enhanced_show_mem(void);
void unisoc_emem_notify_workfn(struct work_struct *work);

#if IS_ENABLED(CONFIG_UNISOC_MM_ENHANCE_MEMINFO)
int register_unisoc_show_mem_notifier(struct notifier_block *nb);
int unregister_unisoc_show_mem_notifier(struct notifier_block *nb);
#else
static inline int register_unisoc_show_mem_notifier(struct notifier_block *nb)
{
	return 0;
}
static inline int unregister_unisoc_show_mem_notifier(struct notifier_block *nb)
{
	return 0;
}
#endif

#if (IS_ENABLED(CONFIG_UNISOC_MM_ENHANCE_MEMINFO)) || (IS_ENABLED(CONFIG_E_SHOW_MEM))
#include <linux/sched.h>
#include <linux/time64.h>

void get_sysbuffer_user_info(int fd, bool map);

#ifndef MAX_MAP_USER
#define MAX_MAP_USER  15
#endif
struct dmabuf_map_info {
	pid_t pid;
	char task_name[TASK_COMM_LEN];
	int fd;
	bool valid;
	struct timespec64 map_ts;
};
#endif

#endif
