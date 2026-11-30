ifneq ($(KERNELRELEASE),)
# kbuild part of makefile
obj-m   := hello.o
# add debugging info
ccflags-y += -g
else
# normal makefile
KDIR ?= /lib/modules/`uname -r`/build

# Keep a copy with debugging info (hello.ko.unstripped), then strip only
# debugging info from hello.ko. The check skips this step when hello.ko
# was not rebuilt and is already stripped, so the copy is not overwritten.
default:
	$(MAKE) -C $(KDIR) M=$$PWD
	if $(CROSS_COMPILE)readelf -S hello.ko | grep -q debug_info; then \
		cp hello.ko hello.ko.unstripped; \
		$(CROSS_COMPILE)strip -g hello.ko; \
	fi
clean:
	$(MAKE) -C $(KDIR) M=$$PWD clean
	rm -f hello.ko.unstripped

# just use make hello.s instead of objdump
%.s %.i: %.c
	$(MAKE) -C $(KDIR) M=$$PWD $@
endif
