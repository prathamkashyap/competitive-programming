#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

class Student{
    public:
    int scores[5], val, sum=0;
    void input(){
        for(int i=0; i<5; i++){
            cin >> val;
            scores[i] = val;
            sum+=val;
        }
    }
    int calculateTotalScore(){
        return sum;
    }
};
int main() {
    int t, counter=0;
    cin >> t;
    Student s[t];
    for(int i=0; i<t; i++){
        s[i].input();
        if(s[i].calculateTotalScore() > s[0].calculateTotalScore()){
            counter++;
        }
    }
    cout << counter;
    return 0;
}
