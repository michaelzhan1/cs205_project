#!/usr/bin/env bash
#SBATCH --job-name=chess_mpi_omp
#SBATCH --output=chess_mpi_omp_%j.out
#SBATCH --nodes=2
#SBATCH --ntasks=4
#SBATCH --cpus-per-task=6
#SBATCH --time=00:05:00

spack load gcc@13.2.0
make mpi
srun --ntasks $SLURM_NTASKS --cpus-per-task $SLURM_CPUS_PER_TASK --mpi=pmix ./MPIRunner 3 1 OMP_NUM_THREADS=$SLURM_CPUS_PER_TASK