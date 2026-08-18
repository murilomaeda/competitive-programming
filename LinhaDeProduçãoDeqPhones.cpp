#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	int M; cin >> M;
	M *= 8000000;
	cout << ceil(log2(M)) << "\n";
}