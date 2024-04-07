CXX = g++
CXXFLAGS = -std=c++20 -Wall

test:
	rm -rf Runner testOutput.txt abOutput.txt output.pgn
	$(CXX) $(CXXFLAGS) GameState.cpp ChessEngine.cpp Runner.cpp -o Runner
	./Runner 2 > testOutput.txt

external:
	rm -rf RunnerExternal testOutput.txt abOutput.txt output.pgn
	$(CXX) $(CXXFLAGS) GameState.cpp ChessEngine.cpp ExternalPlayer.cpp RunnerExternal.cpp -o RunnerExternal
	./RunnerExternal 3

ab:
	rm -rf Runner testOutput.txt abOutput.txt
	$(CXX) $(CXXFLAGS) GameState.cpp ChessEngine.cpp Runner.cpp -o Runner
	./Runner 2 ab > abOutput.txt

clean:
	rm -rf Runner RunnerExternal testOutput.txt abOutput.txt output.pgn
