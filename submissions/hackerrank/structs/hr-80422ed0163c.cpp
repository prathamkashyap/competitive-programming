#include <iostream>
#include <string>
using namespace std;

// Define the struct to hold student information
struct Student {
    int age;
    string first_name;
    string last_name;
    int standard;
};

int main() {
    Student s;

    // Input the student's details
    cin >> s.age >> s.first_name >> s.last_name >> s.standard;

    // Output the student details in the required format
    cout << s.age << " " << s.first_name << " " << s.last_name << " " << s.standard << endl;

    return 0;
}
