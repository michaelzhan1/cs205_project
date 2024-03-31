CXX = g++
CXXFLAGS = -std=c++20 -Wall

test:
	$(CXX) $(CXXFLAGS) GameState.cpp ChessEngine.cpp Runner.cpp -o Runner

run:
	./Runner 1 1 > output.txt

clean:
	rm -f Runner output.txt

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