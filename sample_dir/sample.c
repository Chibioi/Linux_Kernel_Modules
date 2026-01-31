#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>

static int __init initialize(void) {
  pr_info("Module loaded into the kernel\n");
  return 0;
}

static void __exit remove(void) { pr_info("Module removed from kernel\n"); }

module_init(initialize);
module_exit(remove);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Chibioi");
MODULE_DESCRIPTION("LKM sample");
