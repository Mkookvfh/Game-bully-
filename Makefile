# Built on the Tyra engine. Run ./tools/setup-tyra.sh once, then:
#   make engine && make
TARGET      := lostlegacy.elf
TYRADIR     ?= $(CURDIR)/tyra
ENGINEDIR   := $(TYRADIR)/engine

SRCDIR      := src
INCDIR      := include
BUILDDIR    := obj
TARGETDIR   := bin
RESDIR      := res
SRCEXT      := cpp
VSMEXT      := vsm
VCLEXT      := vcl
VCLPPEXT    := vclpp
DEPEXT      := d
OBJEXT      := o

CFLAGS      :=
LIB         := -ltyra
LIBDIRS     := -L$(ENGINEDIR)/bin
INC         := -I$(INCDIR) -I$(ENGINEDIR)/inc
INCDEP      := -I$(INCDIR) -I$(ENGINEDIR)/inc

# "-" so that "make test" works before Tyra is fetched
-include $(TYRADIR)/Makefile.base

# Two fixes so Tyra builds with a current PS2SDK:
#  - its headers use std::function without including <functional>
#  - bin2s is no longer shipped, tools/bin2s replaces it
FIXED_CXX   := $(CXX) -include functional
BIN2S       := $(CURDIR)/tools/bin2s
CXX         := $(FIXED_CXX)

.PHONY: engine test
test:
	@mkdir -p obj
	g++ -std=c++17 -Wall -Wextra -Werror -Iinclude src/sim.cpp tests/sim_test.cpp -o obj/sim_test
	./obj/sim_test

engine:
	$(MAKE) -C $(ENGINEDIR) CXX="$(FIXED_CXX)" BIN2S="$(BIN2S)"
