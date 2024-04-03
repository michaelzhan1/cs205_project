CXX = g++
CXXFLAGS = -std=c++20 -Wall

test:
	rm -rf Runner output.txt output.pgn
	$(CXX) $(CXXFLAGS) GameState.cpp ChessEngine.cpp Runner.cpp -o Runner
	./Runner 3 > output.txt

external:
	rm -rf RunnerExternal output.txt output.pgn
	$(CXX) $(CXXFLAGS) GameState.cpp ChessEngine.cpp ExternalPlayer.cpp RunnerExternal.cpp -o RunnerExternal
	./RunnerExternal 3

ab:
	rm -rf Runner output.txt
	$(CXX) $(CXXFLAGS) GameState.cpp ChessEngine.cpp Runner.cpp -o Runner
	./Runner 2 ab > output.txt

clean:
	rm -rf Runner RunnerExternal output.txt output.pgn

# TARGET = Runner

# ifndef DEPTH1
# 	DEPTH1 = 5
# endif

# ifndef DEPTH2
# 	DEPTH2 = 5
# endif

# all: $(TARGET)

# $(TARGET): Runner.o
# 	$(CXX) $(CXXFLAGS) -o $(TARGET) Runner.o

# Runner.o: Runner.cpp
# 	$(CXX) $(CXXFLAGS) -c Runner.cpp $(DEPTH1) $(DEPTH2)

# clean:
# 	rm -f $(TARGET) Runner.o

# %:
# 	$(error Unknown target $@. Maybe trying using DEPTH1= or DEPTH2=?)