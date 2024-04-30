CXX = g++
CXXFLAGS = -std=c++20 -g -Wall
MPIFLAGS = -std=c++20 -Wall -DOMPI_SKIP_MPICXX

omp_sanitize:
	rm -rf Runner testOutput.txt abOutput.txt output.pgn
	$(CXX) $(CXXFLAGS) -fopenmp -fsanitize=address GameState.cpp ChessEngine.cpp Runner.cpp -o Runner

omp:
	rm -rf Runner testOutput.txt abOutput.txt output.pgn
	$(CXX) $(CXXFLAGS) -fopenmp GameState.cpp ChessEngine.cpp Runner.cpp -o Runner

test:
	rm -rf Runner testOutput.txt abOutput.txt output.pgn
	$(CXX) $(CXXFLAGS) GameState.cpp ChessEngine.cpp Runner.cpp -o Runner
	./Runner 2 > testOutput.txt

external:
	rm -rf RunnerExternal testOutput.txt abOutput.txt output.pgn
	$(CXX) $(CXXFLAGS) GameState.cpp ChessEngine.cpp ExternalPlayer.cpp RunnerExternal.cpp -o RunnerExternal
	./RunnerExternal 3

clean:
	rm -rf Runner RunnerExternal testOutput.txt abOutput.txt output.pgn

analysis:
	rm -rf Runner testOutput.txt abOutput.txt output.pgn
	export LD_LIBRARY_PATH=/shared/software/spack/opt/spack/linux-amzn2-skylake_avx512/gcc-7.3.1/papi-6.0.0.1-jevzvgsbwnpxam5t7obqxl45ztwxwvhi/lib/:$LD_LIBRARY_PATH
	$(CXX) $(CXXFLAGS) -DANALYSIS GameState.cpp ChessEngine.cpp Runner.cpp -o Runner -I//shared/software/spack/opt/spack/linux-amzn2-skylake_avx512/gcc-7.3.1/papi-6.0.0.1-jevzvgsbwnpxam5t7obqxl45ztwxwvhi/include/ -L/shared/software/spack/opt/spack/linux-amzn2-skylake_avx512/gcc-7.3.1/papi-6.0.0.1-jevzvgsbwnpxam5t7obqxl45ztwxwvhi/lib/ -lpapi

mpi:
	mpic++ $(MPIFLAGS) -fopenmp GameState.cpp ChessEngine.cpp MPIRunner.cpp -o MPIRunner