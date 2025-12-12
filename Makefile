# ================================================================
# Cross-platform Raylib Makefile (Windows + Linux/macOS)
# Compiles all .cpp files inside src/ directory
# ================================================================

# Project name
TARGET = gameoflife

# Source files (.cpp) inside src/
SRC = $(wildcard src/*.cpp)

# Output folder
BIN = bin
OUT = $(BIN)/$(TARGET)
INCLUDE_PATH = 

# Create output folder if missing
$(shell mkdir -p $(BIN) >/dev/null 2>&1)

# Compiler
CXX = g++

# Detect the platform
ifeq ($(OS),Windows_NT)
	# -------------------- WINDOWS SETTINGS --------------------
	RAYLIB_PATH = C:/raylib

	INCLUDE_PATH = -I$(RAYLIB_PATH)/raylib/src -I$(RAYLIB_PATH)/mingw/include -Iinclude
	LIB_PATH     = -L$(RAYLIB_PATH)/mingw/lib

	LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm

	OUT := $(OUT).exe
	RM = del /Q
else
	# -------------------- LINUX / macOS SETTINGS --------------------
	INCLUDE_PATH = -Iinclude
	LIB_PATH     =
	LIBS = -lraylib -lm -lpthread -ldl -lrt -lX11

	RM = rm -f
endif


# ----------------------- BUILD RULE ---------------------------
all:
	$(CXX) $(SRC) -o $(OUT) $(INCLUDE_PATH) $(LIB_PATH) $(LIBS)


# ----------------------- CLEAN RULE ---------------------------
clean:
	$(RM) $(OUT)
