#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2e6 + 10;
const int INF = 1e9;

int crivo[MAXN];
 
void solve()
{
    int N,M; cin >> N >> M;

    for(int i = 1; i <= (N + M); i++) crivo[i] = 0;
    vector<int> a(N + 1), b(M + 1);

    int mmc = 1;

   	for(int i = 1; i <= N; i++)
   	{
   		cin >> a[i];
   		if(mmc < INF) mmc = lcm(a[i],mmc);
   		if(mmc > INF) mmc = INF;
   	}

   	sort(a.begin() + 1, a.end());

  	for(int i = 1; i <= N; i++)
  	{
  		if(crivo[a[i]] == 0)
  		{
  			for(int j = a[i]; j <= (N + M); j += a[i])
  				crivo[j] = 1;
  		}
  	}

  	int cntA = 0, cntB = 0;	
  	int dois = 0;

   	for(int i = 1; i <= M; i++)
   	{
   		cin >> b[i];

   		if(b[i] >= mmc && b[i]%mmc == 0) cntA++;
   		else if(crivo[b[i]] == 0) cntB++;
   		else dois++;
   	}

   	if(dois%2 == 1) cntB--;

   	if(cntA == cntB) cout << "Bob\n";
   	if(cntA > cntB) cout << "Alice\n";
   	if(cntA < cntB) cout << "Bob\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
