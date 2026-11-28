#!/bin/make -f
# SPDX-FileType: SOURCE
# SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
# SPDX-License-Identifier: GPL-3.0-or-later

# $(srcdir) is root directory, $(srcdir1) is current directory
makefile:=$(realpath $(lastword $(MAKEFILE_LIST)))
srcdir1:=$(patsubst %/,%,$(dir $(makefile)))
srcdir:=$(patsubst %/,%,$(realpath $(srcdir1)/..))
builddir:=$(patsubst %/,%,$(realpath .))

ifeq ($(srcdir1),$(builddir))
 $(error Do not run "make" from sources' directory: use build directory instead)
endif

include $(srcdir)/SDK/Common.mak

buildlog=log

# Check version

ifeq ($(AT2PLAY_VERSION),)
 $(error AT2PLAY_VERSION variable is not set)
endif

# Setup GCC

# The reason for `gnu99' instead of `c99' is to use `ssize_t' when compiling
# in DJGPP environment
GCCFLAGS+=-std=gnu99 -Wall -Wextra -pedantic

GCCFLAGS+=-DADT2PLAY=1

GCCFLAGS_DIRS+=-I $(srcdir)/pascal -I $(srcdir1) -I $(srcdir) -I .

# Setup FPC

FPCFLAGS+=-dADT2PLAY

FPCFLAGS_DIRS+=-Fi$(srcdir1) -Fi$(srcdir) -Fi. -Fu$(srcdir)

# Setup files

SRCS=\
 adt2ext3.c\
 adt2keyb.c\
 adt2opl3.c\
 adt2pack/APACK.c\
 adt2pack/LZH.c\
 adt2pack/LZSS.c\
 adt2pack/LZW.c\
 adt2pack/RDC.c\
 adt2pack/SIXPACK.c\
 adt2unit.c\
 common.c\
 debug.c\
 go32/dpmi.c\
 go32/iss_tim.c\
 go32/VGA.c\
 iloadins.c\
 parserio.c\
 pascal.c\
 pascal/dos.c\
 pascal/dpmi.c\
 pascal/errno.c\
 pascal/go32.c\
 pascal/pc.c\
 pascal/stdio.c\
 pascal/stdlib.c\
 pascal/string.c\
 pascal/time.c\
 platform.c\
 stringio.c\
 txtscrio.c

SRCS1=\
 a2data.c\
 adt2play.c

DEPS=$(patsubst %.c,_deps_/%.d,$(SRCS) $(SRCS1))

OBJS=$(SRCS:.c=.o) $(SRCS1:.c=.o)

AT2PLAY_PAS_SRC=adt2play.pas
AT2PLAY_BIN=adt2play$E

$(info ---)
$(info Goals:              $(MAKECMDGOALS))
$(info Build:              $(BUILD))
$(info Host:               $(OS_HOST) ($(CPU_HOST)))
$(info Target:             $(OS_TARGET) ($(CPU_TARGET)))
$(info GNU C Host:         $(GCC_OS_HOST) ($(GCC_CPU_HOST)))
$(info GNU C Target:       $(GCC_OS_TARGET) ($(GCC_CPU_TARGET)))
$(info Free Pascal Host:   $(FPC_OS_HOST) ($(FPC_CPU_HOST)))
$(info Free Pascal Target: $(FPC_OS_TARGET) ($(FPC_CPU_TARGET)))
$(info Program version:    $(AT2PLAY_VERSION))
$(info Debug symbols:      $(if $(findstring $(DEBUG),0),no,yes))
$(info Output binary:      $(AT2PLAY_BIN))
$(info ---)
$(info SDK prefix:      $(AT2SDK_PREFIX))
$(info Build directory: $(builddir))
$(info Build log:       $(buildlog))
$(info ---)

# Separate "make" call is needed to fix wrong dependency resolving by "make"
# when it deletes the `adt2play.inc' file but doesn't create it afterwards.
.PHONY: all
all: clean-log clean-at2play-version
	$(MAKE) -w -f $(makefile) build-at2play-bin

font \
picture \
units:
	mkdir -p $@

#-----------------------------------------------------------------------------

.PHONY: clean-log
clean-log:
	rm -f $(buildlog)

#-----------------------------------------------------------------------------

# $1=path/file.c (relative to $2), $2=directory
# Keep last line empty: it is needed in $(call ...) expansion
define make_c_dep =
_deps_/$(1:.c=.d): $2/$1
	@if [ \( -n "$$(@D)" \) -a \! -e "$$(@D)" ]; then mkdir -p $$(@D); fi
	@echo "  DEPCC  $1"; \
	$$(GCC) $$(GCCFLAGS_CPU) $$(GCCFLAGS) $$(GCCFLAGS_DIRS)\
	 -MM -MG -MT $$@ -MT $(1:.c=.o) -MF $$@ $$<

endef

$(foreach f,$(SRCS),$(eval $(call make_c_dep,$f,$(srcdir))))
$(foreach f,$(SRCS1),$(eval $(call make_c_dep,$f,$(srcdir1))))

.PHONY: build-deps
build-deps: $(DEPS)

.PHONY: clean-deps
clean-deps:
	rm -rf _deps_

#-----------------------------------------------------------------------------

.PHONY: build-sdk
build-sdk: | $(AT2SDK)
	$(MAKE) -w -C $|

#-----------------------------------------------------------------------------

.PHONY: clean-at2play-version
clean-at2play-version:
	rm -f adt2play.inc

adt2play.inc:
	echo "#define VERSION \"$(AT2PLAY_VERSION)\"" >$@

font/play8.inc: $(srcdir)/font/play8.pbm $(makefile) | font
	fontconv -pbmtoinc -f 8 -s c -o $@ $<

font/play16.inc: $(srcdir)/font/play16.pbm $(makefile) | font
	fontconv -pbmtoinc -s c -o $@ $<

picture/palette.inc: $(srcdir1)/picture/picture.pal $(makefile) | picture
	bintoinc -s c -o $@ $<

picture/bitmap.inc: $(srcdir1)/picture/picture.raw $(makefile) | picture
	bintoinc -s c -o $@ $<

# Object files

# $1=path/file.c (relative to $2), $2=directory
# Keep last line empty: it is needed in $(call ...) expansion
define make_c_obj =
$(1:.c=.o): $2/$1
	@if [ \( -n "$$(@D)" \) -a \! -e "$$(@D)" ]; then mkdir -p $$(@D); fi
	@echo "  CC     $1"; \
	$$(GCC) $$(GCCFLAGS_CPU) $$(GCCFLAGS) $$(GCCFLAGS_DIRS)\
	 -c $$< -o $$@ >>$$(buildlog)
ifneq ($(DEBUG),0)
	@$$(GCC) $$(GCCFLAGS_CPU) $$(GCCFLAGS) $$(GCCFLAGS_DIRS)\
	 -S $$< -o $$(@:.o=.s) >>$$(buildlog)
endif

endef

$(foreach f,$(SRCS),$(eval $(call make_c_obj,$f,$(srcdir))))
$(foreach f,$(SRCS1),$(eval $(call make_c_obj,$f,$(srcdir1))))

# Pascal units with known dependencies

units/a2data.ppu: $(srcdir1)/a2data.pas a2data.o $(makefile) | units
	@echo "  PC     $(patsubst $(srcdir1)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

adt2keyb_ppu_deps=\
 $(srcdir)/adt2keyb.pas\
 units/debug.ppu\
 units/pascal.ppu\
 adt2keyb.o

units/adt2keyb.ppu: $(adt2keyb_ppu_deps) $(makefile) | units
	@echo "  PC     $(patsubst $(srcdir)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

units/common.ppu: $(srcdir)/common.pas common.o $(makefile) | units
	@echo "  PC     $(patsubst $(srcdir)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

debug_ppu_deps=\
 $(srcdir)/debug.pas\
 units/pascal.ppu\
 debug.o

units/debug.ppu: $(debug_ppu_deps) $(makefile) | units
	@echo "  PC     $(patsubst $(srcdir)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

dpmi_ppu_deps=\
 $(srcdir)/go32/dpmi.pas\
 go32/dpmi.o\
 units/pascal.ppu

units/dpmi.ppu: $(dpmi_ppu_deps) $(makefile) | units
	@echo "  PC     $(patsubst $(srcdir)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

iss_tim_ppu_deps=\
 $(srcdir)/go32/iss_tim.pas\
 go32/iss_tim.o\
 units/dpmi.ppu\
 units/pascal.ppu\
 units/PIT.ppu

units/iss_tim.ppu: $(iss_tim_ppu_deps) $(makefile) | units
	@echo "  PC     $(patsubst $(srcdir)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

parserio_ppu_deps=\
 $(srcdir)/parserio.pas\
 parserio.o

units/parserio.ppu: $(parserio_ppu_deps) $(makefile) | units
	@echo "  PC     $(patsubst $(srcdir)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

pascal_ppu_deps=\
 $(srcdir)/pascal.pas\
 $(srcdir)/pascal/stdio.pas\
 $(srcdir)/pascal/stdlib.pas\
 $(srcdir)/pascal/string.pas\
 $(srcdir)/pascal/time.pas\
 pascal.o\
 pascal/errno.o\
 pascal/stdio.o\
 pascal/stdlib.o\
 pascal/string.o\
 pascal/time.o

ifeq ($(FPC_OS_TARGET),go32v2)
 pascal_ppu_deps+=\
  $(srcdir)/pascal/dos.pas\
  $(srcdir)/pascal/dpmi.pas\
  $(srcdir)/pascal/go32.pas\
  $(srcdir)/pascal/pc.pas\
  pascal/dos.o\
  pascal/dpmi.o\
  pascal/go32.o\
  pascal/pc.o
endif

units/pascal.ppu: $(pascal_ppu_deps) $(makefile) | units
	@echo "  PC     $(patsubst $(srcdir)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

units/platform.ppu: $(srcdir)/platform.pas platform.o $(makefile) | units
	@echo "  PC     $(patsubst $(srcdir)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

PIT_ppu_deps=\
 $(srcdir)/go32/PIT.pas\
 $(srcdir)/go32/PIT/pas/PIT_consts.inc

units/PIT.ppu: $(PIT_ppu_deps) $(makefile) | units
	@echo "  PC     $(patsubst $(srcdir)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

stringio_ppu_deps=\
 $(srcdir)/stringio.pas\
 stringio.o

units/stringio.ppu: $(stringio_ppu_deps) $(makefile) | units
	@echo "  PC     $(patsubst $(srcdir)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

txtscrio_ppu_deps=\
 $(srcdir)/txtscrio.pas\
 txtscrio.o\
 units/common.ppu\
 units/pascal.ppu

ifeq ($(FPC_OS_TARGET),go32v2)
 txtscrio_ppu_deps+=\
  units/VGA.ppu
endif

units/txtscrio.ppu: $(txtscrio_ppu_deps) $(makefile) | units
	@echo "  PC     $(patsubst $(srcdir)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

VGA_ppu_deps=\
 $(srcdir)/go32/VGA.pas\
 go32/VGA.o

units/VGA.ppu: $(VGA_ppu_deps) $(srcdir)/Makefile | units
	@echo "  PC     $(patsubst $(srcdir)/%,%,$<)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) $(FPCFLAGS_DIRS) -FUunits\
	 $< -o$@ -vnh >>$(buildlog)

# Pascal units with complex dependencies and target executable

adt2opl3_ppu_deps=\
 $(srcdir)/adt2opl3.pas\
 units/debug.ppu\
 adt2opl3.o

adt2unit_ppu_deps=\
 $(srcdir)/adt2unit.pas\
 $(srcdir)/typcons1.inc\
 units/debug.ppu\
 units/platform.ppu\
 adt2unit.o

ifeq ($(FPC_OS_TARGET),go32v2)
 adt2unit_ppu_deps+=\
  units/iss_tim.ppu\
  units/PIT.ppu
endif

a2scrio_ppu_deps=\
 $(srcdir1)/a2scrio.pas\
 units/debug.ppu

adt2ext3_ppu_deps=\
 $(srcdir)/adt2ext3.pas\
 $(srcdir)/formats/common.inc\
 $(srcdir)/formats/songs.inc\
 adt2ext3.o

adt2pack_ppu_deps=\
 $(srcdir)/adt2pack.pas\
 adt2pack/APACK.o\
 adt2pack/LZH.o\
 adt2pack/LZSS.o\
 adt2pack/LZW.o\
 adt2pack/SIXPACK.o\
 adt2pack/RDC.o

# Setup target dependencies

adt2play_bin_deps=build-sdk build-deps

adt2play_bin_deps+=\
 $(srcdir1)/$(AT2PLAY_PAS_SRC)\
 adt2play.o\
 $(platform_ppu_deps)\
 $(adt2ext3_ppu_deps)\
 $(adt2opl3_ppu_deps)\
 $(adt2pack_ppu_deps)\
 $(adt2unit_ppu_deps)\
 $(a2scrio_ppu_deps)\
 units/a2data.ppu\
 units/adt2keyb.ppu\
 units/common.ppu\
 units/debug.ppu\
 units/parserio.ppu\
 units/pascal.ppu\
 units/stringio.ppu\
 units/txtscrio.ppu

ifeq ($(FPC_OS_TARGET),go32v2)
 adt2play_bin_deps+=\
  units/iss_tim.ppu\
  units/PIT.ppu
endif

$(AT2PLAY_BIN): $(adt2play_bin_deps) $(makefile) | units
	@echo "  PC     $(AT2PLAY_PAS_SRC)"; \
	$(FPC) $(FPCFLAGS_CPU) $(FPCFLAGS) -Ccpascal -Mtp -Rintel\
	 $(FPCFLAGS_DIRS) -FUunits -FE.\
	 $(srcdir1)/$(AT2PLAY_PAS_SRC) -o$@ -vnh >$(buildlog)

.PHONY: build-at2play-bin
build-at2play-bin: $(AT2PLAY_BIN)

.PHONY: clean-at2play-bin
clean-at2play-bin: clean-at2play-version
	rm -f\
	 $(buildlog)\
	 font/*\
	 picture/*\
	 units/*\
	 $(OBJS)\
	 $(AT2PLAY_BIN)

#-----------------------------------------------------------------------------

.PHONY: clean
clean: clean-deps clean-at2play-bin

.PHONY: distclean
distclean: clean

#-----------------------------------------------------------------------------

_CleanDepsGoals=clean-deps clean distclean
ifeq ($(foreach t,$(MAKECMDGOALS),$(findstring $t,$(_CleanDepsGoals))),)
 -include $(DEPS)
endif
