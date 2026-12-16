#**************************************************************************************************
#
#   FireEscapeSimulator - raylib C++ Makefile (Windows / w64devkit)
#
#   Usage (from the project root, where this file lives):
#       make              -> build (DEBUG, console visible)
#       make run          -> build and run
#       make BUILD_MODE=RELEASE   -> optimized build, console hidden
#       make clean        -> delete obj/ and the .exe
#
#   (w64devkit ships "make.exe". If "make" is not found, use C:\w64devkit\bin\make.exe)
#
#   Project layout expected:
#       FireEscapeSimulator/
#       |-- src/*.cpp, src/*.h
#       |-- assets/
#       |-- Makefile   <- this file
#
#**************************************************************************************************

.PHONY: all run clean

# ---------------------------------------------------------------------------------------------
# PATHS  (change only these two if your folders are different). Use forward slashes!
# ---------------------------------------------------------------------------------------------
PROJECT_NAME   ?= FireEscapeSimulator
RAYLIB_PATH    ?= C:/raylib/raylib1/raylib
COMPILER_PATH  ?= C:/w64devkit/bin

# DEBUG  = console window visible (std::cout works), debug symbols
# RELEASE = optimized, console window hidden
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

# Include paths: our own src/ + raylib headers
INCLUDE_PATHS = -I. -Isrc -I$(RAYLIB_PATH)/src -I$(RAYLIB_PATH)/src/external

# Library path (libraylib.a lives in raylib/src)
LDFLAGS = -L. -L$(RAYLIB_PATH)/src

# Libraries
ifeq ($(PLATFORM_OS),WINDOWS)
    LDLIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
    # Executable icon/properties resource
    # (if the build fails because this file is missing, put a # in front of the next line)
    RES_OBJ = $(RAYLIB_PATH)/src/raylib.rc.data
    ifeq ($(BUILD_MODE),RELEASE)
        # Hide console window in release builds
        LDFLAGS += -Wl,--subsystem,windows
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
$(PROJECT_NAME)$(EXT): $(OBJS)
	$(CXX) -o $@ $(OBJS) $(RES_OBJ) $(CXXFLAGS) $(INCLUDE_PATHS) $(LDFLAGS) $(LDLIBS)
	@echo Build done: $@

# Compile each .cpp into obj/*.o (-MMD -MP tracks header changes)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) -c $< -o $@ $(CXXFLAGS) $(INCLUDE_PATHS) -MMD -MP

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

# Include auto-generated header dependencies
-include $(DEPS)