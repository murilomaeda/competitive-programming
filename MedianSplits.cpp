#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;

void solve()
{
	int N,K; cin >> N >> K;

	vector<int> v(N + 1), psum(N + 5), ssum(N + 5), mxsuf(N + 5), mxpref(N + 5), minsuf(N + 5);

	for(int i = 1; i <= N; i++)
	{
		int cur; cin >> cur;
		if(cur > K) v[i] = 1;
		else v[i] = -1;

		psum[i] = psum[i - 1] + v[i];
		mxpref[i] = max(mxpref[i - 1],psum[i]);
	}

	minsuf[N + 1] = minsuf[N + 2] = INF;
	for(int i = N; i >= 1; i--) {ssum[i] = ssum[i + 1] + v[i]; mxsuf[i] = max(mxsuf[i + 1],ssum[i]); minsuf[i] = min(minsuf[i + 1],ssum[i]);}


	 bool caso1 = false, caso2 = false, caso3 = false;

	for(int i = 1; i <= N; i++)
	{
		// cerr << psum[i] << " " << ssum[i + 1] - mxsuf[i + 2] << "||\n";
		if(psum[i] <= 0 && ssum[i + 1] - mxsuf[i + 2] <= 0) caso1 = true;

		// cerr << psum[i] << " " << minsuf[i + 2] << "||\n";
		if(psum[i] <= 0 && minsuf[i + 2] <= 0) caso2 = true;
	}

	for(int i = N; i >= 1; i--) if(psum[i - 1] - mxpref[i - 2] <= 0 && ssum[i] <= 0) caso3 = true;

	// cerr << caso1 << " " << caso2 << " " << caso3 << "||\n";
	if(caso1 || caso2 || caso3) cout << "YES\n";
	else cout << "NO\n";


}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}