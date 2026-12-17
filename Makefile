TARGET:=alloc

# Compiler Stuff
CC:=gcc
CFLAGS=$(WARNFLAGS) $(LIBFLAGS) -std=$(CSTD)
CSTD:=c89
WARNFLAGS:=-Wall -Wextra -Werror -Wno-unused-parameter -Wno-unused-variable -Wno-unused-but-set-variable
DBGFLAGS:=-g
RLSFLAGS:=-O2
LIBFLAGS:=

# Directories
SRCDIR:=src
OBJDIR:=build
SRCDIRS:=$(patsubst %/,%,$(dir $(wildcard $(SRCDIR)/*/ $(SRCDIR)/*/*/))) $(SRCDIR)

# Input/Output Files For Compiler
SRCS := $(wildcard *.c $(foreach fd, $(SRCDIRS), $(fd)/*.c))
INCS := $(wildcard *.h $(foreach fd, $(SRCDIRS), $(fd)/*.h))
OBJS := $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCS))
INC_DIRS = $(addprefix -I , $(SRCDIRS))

# Rules to build object files + the final binary!
$(TARGET): $(OBJS)
	$(CC) -o $@ $(OBJS) $(CFLAGS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c $(INCS)
	mkdir -p $(@D)
	$(CC) -o $@ -c $< $(CFLAGS) $(INC_DIRS)

# Phony Targets
.PHONY: all debug release echo clean remake remake-rel remake-dbg
all: debug

debug: CFLAGS+=$(DBGFLAGS)
debug: $(TARGET)

release: CFLAGS+=$(RLSFLAGS)
release: $(TARGET)
clean:
	rm -rf $(OBJDIR) $(TARGET)

remake: clean all
remake-rel: clean release
remake-dbg: clean debug

echo:
	@echo "Source Dirs: $(SRCDIRS)"
	@echo "Includes: $(INCS)"
	@echo "Sources: $(SRCS)"
	@echo "Objects: $(OBJS)"

