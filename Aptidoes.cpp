#include<bits/stdc++.h>
#define int long long
#define ff first
#define ss second
using namespace std;
const int MAXN = 1e3 + 10;
const int MAXM = 1e2 + 10;
vector<pair<int,pair<int,int>>> baldes[MAXM];
pair<int,int> maio[MAXM];
pair<int,int> jogador[MAXN];
int dp[MAXM][MAXN][2];
int n,m;

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n >> m;

    for(int i = 1; i <= n; i++)
    {
        int t,p,k; cin >> t >> p >> k;
        jogador[i] = {t,p};

        while(k--)
        {
            int b; cin >> b;
            baldes[b].push_back({i,{t,p}});
        }
    }

    int q; cin >> q;
    int T,P; cin >> T >> P;

    for(int i = 1; i <= m; i++)
    {
        for(int j = 0; j < baldes[i].size(); j++)
        {
            baldes[i][j].ss.ff *= T;
            baldes[i][j].ss.ss *= P;
        }
        maio[i].ff = 0;
        maio[i].ss = 0;
    }

    vector<int> marc(n+1);
    for(auto cur : baldes[1])
    {
        // cerr << cur.ff << "|\n";
        marc[cur.ff] = 1;
        dp[1][cur.ff][1] = cur.ss.ff + cur.ss.ss;
        if(dp[1][cur.ff][1] > maio[1].ff) {maio[1].ss = maio[1].ff; maio[1].ff = dp[1][cur.ff][1];}
        else if(dp[1][cur.ff][1] > maio[1].ss) {maio[1].ss = dp[1][cur.ff][1];}
    }

    for(int j = 1; j <= n; j++)
    {
        pair<int,pair<int,int>> cur;
        cur.ff = j;
        cur.ss.ff = jogador[j].ff*T;
        cur.ss.ss = jogador[j].ss*P;

        if(marc[cur.ff] == 0) {dp[1][cur.ff][0] += maio[1].ff; cerr << dp[1][cur.ff][0] << " " << dp[1][cur.ff][1] << "||\n"; continue;}

        int sum = cur.ss.ff + cur.ss.ss;
        if(maio[1].ff == sum) dp[1][cur.ff][0] += maio[1].ss;
        else dp[1][cur.ff][0] += maio[1].ff;
        cerr << dp[1][cur.ff][0] << " " << dp[1][cur.ff][1] << "||\n";
    }
    cerr << "\n";
    marc.clear();

    for(int i = 2; i <= m; i++)
    {
        for(auto cur : baldes[i])
        {
            marc[cur.ff] = 1;
            int sum = cur.ss.ff + cur.ss.ss;
            dp[i][cur.ff][1] = dp[i-1][cur.ff][0] + sum;
            if(sum > maio[i].ff) {maio[i].ss = maio[i].ff; maio[i].ff = sum;}
            else if(sum > maio[i].ss) {maio[i].ss = sum;}
        }

        for(int j = 1; j <= n; j++)
        {
            pair<int,pair<int,int>> cur;
            cur.ff = j;
            cur.ss.ff = jogador[j].ff*T;
            cur.ss.ss = jogador[j].ss*P;
            dp[i][cur.ff][0] = dp[i-1][cur.ff][0];

            if(marc[cur.ff] == 0) {dp[i][cur.ff][0] += maio[i].ff; cerr << dp[i][cur.ff][0] << " " << dp[i][cur.ff][1] << "||\n"; continue;}

            int sum = cur.ss.ff + cur.ss.ss;
            if(maio[i].ff == sum) dp[i][cur.ff][0] += maio[i].ss;
            else dp[i][cur.ff][0] += maio[i].ff;
            cerr << dp[i][cur.ff][0] << " " << dp[i][cur.ff][1] << "||\n";
        }
        cerr << "\n";
        marc.clear();
    }

    int resp = 0;
    for(int i = 1; i <= n; i++)
    {
        resp = max(resp, max(dp[m][i][1],dp[m][i][0]));
    }
    cout << resp;
}
