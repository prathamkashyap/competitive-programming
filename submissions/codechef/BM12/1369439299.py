#Solution as follows

t = int(input())
for i in range(t):
    X, N = map(int, input().split())
    #Since we used the '/' operator, it returned a decimal value instead of the expected integral value
    points_per_testcase = X//10
    score = points_per_testcase*N
    print(score)