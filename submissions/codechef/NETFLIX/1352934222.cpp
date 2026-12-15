#include <iostream>
using namespace std;

int main() {
	int test_cases;
	cin>>test_cases;
	while(test_cases--)
	{
	    int a, b, c, x;
	    cin>>a>>b>>c>>x;
	    if(a+b>=x || b+c>=x || c+a>=x)
	    cout<<"YES"<<endl;
	    else
	    cout<<"NO"<<endl;
	}
	return 0;
}
