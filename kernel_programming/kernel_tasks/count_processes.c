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

unsigned int count_process= 0;

static const char *get_task_state(struct task_struct *task)
{
    unsigned long state = READ_ONCE(task->__state);
    switch (state) {
    case TASK_RUNNING:
        return "RUNNING";
    case TASK_INTERRUPTIBLE:
        return "INTERRUPTIBLE";
    case TASK_UNINTERRUPTIBLE:
        return "UNINTERRUPTIBLE";
#ifdef __TASK_STOPPED
    case __TASK_STOPPED:
        return "STOPPED";
#endif
#ifdef __TASK_TRACED
    case __TASK_TRACED:
        return "TRACED";
#endif
#ifdef EXIT_ZOMBIE
    case EXIT_ZOMBIE:
        return "ZOMBIE";
#endif
#ifdef EXIT_DEAD
    case EXIT_DEAD:
        return "DEAD";
#endif
    default:
        return "OTHER";
    }
}


static int init_count_process(void)
{
    struct task_struct * task_list;
    unsigned int process_count  = 0;

    printk(KERN_INFO"%s: In Init\n", __func__);
    
    /*define for_each_process(p)\
    for (p = &init_task; (p = next_task(p)) != &init_task)*/
    for_each_process(task_list)
    {
        pr_info("Process: %s\t PID: [%d]\t State: %s\n",
        task_list->comm, task_list->pid,
        get_task_state(task_list));
        count_process++;
        if(count_process>1)
            return 0;
    }
    pr_info("Number of Processes: %u", count_process);
    return 0;
}

static void exit_count_process(void)
{
    printk(KERN_INFO"%s In Exit\n", __func__);
}

module_init(init_count_process);
module_exit(exit_count_process);
