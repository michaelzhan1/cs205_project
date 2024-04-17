#!/usr/bin/env bash
# File       : submit_check.sh
# Description: Submit a test job to check your implementation
# Copyright 2023 Harvard University. All Rights Reserved.
#SBATCH --job-name=mpi_runner
#SBATCH --output="Job Outputs"/mpi_runner_%j.out
#SBATCH --mem=2048
#SBATCH --nodes=1
#SBATCH --ntasks=9
#SBATCH --cpus-per-task=1
#SBATCH --time=00:15:00

spack load gcc@13.2.0
make mpi

# run
srun -c $SLURM_CPUS_PER_TASK --mpi=pmix ./MPIRunner 2