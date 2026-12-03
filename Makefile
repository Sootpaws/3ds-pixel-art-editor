.SUFFIXES:
.NOTINTERMEDIATE:
SHELL 		:=	/usr/bin/env bash
SILENTMSG	:=	@echo

CTRULIB		?=	$(DEVKITPRO)/libctru
DEVKITPATH	?=	$(DEVKITPRO)

ifeq ($(V),1)
    SILENTCMD	:=
else
    SILENTCMD	:=	@
endif


NAME			:=	pixel-art-editor
APP_TITLE		:=	3DS Pixel Art Editor
APP_DESCRIPTION	:=	Built with devkitARM & libctru
APP_AUTHOR		:=	Unspecified Author
APP_ICON		:=	$(CTRULIB)/default_icon.png

SOURCE		:=	source
BUILD		:=	build
TARGET		?=	3ds


ifeq ($(strip $(TARGET)),3ds)
	ifeq ($(strip $(DEVKITPRO)),)
$(error "Please set DEVKITPRO in your environment. export DEVKITPRO=<path to>devkitPro")
	endif
	PREFIX			:=	arm-none-eabi-

	T_CC			:=	$(PREFIX)gcc
	T_NM			:=	$(PREFIX)gcc-nm
	PATH			:=	$(DEVKITPATH)/devkitARM/bin:$(PATH)

	ARCH			:=	-march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
	ARCH_CFLAGS		:=  -mword-relocations -ffunction-sections -D__3DS__
	ARCH_LDFLAGS	:=	-specs=$(SPECDIR)3dsx.specs
	LIBDIRS			:=	$(CTRULIB)
	ARCH_LIBS		:=	-lctru
	RESULT			:=	$(BUILD)/$(NAME).3dsx
endif
ifeq ($(strip $(TARGET)),native)
	T_CC			:=	$(CC)
	T_NM			:=	$(NM)

	BUILD			:=	$(BUILD)-native
	ARCH			:=
	ARCH_CFLAGS		:=
	ARCH_LDFLAGS	:=
	LIBDIRS			:=
	ARCH_LIBS		:= -lSDL3
	RESULT			:=	$(BUILD)/$(NAME).elf
endif

T_LD		:=	$(T_CC)

INCLUDE		:=	$(foreach dir,$(LIBDIRS),-I$(dir)/include)
LIBPATHS	:=	$(foreach dir,$(LIBDIRS),-L$(dir)/lib)

CFLAGS	:=	-g -Wall -O2 $(ARCH) $(INCLUDE) $(ARCH_CFLAGS)
LDFLAGS	=	-g $(ARCH) -Wl,-Map,$*.map $(ARCH_LDFLAGS)
LIBS	:=	-lm $(ARCH_LIBS)

CFILES		:=	$(shell find $(SOURCE) -name *.c)
OFILES		:=	$(foreach ofile,$(CFILES:.c=.o),$(BUILD)/$(ofile))
SOURCEDIRS	:=	$(sort $(foreach cfile,$(CFILES),$(dir $(cfile))))
DFILES		:=	$(foreach dir,$(SOURCEDIRS),$(BUILD)/$(dir)/*.d)

.PHONY: all native clean clean_inner

all: $(RESULT)

native:
	@$(MAKE) --no-print-directory TARGET=native

clean_inner:
	@rm -rf $(BUILD)
clean: clean_inner
	@echo clean ...
	@$(MAKE) --no-print-directory TARGET=native clean_inner

$(BUILD):
	@mkdir $@ $(foreach dir,$(SOURCEDIRS),$@/$(dir))

$(BUILD)/%.o: %.c | $(BUILD)
	$(SILENTMSG) cc $<
	$(SILENTCMD)$(T_CC) -MMD -MP -MF $(BUILD)/$*.d $(CFLAGS) -c $< -o $@

%.elf: $(OFILES) | $(BUILD)
	$(SILENTMSG) ld $@
	$(SILENTCMD)$(T_LD) $(LDFLAGS) $(OFILES) $(LIBPATHS) $(LIBS) -o $@
	$(SILENTCMD)$(T_NM) -CSn $@ > $*.lst

%.3dsx: %.elf %.smdh | $(BUILD)
	$(SILENTMSG) 3dsxtool $@
	$(SILENTCMD)3dsxtool $< $@ --smdh=$*.smdh

%.smdh: $(APP_ICON) $(MAKEFILE_LIST) | $(BUILD)
	$(SILENTMSG) smdhtool $@
	$(SILENTCMD)smdhtool --create \
		"$(APP_TITLE)" "$(APP_DESCRIPTION)" "$(APP_AUTHOR)" $(APP_ICON) $@

-include $(DFILES)
