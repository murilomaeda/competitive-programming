#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int MAXN = 5e2 + 10;

pair<int,int> anc[MAXN][MAXN];
int dp[MAXN][MAXN];
int l[MAXN], r[MAXN];
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,S; cin >> N >> S;

    for(int i = 1; i < N; i++)
    {
        cin >> l[i] >> r[i];
    }

    // vector<int,int> anc;
    for(int sum = 1; sum <= N - 1; sum++)
    {
        for(int a = 0; a <= sum; a++)
        {
            int b = sum - a;
            int cur = INF;
            pair<int,int> temp;
            for(int x = a; x <= sum - 1; x++)
            {
                // cur = min(cur,dp[x][sum - 1 - x]);

                if(cur > dp[x][sum - 1 - x])
                {
                    cur = dp[x][sum - 1 - x];
                    temp = {x,sum - 1 - x};
                }
            }


            dp[a][b] = cur + r[N - sum];
            for(int x = b; x <= sum - 1; x++)
            {
                // dp[a][b] = min(dp[a][b],dp[sum - 1 - x][x] + l[N - sum]);

                if(dp[a][b] > dp[sum - 1 - x][x] + l[N - sum])
                {
                    dp[a][b] = dp[sum - 1 - x][x] + l[N - sum];
                    temp = {sum - 1 - x, x};
                }
            }
            anc[a][b] = temp;
        }
    }

    set<int> sobra;
    for(int i = 1; i <= N; i++)
    {
        sobra.insert(i);
    }

    vector<int> resp; resp.push_back(S); sobra.erase(S);

    // cerr << anc[S-1][N - S].first << " " << anc[S - 1][N - S].second << "||\n";

    int cur = S;
    int a = S - 1;
    int b = N - S;
    while(resp.size() < N)
    {

        int na = anc[a][b].first;
        int nb = anc[a][b].second;

        vector<int> temp;
        while(temp.size() < na)
        {
            temp.push_back(*sobra.begin());
            sobra.erase(sobra.begin());
        }
        int nxt = *sobra.begin();

        for(int x : temp) sobra.insert(x);
        sobra.erase(nxt);

        resp.push_back(nxt);

        cur = nxt;
        a = na;
        b = nb;
    }

    cout << dp[S - 1][N - S] << "\n";

    // for(int i = 1; i <= N; i++) cout << i << " ";
    for(int cur : resp) cout << cur << " ";
    cout << "\n";
}
