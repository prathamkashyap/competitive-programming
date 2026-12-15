#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

long long N;
vector<long long> special;

void generate(long long x) {
    if (x > N)
        return;

    if (x != 0)
        special.push_back(x);

    generate(x * 10 + 4);
    generate(x * 10 + 7);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N;

    generate(0);

    long long answer = 0;

    for (int i = 0; i < (int)special.size(); i++) {
        for (int j = i + 1; j < (int)special.size(); j++) {
            if (gcd(special[i], special[j]) == 1)
                answer++;
        }
    }

    cout << answer << '\n';

    return 0;
}