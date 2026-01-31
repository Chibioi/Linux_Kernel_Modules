#include <linux/fs.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>

#define PROC_NAME "proc_file"
#define BUFF_SIZE 1024

int some_kernel_variable;
static ssize_t read_file(struct file *file, char __user *userbuffer,
                         size_t count, loff_t *offset) {
  char buffer[BUFF_SIZE];
  int len = snprintf(buffer, sizeof(buffer), "Current Kernel Value: %d\n",
                     some_kernel_variable);

  if (*offset > 0 || count < len) {
    return 0;
  }

  if (copy_to_user(userbuffer, buffer, len)) {
    return -EFAULT;
  }

  *offset = len;
  return len;
}

static ssize_t write_to_file(struct file *file, const char __user *userbuffer,
                             size_t count, loff_t *offset) {
  char buffer[BUFF_SIZE];
  long val;
  if (count > sizeof(buffer)) {
    return -EINVAL;
  }

  if (copy_from_user(buffer, userbuffer, count)) {
    return -EFAULT;
  }

  buffer[count] = '\0';
  if (kstrtol(buffer, 10, &val) != 0) {
    return -EINVAL;
  }
  some_kernel_variable = (int)val;
  printk(KERN_INFO "Module: Received value %d from user\n",
         some_kernel_variable);
  return count;
}

const struct proc_ops file_operations = {
    .proc_read = read_file,
    .proc_write = write_to_file,
};

static int __init my_init(void) {
  // Create /proc/my_proc_file with 0666 (read/write) permissions
  struct proc_dir_entry *entry =
      proc_create(PROC_NAME, 0666, NULL, &file_operations);
  if (!entry)
    return -ENOMEM;
  return 0;
}

static void __exit my_exit(void) {
  remove_proc_entry(PROC_NAME, NULL);
  printk(KERN_INFO "/proc/%s removed\n", PROC_NAME);
}

// Module lifecycle
module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Proc Module");
