# Solution as follows

t = int(input())           
for i in range(t):
    #Accept 1 integer as input
    X = int(input())
    #Primary condition in the problem statement
    if X > 100:               
        print(X-10)
    else:
        print(X)