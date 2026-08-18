#include<bits/stdc++.h>
using namespace std;

int main()
{
	int N; cin >> N;

	cout << (N + (3 - (N%3))%3)/3 << "\n";
}