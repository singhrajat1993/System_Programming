#include <linux/module.h>
#include <linux/printk.h>
#include <linux/cdev.h>
#include <linux/fs.h>

#undef pr_fmt
#define pr_fmt(fmt) "%s:%d: " fmt, __func__, __LINE__

MODULE_AUTHOR("Rajat Singh");
MODULE_LICENSE("GPL");

MODULE_DESCRIPTION("Char Driver");

#define BUFFER_SIZE 512

static dev_t dev_num;                // Holds major and minor device numbers
static struct cdev my_cdev;          // Character device structure
static char device_buffer[BUFFER_SIZE]; // Internal memory buffer for the device

// Called when a user-space application opens the device file
static int pcd_open(struct inode *inode, struct file *file) {
    pr_info("Device open requested\n");
    return 0;
}

// Called when a user-space application closes the device file
static int pcd_release(struct inode *inode, struct file *file) {
    pr_info("Device closed requested\n");
    return 0;
}

// Called when reading from the device file (e.g., cat /dev/dummy_char)
static ssize_t pcd_read(struct file *file, char __user *buf, size_t len, loff_t *offset) {
    
    pr_info("%zu bytes requested to user\n", len);
    return len;
}

// Called when writing to the device file (e.g., echo "hello" > /dev/dummy_char)
static ssize_t pcd_write(struct file *file, const char __user *buf, size_t len, loff_t *offset) {
    pr_info("%zu bytes requested from user\n", len);
    return len;
}

// Mapping system call operations to our driver functions
static struct file_operations fops = {
    .owner = THIS_MODULE,
    .open = pcd_open,
    .release = pcd_release,
    .read = pcd_read,
    .write = pcd_write,
};

static int __init pcd_init(void)
{
    // Step 1: Dynamically allocate a Major and Minor number
    alloc_chrdev_region(&dev_num, 0, 1, "char_ddr");
    pr_info("Registered with Major %d, Minor %d\n", MAJOR(dev_num), MINOR(dev_num));

    // Step 2: Initialize the cdev structure and link it to our file operations
    cdev_init(&my_cdev, &fops);
    
    // Step 3: Add the character device to the kernel framework
    if (cdev_add(&my_cdev, dev_num, 1) < 0) {
        pr_err("Failed to add cdev framework\n");
        unregister_chrdev_region(dev_num, 1);
        return -1;
    }
    return 0;
}

// Module Exit
static void __exit pcd_exit(void) {
    cdev_del(&my_cdev);                    // Remove character device registration
    unregister_chrdev_region(dev_num, 1);   // Free allocated device numbers
    pr_info("Unregistered and driver removed\n");
}

module_init(pcd_init);
module_exit(pcd_exit);
