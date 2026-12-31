#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include "proc_spy.h"

static int target_pid = 1;
module_param(target_pid, int, 0644);

static int __init my_module_init(void) {
    pr_info("I m here!\n");
    int ret = proc_info(target_pid);
    if (ret)
        return ret;
    return 0;
}

static void __exit my_module_exit(void) {
    proc_rm();
    pr_info("Bye!\n");
    return;
}

module_init(my_module_init);
module_exit(my_module_exit);
MODULE_LICENSE("GPL");
