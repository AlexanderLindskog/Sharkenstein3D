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
MAIN = $(addprefix $(OBJDIR)/, main.o  Game.o  State.o  Menu_State.o  Game.o)

MAIN_MENU = $(addprefix $(OBJDIR)/, main.o State.o Game.o Hajscore.o Main_Menu.o Button.o )

SHOWCASE = $(addprefix $(OBJDIR)/, showcase.o)

STATE_TEST = $(addprefix $(OBJDIR)/, main.o Game.o State.o Hajscore.o)

# Main objetice - created with 'make' or 'make main'.
main.out: $(MAIN)
	$(CCC) -I$(IDIR) $(CCFLAGS) -o $@ $^ $(LDFLAGS)

# Main_Menu
Main_Menu.out: $(MAIN_MENU)
	$(CCC) -I$(IDIR) $(CCFLAGS) -o $@ $^ $(LDFLAGS)

showcase.out: $(SHOWCASE)
	$(CCC) -I$(IDIR) $(CCFLAGS) -o $@ $^ $(LDFLAGS)

state_test.out: $(STATE_TEST)
	$(CCC) -I$(IDIR) $(CCFLAGS) -o $@ $^ $(LDFLAGS)

# Part objectives
$(OBJDIR)/%.o:  $(SRC)/%.cc | dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $< -o $@

dir:
	@mkdir -p $(OBJDIR)

# 'make clean' removes object files and memory dumps.
clean:
	@ \rm -rf $(OBJDIR)/*.o *.gch core

# 'make zap' also removes the executable and backup files.
zap: clean
	@ \rm -rf *.out *~

