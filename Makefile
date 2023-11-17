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

# Object modules
MAIN = $(addprefix $(OBJDIR)/, main.o Program.o State.o Game.o Hajscore.o Main_Menu.o Button.o Map.o Game_Object.o Static.o Dynamic.o Star.o Projectile.o Mortal.o Player.o)

OBJECT_TEST = $(addprefix $(OBJDIR)/, test_star.o Game_Object.o Static.o Dynamic.o Star.o Projectile.o Mortal.o Player.o)

# Main objetice - created with 'make' or 'make main'.
main.out: $(MAIN)
	$(CCC) -I$(IDIR) $(CCFLAGS) -o $@ $^ $(LDFLAGS)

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