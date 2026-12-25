### Build Options ###

BASEROM      := baserom.us.z64
TARGET       := marioparty2
COMPARE      ?= 1
NON_MATCHING ?= 0
CHECK        ?= 1
VERBOSE      ?= 0

# Patches
# PATCHES_ASFLAGS := --defsym MP_SAVETYPE_PATCH=1

# Fail early if baserom does not exist
ifeq ($(wildcard $(BASEROM)),)
$(error Baserom `$(BASEROM)' not found.)
endif

# NON_MATCHING=1 implies COMPARE=0
ifeq ($(NON_MATCHING),1)
override COMPARE=0
endif

ifeq ($(VERBOSE),0)
V := @
endif


### Output ###

BUILD_DIR := build
ROM       := $(BUILD_DIR)/$(TARGET).z64
ELF       := $(BUILD_DIR)/$(TARGET).elf
LD_SCRIPT := $(TARGET).ld
LD_MAP    := $(BUILD_DIR)/$(TARGET).map


### Tools ###

PYTHON     := venv/bin/python3
N64CKSUM   := $(PYTHON) tools/n64cksum.py
SPLAT_YAML := marioparty2.yaml
SPLAT      := splat split $(SPLAT_YAML)
EMULATOR   := mupen64plus
DIFF       := diff

CROSS    := mips-linux-gnu-
AS       := $(CROSS)as
LD       := $(CROSS)ld
OBJCOPY  := $(CROSS)objcopy
STRIP    := $(CROSS)strip

CC       := tools/gcc_2.7.2/gcc
CC_HOST  := gcc
CPP      := cpp -P

PRINT := printf '
 ENDCOLOR := \033[0m
 WHITE     := \033[0m
 ENDWHITE  := $(ENDCOLOR)
 GREEN     := \033[0;32m
 ENDGREEN  := $(ENDCOLOR)
 BLUE      := \033[0;34m
 ENDBLUE   := $(ENDCOLOR)
 YELLOW    := \033[0;33m
 ENDYELLOW := $(ENDCOLOR)
ENDLINE := \n'

### Compiler Options ###

ASFLAGS      := -G 0 -I include -mips3 -mabi=32
NOP_FIX 	 :=
OPTFLAGS     := -O1
# The original assembly had no .size directives. Their labels change where the assembler adds the multiply fix.
SIZEFLAGS    := -finhibit-size-directive
CFLAGS       = $(OPTFLAGS) $(SIZEFLAGS) -G0 -mips3 -mgp32 -mfp32 $(NOP_FIX)
CPPFLAGS     := -I include -I $(BUILD_DIR)/include -I src -DF3DEX_GBI_2 -D_LANGUAGE_C
LDFLAGS      := -T undefined_syms.txt -T undefined_funcs.txt -T undefined_funcs_auto.txt -T undefined_syms_auto.txt -T $(LD_SCRIPT) -Map $(LD_MAP) --no-check-sections
CFLAGS_CHECK := -fsyntax-only -fsigned-char -nostdinc -fno-builtin -D CC_CHECK\
                -std=gnu90 -Wall -Wextra -Wno-format-security -Wno-unused-parameter -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast

ifneq ($(CHECK),1)
CFLAGS_CHECK += -w
endif

# IDO 5.3 (static recompilation, https://github.com/decompals/ido-static-recomp) for libm
IDO_CC := tools/ido_recomp/linux/5.3/cc

### Sources ###

# Object files
OBJECTS := $(shell grep -E 'build.+\.o' marioparty2.ld -o)
DEPENDS := $(OBJECTS:=.d) 

### Targets ###

build/src/overlays/ovl_00_Debug/D57F0.c : NOP_FIX = -Wa,--vr4300mul-off

#build/src/libultra/os/%.o: CFLAGS := -O2 $(CFLAGSCOMMON)
#build/src/libultra/libc/%.o: CFLAGS := -O2 $(CFLAGSCOMMON)
#build/src/lib/%.o: CFLAGS := -O2 $(CFLAGSCOMMON)

# libultra and its audio library: -O3, so small functions are inlined into their callers
ULTRA_OBJECTS := $(patsubst %,$(BUILD_DIR)/src/%.c.o, \
	9D320 9D6D0 9D750 9D840 9E360 9E740 9E7A0 9E800 9E8A0 9EA20 \
	9EDE0 9EED0 9F000 9F0A0 9F6C0 9F770 9F7B0 9F800 9F840 A0340 \
	A0360 A0380 A0400 A0440 A0470 A0580 A17E0 A1810 A1920 A19E0 \
	A1A50 A1A80 A1AD0 A1B20 A1B70 A21C0 A22B0 A2350 A25B0 A2650 \
	A27A0 A2B20 A2D00 A3010 A30D0 A3220 A3930 A4390 A4980 A4B10 A4E90 \
	A5110 A5490 A54C0 A57A0 A5AC0 A5BA0 A61D0 A6260 A6350 \
	A6490 A67E0 A6A40 A6A90 A6B40 A6C30 A6E00 A6ED0 A6FF0 A70F0 \
	A7140 A71D0 A7270 A76B0 A79F0 A7A50 A7AA0 A7C10 A7C60 A7CB0 \
	A7FC0 A8020 A83B0 A8420 A8610 A88A0 A8C30 A8EE0 A9140 A92D0 \
	A9B00 AA610 AA720 AB3F0 AB810 AC3B0 ADEF0 AE9B0 AEA90 AEAE0 \
	AECD0 AEDF0 AF0D0 AF2E0 AFD70 B0470 B1170)
$(ULTRA_OBJECTS): OPTFLAGS := -O3
# Other library files (libkmc, libhmath, hvq) and osSendMesg with osSetEventMesg
O2_OBJECTS := $(patsubst %,$(BUILD_DIR)/src/%.c.o, \
	93A80 A65C0 ADE40 B24A0 B2800 B2870 B28C0 B2C60 B3000 B3700 B3BF0 B3C40 B3CD0 \
	B3D90 B3DC0 B3E00 B3E40 B3EC0 B3F80 B3FE0 B4070 B40B0 B41E0 B4340 B4380 \
	B4420 B4470 B4500 B45F0 B4680 B4780 B4810 B4910 B4B40 B4CB0 B50B0 B5650 \
	B5A00 B5B90 B6270 B6930 B6E80 B6EE0 B6F40 B6FB0 B7010 B7610 B77A0 B7920)
$(O2_OBJECTS): OPTFLAGS := -O2
$(patsubst %,$(BUILD_DIR)/src/%.c.o,ADE30 B1BC0 B2420 B2430 B2440): OPTFLAGS := -O2 -ffast-math
# These files match only with the nops that strip_nop.py removes. MP3 also strips only a list of files.
KEEP_NOP_OBJECTS := $(patsubst %,$(BUILD_DIR)/src/%.c.o,A57A0 A5BA0 B1910)
STRIP_NOP = $(PYTHON) tools/strip_nop.py --quiet
$(KEEP_NOP_OBJECTS): STRIP_NOP := :
# Not optimised. -g goes to the assembler only (-Wa,-g), so that it leaves the jump delay slots unfilled as in the ROM. The -g
# that MP3 gives its -O0 files makes the assembler crash on our separate .c -> .s -> .o steps.
$(BUILD_DIR)/src/936F0.c.o: OPTFLAGS := -O0 -Wa,-g
# libm: IDO 5.3
IDO_OBJECTS := $(patsubst %,$(BUILD_DIR)/src/%.c.o,B7A90 B7B50 B7EB0 B81D0 B8490 B8640 B87C0 B8920 B8AC0 B8C00 B8C70 B8CD0 B8FC0)

# libleo and driverom: IDO 5.3 with -mips2 (branch-likely instructions)
LEO_OBJECTS := $(patsubst %,$(BUILD_DIR)/src/%.c.o,978F0 97D60 98750 998D0 99DA0 9CA50 990A0 99FE0 9A210 9C070 995C0 99690 997E0 9B990 9BAF0 9BBE0 9BE10 9BFD0 9C410 9C540 9D1C0 9B300 9BC80 99370)
$(IDO_OBJECTS): IDO_MIPS := -mips1
$(LEO_OBJECTS): IDO_MIPS := -mips2

all: $(ROM)

-include $(DEPENDS)

clean:
	$(V)rm -rf build
	$(V)rm -rf asm

distclean: clean
	$(V)rm -rf asm
	$(V)rm -rf assets
	$(V)rm -f *auto.txt
	$(V)rm -f marioparty2.ld
	$(V)rm -f include/ld_addrs.h

setup: distclean split

split:
	$(V)$(SPLAT)

test: $(ROM)
	$(V)$(EMULATOR) $<
	
export VR4300MUL := ON
# The KMC assembler's multiply fix (read_asm) reads uninitialised heap memory and now and then adds a stray nop,
# even to .rodata. This makes glibc hand out zero-filled memory, so the output no longer depends on the heap layout.
export MALLOC_PERTURB_ := 255
# hand-written library assembly, not built with the multiply fix
$(BUILD_DIR)/src/B1DB0.c.o: export VR4300MUL := OFF
# Constants of a file begin at a multiple of 16, except in these files. A file that still calls assembly would only ask for 8.
RODATA_UNALIGNED := $(foreach f,1D0B0 21920 274D0 4F650 512A0 57150 63670 1088B0 17C100 1B7900 289BC0 339250 33B540 398050 3A5AB0 3CE370 418A50,%/$(f).c.o)
# Compile .c files with kmc gcc (use strip to fix objects so that they can be linked with modern gnu ld) 
$(BUILD_DIR)/src/%.c.o: src/%.c
	@$(PRINT)$(GREEN)Compiling C file: $(ENDGREEN)$(BLUE)$<$(ENDBLUE)$(ENDLINE)
	@mkdir -p $(shell dirname $@)
	@$(CC_HOST) $(CFLAGS_CHECK) $(CPPFLAGS) -MMD -MP -MT $@ -MF $@.d -I include/ $<
	$(V)export COMPILER_PATH=tools/gcc_2.7.2 && $(CC) $(CFLAGS) $(CPPFLAGS) -I include/ -S -o $(@:.o=.s) $<
	$(V)$(STRIP_NOP) $(@:.o=.s)
	$(V)export COMPILER_PATH=tools/gcc_2.7.2 && $(CC) $(CFLAGS) $(CPPFLAGS) -I include/ -c -o $@ $(@:.o=.s)
	@$(STRIP) $@ -N dummy-symbol-name
	@$(if $(filter $(RODATA_UNALIGNED),$@),,$(OBJCOPY) --set-section-alignment .rodata=16 $@)

# Compile the libm files with IDO 5.3
$(IDO_OBJECTS) $(LEO_OBJECTS): $(BUILD_DIR)/%.c.o: %.c
	@$(PRINT)$(GREEN)Compiling C file: $(ENDGREEN)$(BLUE)$<$(ENDBLUE)$(ENDLINE)
	@mkdir -p $(dir $@)
	@$(CC_HOST) $(CFLAGS_CHECK) $(CPPFLAGS) -MMD -MP -MT $@ -MF $@.d -I include/ $<
	$(V)$(IDO_CC) -O2 -G0 $(IDO_MIPS) -non_shared -Xcpluscomm -Wab,-r4300_mul $(CPPFLAGS) -c -o $@ $<

# Assemble .s files with modern gnu as
$(BUILD_DIR)/asm/%.s.o: asm/%.s
	@$(PRINT)$(GREEN)Assembling asm file: $(ENDGREEN)$(BLUE)$<$(ENDBLUE)$(ENDLINE)
	@mkdir -p $(shell dirname $@)
	$(V)$(AS) $(ASFLAGS) -o $@ $<

# Create .o files from .bin files.
$(BUILD_DIR)/%.bin.o: %.bin
	@$(PRINT)$(GREEN)Objcopying binary file: $(ENDGREEN)$(BLUE)$<$(ENDBLUE)$(ENDLINE)
	@mkdir -p $(shell dirname $@)
	$(V)$(LD) -r -b binary -o $@ $<

# Link the .o files into the .elf
$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS)
	@$(PRINT)$(GREEN)Linking elf file: $(ENDGREEN)$(BLUE)$@$(ENDBLUE)$(ENDLINE)
	$(V)$(LD) $(LDFLAGS) -o $@

# Convert the .elf to the final rom
$(ROM): $(BUILD_DIR)/$(TARGET).elf
	@$(PRINT)$(GREEN)Creating z64: $(ENDGREEN)$(BLUE)$@$(ENDBLUE)$(ENDLINE)
	$(V)$(OBJCOPY) $< $@ -O binary
	$(V)$(N64CKSUM) $@
ifeq ($(COMPARE),1)
	@$(DIFF) $(BASEROM) $(ROM) && printf "OK\n" || (echo 'The build succeeded, but did not match the base ROM. This is expected if you are making changes to the game. To skip this check, use "make COMPARE=0".' && false)
endif

### Make Settings ###

.PHONY: all clean distclean test setup split

# Remove built-in implicit rules to improve performance
MAKEFLAGS += --no-builtin-rules

# Print target for debugging
print-% : ; $(info $* is a $(flavor $*) variable set to [$($*)]) @true
