# Makefile

# Folders
SRC_DIR = src
INCLUDE_DIR = include
OBJ_DIR = obj

# Compiler
CXX = g++

# Compilation flags
CXXFLAGS += -Wno-deprecated-declarations -Wall -Wextra -pedantic -std=c++17 -Weffc++ -I$(SFML_ROOT)/include -I$(INCLUDE_DIR)

# Dependency generation flags
CXXFLAGS += -MMD -MP

# Linking flags
LDFLAGS += -L$(SFML_ROOT)/lib -lsfml-graphics -lsfml-audio -lsfml-window -lsfml-system

# Additional flags for macOS
ifeq ($(shell uname -s),Darwin)
	CXXFLAGS += -stdlib=libc++
	LDFLAGS += -stdlib=libc++
endif

# Main source files
MAIN_SRC = $(SRC_DIR)/main.cc
TEST_SRC = $(SRC_DIR)/test_star.cc

# Object files
MAIN_OBJ = $(OBJ_DIR)/main.o $(OBJ_DIR)/State.o $(OBJ_DIR)/Game.o $(OBJ_DIR)/Hajscore.o $(OBJ_DIR)/Main_Menu.o $(OBJ_DIR)/Button.o $(OBJ_DIR)/Map.o
TEST_OBJ = $(OBJ_DIR)/test_star.o $(OBJ_DIR)/Game_Object.o $(OBJ_DIR)/Static.o $(OBJ_DIR)/Dynamic.o $(OBJ_DIR)/Star.o $(OBJ_DIR)/Projectile.o $(OBJ_DIR)/Mortal.o $(OBJ_DIR)/Player.o

# Dependency files
MAIN_DEPS = $(MAIN_OBJ:.o=.d)
TEST_DEPS = $(TEST_OBJ:.o=.d)

# Executables
MAIN_OUT = main.out
TEST_OUT = test_star.out

# Targets
all: $(MAIN_OUT)

test: $(TEST_OUT)

$(MAIN_OUT): $(MAIN_OBJ) | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(TEST_OUT): $(TEST_OBJ) | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cc | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	@rm -rf $(OBJ_DIR)/*.o *.out *~

# Include dependency files
-include $(MAIN_DEPS)
-include $(TEST_DEPS)