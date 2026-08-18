#include<bits/stdc++.h>
#define ff first
#define ss second
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 5650;
vector<pair<int,int> > v;
int n;
int dp[MAXN][MAXN];
bool cmp(pair<int,int> a, pair<int,int> b)
{
    if(a.ss == b.ss) return a.ff > b.ff;
    return a.ss > b.ss;
}

int calc(int id, int x)
{
    if(x > (n - id - 1)) return dp[id][x] = INF;
    if(id == n - 1) return dp[id][x] = 0;
    if(dp[id][x] != INF) return dp[id][x];
    int aux = calc(id + 1, x - 1);
    int aux2 = calc(id + 1, x);
    if(v[id + 1].ss < aux + v[id + 1].ff) return dp[id][x] = aux2;
    return dp[id][x] = min(aux + v[id + 1].ff, aux2);
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int a,b;
    while(cin >> a >> b) {v.push_back({a,b});}
    n = v.size();
    sort(v.begin(), v.end(), cmp);
    // for(int i = 0; i <= n; i++) calc(0,i);
    int resp = -1;

    for(int id = n - 1; id >= 0; id--)
    {
        for(int x = 1; x <= n; x++)
        {
            if(x > (n - id - 1)) {dp[id][x] = INF; continue;}

            if(v[id + 1].ss < dp[id + 1][x - 1] + v[id + 1].ff ) {dp[id][x] = dp[id + 1][x]; continue; }

            dp[id][x] = min(dp[id + 1][x], dp[id + 1][x - 1] + v[id + 1].ff);

        }
    }

    for(int i = 0; i <= n; i++)
    {
        //cerr << dp[0][i] << "||\n";
        int val = 0;
        if(dp[0][i] != INF && v[i].ss > dp[0][i] + v[i].ff) {val = i + 1;}
        else if(dp[0][i] != INF) {val = i;}
        resp = max(resp, val);
    }
    cout << resp << "\n";
}
