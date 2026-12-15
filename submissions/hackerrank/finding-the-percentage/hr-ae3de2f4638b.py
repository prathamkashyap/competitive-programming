if __name__ == '__main__':
    import math
    n = int(input())
    student_marks = {}
    for _ in range(n):
        name, *line = input().split()
        scores = list(map(float, line))
        student_marks[name] = scores
    query_name = input()
    val=0
    for i in student_marks[query_name]:
        val += i
    print(format(val/3, ".2f"))
    # format(number, ".2f") 
