if __name__ == '__main__':
    n = int(input())
    integer_list = map(int, input().split())
    obj = tuple(x for x in integer_list)
    print(hash(obj))
