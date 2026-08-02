#include <linux/kernel.h>
#include <linux/module.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rajat Singh");
static int init_test(void)
{
    printk(KERN_INFO"%s: Hello!\n", __func__);
    return 0;
}

static void exit_test(void)
{
    printk(KERN_INFO"%s: Hello!\n", __func__);
}

MODULE_DESCRIPTION("Test Program");
MODULE_VERSION("1.0.0");
module_init(init_test);
module_exit(exit_test);
