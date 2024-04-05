CXX = g++
CXXFLAGS = -std=c++20 -Wall

test:
	rm -rf Runner output.txt output.pgn
	$(CXX) $(CXXFLAGS) GameState.cpp ChessEngine.cpp Runner.cpp -o Runner
	./Runner 2 > output.txt

external:
	rm -rf RunnerExternal output.txt output.pgn
	$(CXX) $(CXXFLAGS) GameState.cpp ChessEngine.cpp ExternalPlayer.cpp RunnerExternal.cpp -o RunnerExternal
	./RunnerExternal 3

ab:
	rm -rf Runner output.txt
	$(CXX) $(CXXFLAGS) GameState.cpp ChessEngine.cpp Runner.cpp -o Runner
	./Runner 2 ab #> output.txt

clean:
	rm -rf Runner RunnerExternal output.txt output.pgn
