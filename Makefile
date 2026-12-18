#**************************************************************************************************
#
#   FireEscapeSimulator - raylib C++ Makefile (Windows / w64devkit)
#
#   Usage (from the project root, where this file lives):
#       make                      -> build (DEBUG, console visible)
#       make run                  -> build and run
#       make BUILD_MODE=RELEASE   -> optimized, static, console hidden, with icon
#       make clean                -> delete obj/ and the .exe
#
#   Needed in project root:  Makefile, icon.rc, icon.ico, src/, assets/
#
#**************************************************************************************************

.PHONY: all run clean

# ---------------------------------------------------------------------------------------------
# PATHS (use forward slashes!)
# ---------------------------------------------------------------------------------------------
PROJECT_NAME   ?= FireEscapeSimulator
RAYLIB_PATH    ?= C:/raylib/raylib1/raylib
COMPILER_PATH  ?= C:/w64devkit/bin

# DEBUG   = console visible, debug symbols
# RELEASE = optimized, static (no extra DLLs), console hidden
BUILD_MODE     ?= DEBUG

# ---------------------------------------------------------------------------------------------
# PLATFORM DETECTION
# ---------------------------------------------------------------------------------------------
ifeq ($(OS),Windows_NT)
    PLATFORM_OS = WINDOWS
    export PATH := $(COMPILER_PATH);$(PATH)
    EXT = .exe
else
    UNAMEOS := $(shell uname)
    ifeq ($(UNAMEOS),Linux)
        PLATFORM_OS = LINUX
    endif
    ifeq ($(UNAMEOS),Darwin)
        PLATFORM_OS = OSX
    endif
    EXT =
endif

# ---------------------------------------------------------------------------------------------
# COMPILER (C++)
# ---------------------------------------------------------------------------------------------
CXX = g++

CXXFLAGS = -Wall -std=c++17 -Wno-missing-braces

ifeq ($(BUILD_MODE),DEBUG)
    CXXFLAGS += -g -O0
else
    CXXFLAGS += -s -O2
endif

INCLUDE_PATHS = -I. -Isrc -I$(RAYLIB_PATH)/src -I$(RAYLIB_PATH)/src/external

LDFLAGS = -L. -L$(RAYLIB_PATH)/src

# ---------------------------------------------------------------------------------------------
# LIBRARIES / ICON
# ---------------------------------------------------------------------------------------------
RES_OBJ =

ifeq ($(PLATFORM_OS),WINDOWS)
    LDLIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
    # Icon resource (compiled from icon.rc by windres)
    RES_OBJ = obj/icon.o
    ifeq ($(BUILD_MODE),RELEASE)
        # Hide console + static link so other PCs need no DLLs
        LDFLAGS += -Wl,--subsystem,windows -static -static-libgcc -static-libstdc++
    endif
endif
ifeq ($(PLATFORM_OS),LINUX)
    LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif
ifeq ($(PLATFORM_OS),OSX)
    LDLIBS = -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreAudio -framework CoreVideo
endif

# ---------------------------------------------------------------------------------------------
# SOURCES / OBJECTS
# ---------------------------------------------------------------------------------------------
SRC_DIR = src
OBJ_DIR = obj

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

# ---------------------------------------------------------------------------------------------
# TARGETS
# ---------------------------------------------------------------------------------------------
all: $(PROJECT_NAME)$(EXT)

# Link
$(PROJECT_NAME)$(EXT): $(OBJS) $(RES_OBJ)
	$(CXX) -o $@ $(OBJS) $(RES_OBJ) $(CXXFLAGS) $(INCLUDE_PATHS) $(LDFLAGS) $(LDLIBS)
	@echo Build done: $@

# Compile each .cpp into obj/*.o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) -c $< -o $@ $(CXXFLAGS) $(INCLUDE_PATHS) -MMD -MP

# Compile the icon resource
$(OBJ_DIR)/icon.o: icon.rc icon.ico | $(OBJ_DIR)
	windres icon.rc -O coff -o $@

# Create obj folder if missing
$(OBJ_DIR):
	-mkdir $(OBJ_DIR)

# Build and run
run: all
	./$(PROJECT_NAME)$(EXT)

# Clean
clean:
	-rm -rf $(OBJ_DIR) $(PROJECT_NAME)$(EXT)
	@echo Cleaning done

-include $(DEPS)