obj-m += sample.o
KDIR := /lib/modules/$(shell uname -r)/build
PWD := $(shell pwd)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

# The 'test' target:
# 1. Clears the kernel log buffer (-c)
# 2. Inserts your module
# 3. Displays the last few lines of the log
# 4. Removes the module
test: all
	@echo "--- Starting Kernel Module Test ---"
	-sudo rmmod sample 2>/dev/null  # Try to remove if already loaded, ignore errors
	sudo dmesg -C                 # Clear kernel ring buffer
	sudo insmod sample.ko
	@echo "Checking kernel logs:"
	sudo dmesg
	sudo rmmod sample
	@echo "--- Test Complete ---"

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

.PHONY: all clean test
