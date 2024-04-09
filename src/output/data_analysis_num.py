import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import sys

for addin in ['','ab_']:    
    if addin == 'ab_':
        print("ALPHA BETA")
    else: print("NORMAL")
    # read in memory data
    papi_path2 = f"{addin}papi_depth2_T1.txt" 
    papi_path3 = f"{addin}papi_depth3_T1.txt" 


    # EXTRACT MEMORY
    with open(papi_path2, 'r') as file:
        lines = file.readlines()
        for i in range(len(lines)):
            if "Memory Load and Stores" in lines[i]:
                # Extract the number from the next line
                memory_load_stores2 = int(lines[i+1].strip())

    with open(papi_path3, 'r') as file:
        lines = file.readlines()
        for i in range(len(lines)):
            if "Memory Load and Stores" in lines[i]:
                # Extract the number from the next line
                memory_load_stores3 = int(lines[i+1].strip())

    # EXTRACT NODE DATA
    # read in node data 
    node_path = f"{addin}nodes_depth2_T1.txt" 
    df2 = pd.read_csv(node_path)

    node_path = f"{addin}nodes_depth3_T1.txt" 
    df3 = pd.read_csv(node_path)

    print(f"Sum of leafs over entire 2-depth game: {df2['nBases'].sum()}")
    print(f"Sum of nodes over entire 2-depth game: {df2['nNodes'].sum()}")
    print(f"Memory accesses for 2-depth game: {memory_load_stores2}")
    print(f"Average Children Per Node for 2-depth game: {df2['AvgChildrenPerNode'].mean()}")
    print(f"Number of Moves: {len(df2)}")

    print(f"Sum of leafs over entire 3-depth game: {df3['nBases'].sum()}")
    print(f"Sum of nodes over entire 3-depth game: {df3['nNodes'].sum()}")
    print(f"Memory accesses for 3-depth game: {memory_load_stores3}")
    print(f"Number of Moves: {len(df3)}")
    print(f"Average Children Per Node for 3-depth game: {df3['AvgChildrenPerNode'].mean()}")
    if addin == "ab_":
        papi_path4 = f"{addin}papi_depth4_T1.txt" 


        # EXTRACT MEMORY
        with open(papi_path4, 'r') as file:
            lines = file.readlines()
            for i in range(len(lines)):
                if "Memory Load and Stores" in lines[i]:
                    # Extract the number from the next line
                    memory_load_stores4 = int(lines[i+1].strip())

        node_path = f"{addin}nodes_depth4_T1.txt" 
        df4 = pd.read_csv(node_path)

        print(f"Sum of leafs over entire 4-depth game: {df4['nBases'].sum()}")
        print(f"Sum of nodes over entire 4-depth game: {df4['nNodes'].sum()}")
        print(f"Memory accesses for 4-depth game: {memory_load_stores4}")
        print(f"Number of Moves: {len(df4)}")
        print(f"Average Children Per Node for 4-depth game: {df2['AvgChildrenPerNode'].mean()}")


        


# ROOFLINE ANALYSIS

# Plot roofling