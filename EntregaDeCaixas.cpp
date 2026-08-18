#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int A,B,C; cin >> A >> B >> C;

	if((A < B && B < C) || (A + B < C)) cout << "1\n";
	else if((A < B && B == C) || (A == B && B < C)) cout << "2\n";
	else if(A == B && B == C) cout << "3\n";
}