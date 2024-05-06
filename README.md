# A Parallel Chess Engine
**CS 205 Final Project, Team 20**</br>
Alex Buzali (`alexbuzali@g.harvard.edu`), Sudhan Chitgopkar (`sudhanchitgopkar@g.harvard.edu`),
Stephanie Monson (`smonson@g.harvard.edu`), Michael Zhan (`michaelzhan@g.harvard.edu`)

## Building & Running
### Implementations

There are three implementations available in different releases and on different branches:
|	Implementation		|	Branch Name	|   	Release Name	|
|---------------------|-------------|---------------|
| Initial Serial	|	`serial_original`| `parallel-submission-v.1.0.0` |	
| Serialized version of parallel | `serial_twotree`| `parallel-serialized-submission-v.1.0.0` |
| Fully parallelized	| `main`	| `serial-submission-v.1.0.0` |

To run an implementation *other than the fully parallelized one*,
1. Clone the repo:
	- ```$ git clone git@code.harvard.edu:CS205/team20_2024.git```
2. Switch to the branch of your choosing
	- ```$ git switch <branch-name>```
### Building & Running
#### Engine v. Engine
1. Use the `MakeFile` to compile
2. Run the `runner` with specified flags
	- ```sh $ mpic++ -n 2 ./MPIRunner 3 1``` runs the parallelized engine with 2 processes, `depth` = 3 and $\alpha-\beta$ pruning enabled. Alternatively, the parallelized engine can be run on the cluster by modifying `mpi_omp_script.sh` and running ```sb $ sbatch mpi_omp_script.sh```.
    - ```sh $ ./runner 2 ab > outputfile.txt``` runs with `depth` = 2 and $\alpha-\beta$ pruning enabled

> [!NOTE]
> `Make` commands may be different across branches and implementations

> [!WARNING]
> Running at `depth` 5+ may take a significant amount of time

#### Engine v. External Player
To play against the engine (or have it play against a different engine),
1. Switch to the `serial_original` implementation 
2. Run `make external`

> [!NOTE]
> `make external` defaults to `depth` 3 **without** $\alpha-\beta$ pruning. This can be modified in the `MakeFile`
