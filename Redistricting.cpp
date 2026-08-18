#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 3e5 + 10;

int dp[MAXN], psum[MAXN];
char v[MAXN];

vector<int> marc[MAXN];

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    freopen("redistricting.in", "r", stdin);
    freopen("redistricting.out", "w", stdout);

    int N,K; cin >> N >> K;

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        dp[i] = INF;
        psum[i] = psum[i-1] + (v[i] == 'G');
    }

    dp[0] = 0;
    set<pair<int,int>> menores; menores.insert({dp[0],0});
    marc[0].push_back(0);
    for(int i = 1; i <= N; i++)
    {
        pair<int,int> cur = *menores.begin();
        if(i - (cur.second + 1) + 1 > K)
            menores.erase(menores.begin());
        cur = *menores.begin();
        bool dah = false;
        int id = lower_bound(marc[cur.first].begin(),marc[cur.first].end(),(i - K)) - marc[cur.first].begin();

        for(int j = id; j < marc[cur.first].size() && marc[cur.first][j] < i; j++)
        {
            int at = marc[cur.first][j];

            int nG = psum[i] - psum[at];
            int nH = i - (at + 1) + 1 - nG;

            if(nH > nG) dah = true;
        }



        dp[i] = cur.first + (!dah);
        // cerr << dp[i] << " " << cur.first << " " << cur.second << " " << dah << "||\n";
        menores.insert({dp[i],i});
        marc[dp[i]].push_back(i);
    }

    cout << dp[N] << "\n";


}
