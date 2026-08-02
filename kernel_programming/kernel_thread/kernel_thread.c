#include <linux/init.h>
#include <linux/module.h>
#include <linux/kdev_t.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/kthread.h>
#include <linux/sched.h>
#include <linux/delay.h>


MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rajat Singh");

static struct task_struct *my_thread;

int thread_function(void *pv)
{
    int i = 0;
    while(!kthread_should_stop())
    {
        printk(KERN_INFO"In Thread Function %d\n", i++);
        msleep(1000);
    }
    return 0;
}

static int my_thread_init(void)
{
    my_thread = kthread_create(thread_function, NULL, "My Thread");
    if(my_thread)
    {
        wake_up_process(my_thread);
        return 0;
    }else{
        printk(KERN_INFO"Cannot Created kernel Thread\n");
        return -1;
    }
}
void my_thread_exit(void)
{
    kthread_stop(my_thread);
    printk(KERN_INFO"Kernel Thread has been stopped\n");
}

module_init(my_thread_init);
module_exit(my_thread_exit);
