include $(TOPDIR)/config.mk

LIB	= $(obj)lib$(BOARD).a

COBJS	= $(BOARD).o memory.o ../common/ar7100_flash.o rtl8366s_phy.o hw29763654p16p128_pci.o ../common/generic_spi.o
SOBJS	= lowlevel_init.o

SRCS	:= $(SOBJS:.o=.S) $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))
SOBJS	:= $(addprefix $(obj),$(SOBJS))

$(LIB):	$(obj).depend $(OBJS) $(SOBJS)
	$(AR) $(ARFLAGS) $@ $(OBJS) $(SOBJS)


LIB_BOOTSTRAP	= $(obj)libbootstrap_$(BOARD).a
BOOTSTRAP_OBJS	= memory.o ../common/ar7100_flash.o ../common/generic_spi.o lowlevel_init.o

$(LIB_BOOTSTRAP): $(obj).depend $(BOOTSTRAP_OBJS)
	$(AR) $(ARFLAGS) $@ $(BOOTSTRAP_OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
