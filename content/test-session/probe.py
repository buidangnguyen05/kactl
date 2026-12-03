import sys, time
a, b = map(int, sys.stdin.read().split())  # the test problem
print(a + b, flush=True)  # correct answer first, then probe:
P, X = 0, 1.0
if P == 1: assert sys.version_info >= (3, 11)  # RTE: older
if P == 2: assert sys.implementation.name == "pypy"
if P == 3: import numpy  # RTE: module missing
if P == 4: sys.exit(1)  # RTE?
if P == 5:  # recursion depth X * 1e5
    sys.setrecursionlimit(10**7)
    def f(n): return n and f(n - 1) + 1
    f(int(X * 1e5))  # RTE: C stack too small
if P == 6:  # speed: RTE iff 1e7 loop steps take > X s
    t = time.process_time(); s = 0
    for i in range(10**7): s += i
    if time.process_time() - t > X: sys.exit(1)
