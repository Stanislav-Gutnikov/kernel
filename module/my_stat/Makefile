obj-m += print_task.o
print_task-objs := $(patsubst $(src)/%.c,%.o,$(wildcard $(src)/*.c))

all:
	make -C /lib/modules/$(shell uname -r)/build M=$(CURDIR) modules
clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(CURDIR) clean
