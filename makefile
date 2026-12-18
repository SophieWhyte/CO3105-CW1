# The following just specifies some variables for "flexibility".
 
# Specify the C++ compiler
CXX     = g++
 
# Specify options to pass to the compiler. Here it sets the optimisation
# level, outputs debugging info for gdb, and C++ version to use.
CXXFLAGS = -Wall -O0 -g -std=c++17
 
all: main GameTesterMain
 
# The two executables
main: main.o GameEntities.o BattleLogic.o GameLogic.o Shop.o
	$(CXX) $(CXXFLAGS) main.o GameEntities.o BattleLogic.o GameLogic.o Shop.o -o main
 
GameTesterMain: GameTesterMain.cpp GameEntities.o GameTester.o BattleLogic.o GameLogic.o Shop.o
	$(CXX) $(CXXFLAGS) GameTesterMain.cpp GameEntities.o GameTester.o BattleLogic.o GameLogic.o Shop.o -o GameTesterMain
 
# The -c command produces the object file
main.o: main.cpp GameEntities.h Shop.h GameLogic.h BattleLogic.h
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o
 
GameEntities.o: GameEntities.cpp GameEntities.h BattleLogic.h GameLogic.h
	$(CXX) $(CXXFLAGS) -c GameEntities.cpp -o GameEntities.o
 
BattleLogic.o: BattleLogic.cpp BattleLogic.h GameEntities.h Shop.h GameLogic.h
	$(CXX) $(CXXFLAGS) -c BattleLogic.cpp -o BattleLogic.o
 
GameLogic.o: GameLogic.cpp GameLogic.h GameEntities.h BattleLogic.h
	$(CXX) $(CXXFLAGS) -c GameLogic.cpp -o GameLogic.o
 
Shop.o: Shop.cpp Shop.h GameEntities.h GameLogic.h
	$(CXX) $(CXXFLAGS) -c Shop.cpp -o Shop.o
 
GameTester.o: GameTester.cpp GameTester.h GameEntities.h
	$(CXX) $(CXXFLAGS) -c GameTester.cpp -o GameTester.o
 
# Some cleanup functions, invoked by typing "make clean" or "make deepclean"
deepclean:
	rm -f *~ *.o GameTesterMain main *.stackdump
 
clean:
	rm -f *.o GameTesterMain main
 