import numpy as np

forest =  open("input.txt").read().replace('#','🎄').replace('.', '🍄')
treelines = []
for line in forest.split():
    treelines.append(list(line))

treelines = np.array(treelines)

counter = 0
for i in range(1, len(treelines)):
    counter += ((treelines[:-i,:-i] == '🎄') & (treelines[:-i,i:] == '🎄') & (treelines[i:,:-i] == '🎄') & (treelines[i:,i:] == '🎄')).sum()

print(counter)