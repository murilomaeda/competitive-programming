#include<bits/stdc++.h>
#define int long long
using namespace std;

int test(pair<int,int> a, pair<int,int> b, int M)
{
	int resp = 0;
	if(a.first*a.second <= M) resp = max(resp,a.first*a.second);
	else resp = max(resp,M - M%a.first);

	if(b.first*b.second <= M) resp = max(resp,b.first*b.second);
	else resp = max(resp,M - M%b.first);

	if(b.first - a.first != 1) return resp;

	int mx = min(a.second,M/a.first);
	int mx1 = min(b.second, (M - mx*a.first)/b.first);



	resp = max(resp, min(M,(mx1 + min(b.second - mx1,mx))*b.first + (mx - min(b.second - mx1,mx))*a.first));
	return resp;
}
 
void solve()
{
    int N,M; cin >> N >> M;

    vector<pair<int,int>> flowers(N + 1);
    for(int i = 1; i <= N; i++) cin >> flowers[i].first;
    for(int i = 1; i <= N; i++) cin >> flowers[i].second;

    sort(flowers.begin() + 1, flowers.end());
	
	int resp = 0;
	resp = max(resp,test(flowers[1],flowers[1],M));
	for(int i = 2; i <= N; i++)
		resp = max(resp,test(flowers[i - 1],flowers[i],M));

	cout << resp << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
