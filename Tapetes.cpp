#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int L,N; cin >> L >> N;

	int resp = (N - 1) + (L - N + 1)*(L - N + 1);

	cout << resp << "\n";
}