#include <iostream>
using namespace std;
int main() {
	int num;
	cin >> num;    //Reading input from STDIN
	// cout << "Input number is " << num << endl;	// Writing output to STDOUT
	int fact = 1;
	for (int i=2; i<=num; i++) {
		fact*=i;
	}
	cout << fact;
}