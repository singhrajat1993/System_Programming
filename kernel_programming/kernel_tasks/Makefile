obj-m := count_processes.o


#linux-objs := dump_stack.o

ifdef DEBUG
ccflags-y += -DDEBUG
endif

KDIR := /lib/modules/$(shell uname -r)/build
PWD := $(CURDIR)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
