#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N,K; cin >> N >> K;

	vector<int> v(N);

	for(int &x : v) cin >> x;

	sort(v.begin(),v.end());

	int r = v.size() - 1, l = 0;
	int resp = 0;
	for(int i = 1; i <= 2*N - 1; i++)
	{
		int cur = (i + 1)/2 - 1;
		if(i%2 == 1) {resp += (abs(r - l) <= K + 1) ? 1 : 0; l++;}
		else {resp += (v[cur + 1] - v[cur] - 1)*((abs(r - l) <= K ? 1 : 0)); r--;}
	}

	cout << resp << "\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}