if __name__ == '__main__':
    N = int(input())
    arr=[]
    for i in range(N):
        cmds = input().split()
        if "append" in cmds:
            arr.append(int(cmds[1]))
        elif "insert" in cmds:
            arr.insert(int(cmds[1]), int(cmds[2]))
        elif "remove" in cmds:
            arr.remove(int(cmds[1]))
        elif "sort" in cmds:
            arr.sort()
        elif "pop" in cmds:
            arr.pop()
        elif "reverse" in cmds:
            arr.reverse()
        else:
            print(arr) 
