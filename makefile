# ======================
# Compiler & Tools
# ======================
CXX := clang++

# SDL flags
SDL_CFLAGS := $(shell sdl2-config --cflags)
SDL_LIBS   := $(shell sdl2-config --libs)

# ======================
# Build Configuration
# ======================
MODE ?= debug

COMMON_FLAGS := -std=c++17 -Wall -Wextra $(SDL_CFLAGS)

DEBUG_FLAGS  := -g -O0 -fsanitize=address -fno-omit-frame-pointer
RELEASE_FLAGS := -O2

ifeq ($(MODE),debug)
	CXXFLAGS := $(COMMON_FLAGS) $(DEBUG_FLAGS)
	LDFLAGS  := $(SDL_LIBS) -fsanitize=address
else
	CXXFLAGS := $(COMMON_FLAGS) $(RELEASE_FLAGS)
	LDFLAGS  := $(SDL_LIBS)
endif

# ======================
# Directories
# ======================
SRC_DIR := src
OBJ_DIR := build
BIN := geometry_crash

# ======================
# Files
# ======================
SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

# ======================
# Targets
# ======================
all: $(BIN)

$(BIN): $(OBJS)
	@echo "Linking $@"
	$(CXX) $^ -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	@echo "Compiling $<"
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	@echo "Cleaning build files"
	rm -rf $(OBJ_DIR) $(BIN)

rebuild: clean all

# ======================
# Dependency includes
# ======================
-include $(DEPS)

.PHONY: all clean rebuild
