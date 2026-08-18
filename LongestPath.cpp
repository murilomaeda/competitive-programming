#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;
int dp[MAXN];
vector<int> g[MAXN];
int cnt[MAXN];
vector<int> anc[MAXN];
queue<int> q;

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m; cin >> n >> m;

    for(int i = 1; i <= m; i++)
    {
        int a,b; cin >> a >> b;
        g[a].push_back(b);
        anc[b].push_back(a);
    }

    for(int i = 1; i <= n; i++) if(g[i].size() == 0) q.push(i);

    int ans = 0;
    while(!q.empty())
    {
        int cur = q.front();
        q.pop();

        for(int pcur: anc[cur])
        {
            dp[pcur] = max(dp[pcur],dp[cur] + 1);
            cnt[pcur]++;
            ans = max(dp[pcur],ans);
            if(cnt[pcur] == g[pcur].size()) q.push(pcur);
        }
    }

    cout << ans;

}
