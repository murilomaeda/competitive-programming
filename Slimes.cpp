#include<bits/stdc++.h>
#define int long long
using namespace std;

const int INF = 0x3f3f3f3f;
 
void solve()
{
    int N; cin >> N;
    vector<int> v(N + 3);
    vector<int> dR(N + 2), dL(N + 2), psum(N + 2);
    for(int i = 1; i <= N; i++) {cin >> v[i]; psum[i] = psum[i - 1] + v[i];}
    psum[N + 1] = psum[N];

    dR[N] = N + 1;
    for(int i = N - 1; i >= 1; i--)
    {
    	if(v[i] == v[i + 1]) dR[i] = dR[i + 1];
    	else dR[i] = i + 1;
    }

    dL[1] = 0;
    for(int i = 2; i <= N; i++)
    {
    	if(v[i] == v[i - 1]) dL[i] = dL[i - 1];
    	else dL[i] = i - 1;
    }

    vector<int> resp(N + 1);
    for(int i = 1; i <= N; i++)
    {
    	if(v[i + 1] > v[i]) {resp[i] = 1; continue;}
    	int l = i + 1, r = N;
    	while(l < r)
    	{
    		int m = (l + r)/2;
    		if(dR[i + 1] <= m and psum[m] - psum[i] > v[i]) r = m;
    		else l = m + 1;
    	}
    	if(i == N or dR[i + 1] == N + 1 or psum[N] - psum[i] <= v[i]) resp[i] = INF;
    	else resp[i] = r - i;
    }

    for(int i = 1; i <= N; i++)
    {
    	if(v[i - 1] > v[i]) {resp[i] = 1; continue;}
    	int l = 1, r = i - 1;

    	while(l < r)
    	{
    		int m = (l + r + 1)/2;
    		if(dL[i - 1] >= m and psum[i - 1] - psum[m - 1] > v[i]) l = m;
    		else r = m - 1;
    	}
    	if(i == 1 or dL[i - 1] == 0 or psum[i - 1] <= v[i]) resp[i] = min(resp[i],INF);
    	else resp[i] = min(resp[i], i - l);
    }

    for(int i = 1; i <= N; i++)
    {
    	if(resp[i] == INF) cout << "-1 ";
    	else cout << resp[i] << " ";
    }
    cout << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
