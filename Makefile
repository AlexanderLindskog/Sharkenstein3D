#
# Makefile
#

# Folders
SRC = src

# this is the directory I will compile from (i.e. the argument to -I)
IDIR := include

# all object files will be put here
OBJDIR := objdir

# Compiler (g++)
CCC = g++

# Compiling flags
CCFLAGS +=  -Wno-deprecated-declarations -Wall -Wextra -pedantic -std=c++17 -Weffc++ -I$(SFML_ROOT)/include

LDFLAGS += -L$(SFML_ROOT)/lib -lsfml-graphics -lsfml-audio -lsfml-window -lsfml-system

# file which contains the main function
MAINFILE := main.cc

# Object modules
MAIN = $(addprefix $(OBJDIR)/, main.o State.o Game.o Hajscore.o Main_Menu.o Button.o Map.o)
TEST = $(addprefix $(OBJDIR)/, main.o State.o Game.o Hajscore.o Main_Menu.o Button.o Map.o Map_Tile.o)

# Main objetice - created with 'make' or 'make main'.
main.out: $(MAIN)
	$(CCC) -I$(IDIR) $(CCFLAGS) -o $@ $^ $(LDFLAGS)

test.out: $(TEST)
	$(CCC) -I$(IDIR) $(CCFLAGS) -o $@ $^ $(LDFLAGS)

# Part objectives
$(OBJDIR)/%.o:  $(SRC)/%.cc $(IDIR)/%.h | dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $< -o $@

$(OBJDIR)/main.o: $(SRC)/main.cc
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $< -o $@

$(OBJDIR)/test_main.o: $(SRC)/test_main.cc
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $< -o $@

dir:
	@mkdir -p $(OBJDIR)

# 'make clean' removes object files and memory dumps.
clean:
	@ \rm -rf $(OBJDIR)/*.o *.gch core

# 'make zap' also removes the executable and backup files.
zap: clean
	@ \rm -rf *.out *~

