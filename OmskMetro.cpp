#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;

int pai[MAXN];
int v[MAXN], mindp[MAXN], maxdp[MAXN], mn[MAXN], mx[MAXN];
void solve()
{
    int n; cin >> n;

    v[1] = 1;
    mindp[1] = 0;
    maxdp[1] = 1;
    mx[1] = 1;
    mn[1] = 0;

    int cur = 1;

    for(int i = 1; i <= n; i++)
    {
        char type; cin >> type;

        if(type == '+')
        {
            cur++;
            cin >> pai[cur] >> v[cur];

            maxdp[cur] = max(maxdp[pai[cur]] + v[cur], 0);
            mx[cur] = max(mx[pai[cur]],maxdp[cur]);

            mindp[cur] = min(mindp[pai[cur]] + v[cur], 0);
            mn[cur] = min(mn[pai[cur]],mindp[cur]);
        }
        else
        {
            int a,b,k; cin >> a >> b >> k;

            if(k >= mn[b] && k <= mx[b]) cout << "YEs\n";
            else cout << "NO\n";
        }
    }

    for(int i = 1; i <= n; i++)
    {
        v[i] = 0;
        pai[i] = 0;
        mn[i] = 0;
        mx[i] = 0;
        mindp[i] = 0;
        maxdp[i] = 0;
    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}
