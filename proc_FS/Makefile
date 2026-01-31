# Name of your C files (without the .c extension)
OBJ_NAME = proc_module
NEW_NAME = seconds

# The kernel build system needs this syntax
# Adding both modules to the list
obj-m += $(OBJ_NAME).o
obj-m += $(NEW_NAME).o

# Standard path to the kernel source/headers
KDIR ?= /lib/modules/$(shell uname -r)/build
PWD := $(shell pwd)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

# Updated test target for the seconds module
test_seconds:
	sudo dmesg -C
	sudo insmod $(NEW_NAME).ko
	cat /proc/seconds
	sudo rmmod $(NEW_NAME)
	dmesg

test_proc_module:
	sudo dmesg -C
	sudo insmod $(OBJ_NAME).ko
	cat /proc/seconds
	sudo rmmod $(OBJ_NAME)
	dmesg























