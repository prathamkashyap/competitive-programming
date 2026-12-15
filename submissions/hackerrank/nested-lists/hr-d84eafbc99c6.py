if __name__ == '__main__':
    grade_to_names={}
    for i in range(int(input())):
        name = input()
        score = float(input())
        
        if score in grade_to_names:
            grade_to_names[score].append(name)
        else:
            grade_to_names[score] = [name]
    second_lowest_students_key = sorted(grade_to_names.keys())[1]
    second_lowest_students = sorted(grade_to_names[second_lowest_students_key])
    for name in second_lowest_students:
        print(name)
