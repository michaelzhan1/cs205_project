import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import sys

# read in memory data
depth = sys.argv[1]
papi_path = f"papi_depth{depth}_T1.txt" 

with open(papi_path, 'r') as file:
    lines = file.readlines()
    for i in range(len(lines)):
        if "Memory Load and Stores" in lines[i]:
            # Extract the number from the next line
            memory_load_stores = int(lines[i+1].strip())

# read in node data 
node_path = f"nodes_depth{depth}_T1.txt" 
df = pd.read_csv(node_path)

print(df.columns)

plt.figure()
#plt.plot(df.index, df['nNodes'])
plt.plot(df[df['Player'] == 1].index, df[df['Player'] == 1]['nNodes'], label = "P1")
plt.plot(df[df['Player'] == 0].index, df[df['Player'] == 0]['nNodes'], label = "P2")
# Add labels and legend
plt.xlabel('Turn')
plt.ylabel('Total Nodes')
#plt.colorbar(label='Player')
plt.title(f'Total Nodes in Tree by Turn for Depth {depth}')
plt.savefig(f"totalnodes_d{depth}.png")

plt.figure()
#plt.plot(df.index, df['AvgChildrenPerNode'])
plt.plot(df[df['Player'] == 1].index, df[df['Player'] == 1]['AvgChildrenPerNode'], label = "P1")
plt.plot(df[df['Player'] == 0].index, df[df['Player'] == 0]['AvgChildrenPerNode'], label = "P2")

# Add labels and legend
plt.xlabel('Turn')
plt.ylabel('Avg Children per Node')
#plt.colorbar(label='Player')
plt.title(f'Avg Children per Node by Turn for Depth {depth}')
plt.savefig(f"avgchildren_d{depth}.png")

plt.figure()
#plt.plot(df.index, df['nBases'])
plt.plot(df[df['Player'] == 1].index, df[df['Player'] == 1]['nBases'], label = "P1")
plt.plot(df[df['Player'] == 0].index, df[df['Player'] == 0]['nBases'], label = "P2")
# Add labels and legend
plt.xlabel('Turn')
plt.ylabel('Leaf Nodes')
#plt.colorbar(label='Player')
plt.title(f'Leaf Nodes by Turn for Depth {depth}')
plt.savefig(f"leafnodes_d{depth}.png")

print(df.dtypes)
print(f"Sum of leafs over entire game: {df['nBases'].sum()}")


# ROOFLINE ANALYSIS

# Plot roofling