import sys

args = sys.argv[1:]

seed = args[0]
pw_start = int(args[1])
pw_len = int(args[2])
n = 1

while (len(seed) < (pw_start + pw_len)):
    seed += seed[n-1:n+n-1][::-1]
    # print(seed)
    n += 1

print(seed[pw_start-1:pw_start-1+pw_len])