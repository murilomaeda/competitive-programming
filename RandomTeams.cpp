#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	int N,M; cin >> N >> M;

	int mx = ((N - M + 1)*(N - M))/2;
	int mn = (((N/M)*(N/M - 1))/2LL)*(M - (N%M)) + (((N/M + 1)*(N/M))/2)*(N%M);

	cout << mn << " " << mx << "\n";
}