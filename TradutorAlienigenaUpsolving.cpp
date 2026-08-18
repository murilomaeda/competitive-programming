#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MOD = 1e9 + 7;
const int MAXN = 1e5 + 10;
int dp[MAXN];
string n, seq;

bool check(int ini, int fim)
{
    if(fim - ini + 1 > n.size()) return false;
    if(fim - ini + 1 < n.size()) return true;

    for(int i = 0; i < n.size(); i++)
    {
        if(seq[ini + i] < n[i]) return true;
        else if(seq[ini + i] > n[i]) return false;
    }
    return true;
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n;
    cin >> seq;

    for(int i = 0; i < seq.size(); i++)
    {
        if(i != seq.size() - 1 && seq[i+1] == '0') { continue;}
        for(int j = i; j >= 0; j--)
        {
            if(seq[j] == '0') continue;
            if(check(j,i))
            {
                // cerr << j << " " << i << "||\n";
                if(j > 0)
                    dp[i] += dp[j-1];
                else
                    dp[i]++;

                dp[i] %= MOD;
            }
            else
                break;
        }
    }

    // for(int i = 0; i < seq.size(); i++) cout << dp[i] << " ";
    // cerr << "\n";
    cout << dp[seq.size() - 1];
}
