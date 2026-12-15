# Solution as follows

t = int(input())           
for i in range(t):
    #Accept 3 integers inputs.
    X, Y, A = map(int,input().split())
    if A >= X and A < Y:
        #Text output has to be printed within ''
        print('YES')        
    else:
        print('NO')