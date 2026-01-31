#include <linux/jiffies.h> // Defines the core mechanisms for managing time in the kernel
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/proc_fs.h> // provides the necessary DS, const., and function prototypes for interacting with the proc file system
#include <linux/uaccess.h>

#define PROC_NAME "seconds"
#define BUFF_SIZE 1024

static unsigned long start_time;

static ssize_t proc_read(struct file *file, char __user *usr_buff, size_t count,
                         loff_t *long_offset) {
  int len;
  char buffer[BUFF_SIZE];
  unsigned long elasped_time = (jiffies - start_time) / HZ;

  if (*long_offset > 0) {
    return 0;
  }

  len = scnprintf(buffer, sizeof(buffer), "%lu\n", elasped_time);

  if (copy_to_user(usr_buff, buffer, len)) {
    return EFAULT; // Bad Address
  }

  *long_offset = len;
  return len;
}

static ssize_t proc_write(struct file *file, const char __user *usr_buff,
                          size_t count, loff_t *long_offset) {
  pr_info("Seconds timer reset by user\n");
  start_time = jiffies;
  return count;
}

static const struct proc_ops file_operations = {
    .proc_read = proc_read,
    .proc_write = proc_write,
};

static int __init init_time(void) {
  if (!proc_create(PROC_NAME, 0666, NULL, &file_operations)) {
    return ENOMEM; // Out of memory
  }
  start_time = jiffies;
  pr_info("/proc/%s created\n", PROC_NAME);
  return 0;
};

static void __exit exit_time(void) {
  remove_proc_entry(PROC_NAME, NULL);
  pr_info("/proc/%s removed\n", PROC_NAME);
};

module_init(init_time);
module_exit(exit_time);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("seconds_kernel_module");
