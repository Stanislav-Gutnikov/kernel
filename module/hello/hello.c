#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>

static int __init hello(void) {
    pr_info("Hello, world!\n");
    return 0;
}

static void __exit bye(void) {
    pr_warn("Bye!\n");
}

module_init(hello);
module_exit(bye);

MODULE_LICENSE("GPL");
