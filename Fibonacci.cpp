#include<bits/stdc++.h>
using namespace std;

//We define a type return, a name and arguments
int Fibonacci(int x)
{
	if(x == 1 or x == 2) return 1;

	return Fibonacci(x - 1) + Fibonacci(x - 2);
}

int main()
{
	int Q; cin >> Q;

	while(Q--)
	{
		int x; cin >> x;

		cout << Fibonacci(10) << "\n";
	}
}
