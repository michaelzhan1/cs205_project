CXX = g++
CXXFLAGS = -std=c++20 -Wall

TARGET = Runner

all: $(TARGET)

$(TARGET): Runner.o
	$(CXX) $(CXXFLAGS) -o $(TARGET) Runner.o

Runner.o: Runner.cpp
	$(CXX) $(CXXFLAGS) -c Runner.cpp

clean:
	rm -f $(TARGET) Runner.o