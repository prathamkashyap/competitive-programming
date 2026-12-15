#include <bits/stdc++.h>
using namespace std;

int main() {
	int t=0;
	cin >> t;
	int n=0, x=0, y=0;
    int curr_ball = 0;
    int use = 0;
	while (t--) {
	    cin >> n >> x >> y;
	    for (int i=0; i<n; i++) {
	        cin >> curr_ball;
	        if (curr_ball >= x && curr_ball <= y) use++;
	    }
	    cout << use << endl;
	    use = 0;
	}

}
