#include <linux/kernel.h>
#include <linux/module.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rajat Singh");
static int init_dump_stack(void)
{
    printk(KERN_INFO"In Init %s:\n", __func__);
    dump_stack();
    return 0;
}

static void exit_dump_stack(void)
{
    printk(KERN_INFO"In Exit %s:\n", __func__);
}

module_init(init_dump_stack);
module_exit(exit_dump_stack);
