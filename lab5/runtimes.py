import random
import sys

N = 500
C = 1000
B = 200
CONSTANT = 10

# Path to directory
path = sys.argv[1]

# Varying levels of correlation
for correlation_level in range(0, 41):
    fileName = path + str(correlation_level) + ".txt"
    with open(fileName,'w') as fileObj:
        fileObj.write(str(N) + "\n")
        for i in range(1, N + 1):
            weight = random.randint(1, B)
            # Variance decreases with correlation level
            profit = weight + random.randint(correlation_level, 40)
            fileObj.write(str(i) + " " + str(profit) + " " + str(weight) + "\n")
        fileObj.write(str(C))
