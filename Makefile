PROJECT  = dispersio3

INCLUDE  = include

CPP      = $(shell find src/        -type f -name '*.cpp')
HPP      = $(shell find $(INCLUDE)/ -type f -name '*.hpp')
INL      = $(shell find $(INCLUDE)/ -type f -name '*.inl')

HEADER   = $(INCLUDE)/meta/headers.hpp \
           $(INCLUDE)/framework/meta/headers.hpp

OBJ      = $(patsubst %.cpp,%.o      , $(CPP)   )
PCH      = $(patsubst %.hpp,%.hpp.gch, $(HEADER))

TOTAL    = $(words $(OBJ))
CORES    = $(shell nproc)

CMAKE    = CMakeFiles           \
           CMakeCache.txt       \
           cmake_install.cmake  \
           install_manifest.txt

SESSION  = settings.json        \
           save.json            \
           records.json         \
           checksum.json        \
           log.txt

SCRIPT   = misc/script/sort
DATA     = data/

GARBAGE  = $(PCH) $(OBJ) $(PROJECT) $(CMAKE) $(SESSION)

DEST    ?= /tmp


CC       = @g++
STRIP    = @strip
MAKE     = @make -j$(CORES) -s
ECHO     = @echo
PYTHON   = @python3
BASH     = @bash
MKDIR    = @mkdir -p
COPY     = @cp -R -t
CLEAN    = @rm -rf

NORMAL   = "\033[0m"
PURPLE   = "\033[1;35m"
YELLOW   = "\033[0;33m"
GREEN    = "\033[0;32m"
BLUE     = "\033[1;34m"
CYAN     = "\033[1;36m"
RED      = "\033[1;31m"

LDFLAGS  = -static-libstdc++ \
           -static-libgcc    \
           -lstdc++fs        \
           -lsfml-graphics   \
           -lsfml-window     \
           -lsfml-system     \
           -lsfml-audio      \
           -lm               \
           -ljansson

STFLAGS  = -lsteam_api

CFLAGS   = -Wall             \
           -Wextra           \
           -Werror           \
           -std=c++17        \
           -I$(INCLUDE)      \
           -DSUPPORT_STEAM

SFLAGS   = -v                \
           -A                \
           -m


all: info
	$(MAKE) $(PROJECT)


info:
	$(ECHO)
	$(ECHO) $(CYAN) "Building " $(NORMAL) : $(PROJECT)
	$(ECHO)
	$(ECHO) $(PURPLE) "Threads  " $(NORMAL) : $(YELLOW)$(CORES)$(NORMAL)
	$(ECHO) $(PURPLE) "Files    " $(NORMAL) : $(YELLOW)$(TOTAL)$(NORMAL)
	$(ECHO)
	$(ECHO) $(RED) "C flags  " $(NORMAL) : $(YELLOW)$(CFLAGS)             $(NORMAL)
	$(ECHO) $(RED) "LD flags " $(NORMAL) : $(YELLOW)$(LDFLAGS) $(STFLAGS) $(NORMAL)
	$(ECHO)


$(PROJECT): $(OBJ)
	$(ECHO)
	$(ECHO) $(CYAN) "Linking  " $(NORMAL) : $(PROJECT)
	$(CC) $(OBJ) -o $(PROJECT) $(LDFLAGS) $(STFLAGS)

	$(ECHO) $(CYAN) "Stripping" $(NORMAL) : $(PROJECT)
	$(STRIP) $(PROJECT)
	$(ECHO)


$(OBJ): $(PCH)


%.hpp.gch: %.hpp $(HPP) $(INL)
	$(ECHO) $(BLUE) "Header   " $(NORMAL) ": $(<)"
	$(CC) $(CFLAGS) -o $(@) -c $(<)


%.o: %.cpp
	$(ECHO) $(GREEN) "Compiling" $(NORMAL) ": $(<)"
	$(CC) $(CFLAGS) -o $(@) -c $(<)


prepare:
	$(PYTHON) $(SCRIPT) $(SFLAGS)


install: prepare $(DATA)
	$(MKDIR) $(DESTDIR)$(PREFIX)
	$(COPY)  $(DESTDIR)$(PREFIX) $(DATA)


clean:
	$(ECHO) $(YELLOW)$(GARBAGE) $(NORMAL)
	$(CLEAN) $(GARBAGE)
