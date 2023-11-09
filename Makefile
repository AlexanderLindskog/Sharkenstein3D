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
MAIN =  $(OBJDIR)/main.o  $(OBJDIR)/Game.o  $(OBJDIR)/State.o  $(OBJDIR)/Menu_State.o  $(OBJDIR)/Game.o 

# Main objetice - created with 'make' or 'make main'.
main.out: $(MAIN) Makefile
	$(CCC) -I$(IDIR) $(CCFLAGS) -o $@ $(MAIN) $(LDFLAGS)

# Part objectives
$(OBJDIR)/%.o:  $(SRC)/%.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/%.cc -o $@

dir:
	@mkdir -p $(OBJDIR)

# 'make clean' removes object files and memory dumps.
clean:
	@ \rm -rf $(OBJDIR)/*.o *.gch core

# 'make zap' also removes the executable and backup files.
zap: clean
	@ \rm -rf main *~

