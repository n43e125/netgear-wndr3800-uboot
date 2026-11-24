include $(TOPDIR)/config.mk

LIB	= $(obj)lib$(SOC).a

START	=
SOBJS	=
#OBJS	= ar7100_serial.o ag7100.o ar7100_flash.o meminit.o
COBJS	= ar7100_serial.o ag7100.o meminit.o

SRCS	:= $(START:.o=.S) $(SOBJS:.o=.S) $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(SOBJS) $(COBJS))
START	:= $(addprefix $(obj),$(START))

all:	$(obj).depend $(START) $(LIB)

$(LIB):	$(OBJS)
	$(AR) $(ARFLAGS) $@ $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
