import numpy as np

forest =  open("input.txt").read().replace('#','🎄').replace('.', '🍄')
treelines = []
for line in forest.split():
    treelines.append(list(line))

treelines = np.array(treelines)
print(treelines)
print()

counterA= 0
counterB= 0
for i in range(1, len(treelines)):
    counterA += ((treelines[:-i,:-i] == '🎄') & (treelines[:-i,i:] == '🎄') & (treelines[i:,:-i] == '🎄') & (treelines[i:,i:] == '🎄')).sum()
    # print(treelines[:-i,:-i])
    # print()
    # print(treelines[:-i,i:])
    # print()
    # print(treelines[i:,:-i])
    # print()
    # print(treelines[i:,i:])
    # print()
    for j in range(1, len(treelines) - i):
        print(i)
        print(j)
        print(treelines[:-i-j,j:-i])
        print()
        print(treelines[j:-i,i+j:])
        print()
        print(treelines[i:-j,:-i-j])
        print()
        print(treelines[i+j:,i:-j])
        print()
        counterB += ((treelines[:-i-j,j:-i] == '🎄') & (treelines[j:-i,i+j:] == '🎄') & (treelines[i:-j,:-i-j] == '🎄') & (treelines[i+j:,i:-j] == '🎄')).sum()

print(counterA)
print(counterB + counterA)