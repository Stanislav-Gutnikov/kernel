#include <linux/printk.h>
#include <linux/sched.h>
#include "helper.h"

void print_task_info(char* tag, int count) {
    for (int i = 0; i < count; i++) {
        pr_info("%s, PID: %d, command: %s\n", tag, current->pid, current->comm);
    }
    return;
}
