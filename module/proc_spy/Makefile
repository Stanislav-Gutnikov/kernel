.PHONY: all clean load unload test
obj-m += print_proc.o
print_proc-objs := $(patsubst $(src)/%.c,%.o,$(wildcard $(src)/*.c))
PID ?= 1

all:
	$(MAKE) -C /lib/modules/$(shell uname -r)/build M=$(CURDIR) modules
load: unload all
	insmod print_proc.ko target_pid=$(PID)
test:
	cat /proc/sys_info
	dmesg | tail -n 5
unload:
	-rmmod print_proc
clean:
	$(MAKE) -C /lib/modules/$(shell uname -r)/build M=$(CURDIR) clean
