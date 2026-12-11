EE_BIN = BULLY2.ELF
EE_OBJS = src/main.o

EE_INCS += -I$(GSKIT)/ee/gs/include
EE_INCS += -I$(GSKIT)/ee/dma/include
EE_LDFLAGS += -L$(GSKIT)/lib
EE_LIBS += -lgskit -ldmakit -lpad

all: $(EE_BIN)

clean:
	rm -f $(EE_BIN) $(EE_OBJS)

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal
