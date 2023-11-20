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
CCFLAGS += -MMD -Wno-deprecated-declarations -Wall -Wextra -pedantic -std=c++17 -Weffc++ -I$(SFML_ROOT)/include

LDFLAGS += -L$(SFML_ROOT)/lib -lsfml-graphics -lsfml-audio -lsfml-window -lsfml-system

# Object modules
MAIN = $(addprefix $(OBJDIR)/, main.o Program.o State.o Game.o Hajscore.o Main_Menu.o Button.o Map.o Game_Object.o Static.o Dynamic.o Star.o Projectile.o Mortal.o Player.o Map_Tile.o Enemy.o Melee.o Weapon.o Rocket_Launcher.o)

OBJECT_TEST = $(addprefix $(OBJDIR)/, test_star.o Game_Object.o Static.o Dynamic.o Star.o Projectile.o Mortal.o Player.o)
TEST = $(addprefix $(OBJDIR)/,  main.o Program.o State.o Game.o Hajscore.o Main_Menu.o Button.o Map.o Game_Object.o Static.o Dynamic.o Star.o Projectile.o Mortal.o Player.o Map_Tile.o)
# Main objectives - created with 'make' or 'make main'.
main.out: $(MAIN)
	$(CCC) -I$(IDIR) $(CCFLAGS) -o $@ $^ $(LDFLAGS)

#kommentar
object_test.out: $(OBJECT_TEST)
	$(CCC) -I$(IDIR) $(CCFLAGS) -o $@ $^ $(LDFLAGS)

test.out: $(TEST)
	$(CCC) -I$(IDIR) $(CCFLAGS) -o $@ $^ $(LDFLAGS)

# Part objectives
$(OBJDIR)/%.o:  $(SRC)/%.cc $(IDIR)/%.h | dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $< -o $@

$(OBJDIR)/main.o: $(SRC)/main.cc | dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $< -o $@

$(OBJDIR)/test_main.o: $(SRC)/test_main.cc | dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $< -o $@

$(OBJDIR)/test_star.o: $(SRC)/test_star.cc | dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $< -o $@

dir:
	@mkdir -p $(OBJDIR)

# Include automatically generated dependency files
-include $(wildcard $(OBJDIR)/*.d)

# 'make clean' removes object files and memory dumps.
clean:
	@ \rm -rf $(OBJDIR)/*.o $(OBJDIR)/*.d *.gch core

# 'make zap' also removes the executable and backup files.
zap: clean
	@ \rm -rf *.out *~