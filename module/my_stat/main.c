#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include "helper.h"


static char* tag = "default";
static int count = 1;

module_param(tag, charp, 0644);
module_param(count, int, 0644);


static int __init my_module_init(void) {
    print_task_info(tag, count);
    return 0;
}

static void __exit my_module_exit(void) {
    pr_info("Bye!\n");
    return;
}

module_init(my_module_init);
module_exit(my_module_exit);
MODULE_LICENSE("GPL");
