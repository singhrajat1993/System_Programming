#include <linux/kernel.h>
#include <linux/module.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rajat Singh");
char *name = "Rajat";
static int loop_count = 1;

module_param(name, charp, S_IRUGO);
module_param(loop_count, int, S_IRUGO);
static int init_loop_count(void)
{
    printk(KERN_INFO"In %s:\n", __func__);
    for(int i = 0; i<loop_count; i++)
    {
        printk(KERN_INFO"\nLoop Count: %s: %d\n", name, i);
    }
    return 0;
}

static void exit_loop_count(void)
{
    printk(KERN_INFO"%s:\n", __func__);
}

module_init(init_loop_count);
module_exit(exit_loop_count);
