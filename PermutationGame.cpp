#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve()
{
    int N,K,pb,ps; cin >> N >> K >> pb >> ps;

    vector<int> p(N + 1), v(N + 1);

    for(int i = 1; i <= N; i++) cin >> p[i];
    for(int i = 1; i <= N; i++) cin >> v[i];

    vector<int> path1;
    int cur = pb;
    do
    {
        path1.push_back(cur);
        cur = p[cur];
    } while(cur != pb);
    int resp1 = 0;
    int sum = 0;
    for(int i = 0; i < path1.size() && K >= i; i++)
    {
        resp1 = max(resp1,sum + (K - i)*v[path1[i]]);
        sum += v[path1[i]];
    }

    path1.clear();
    cur = ps;
    do
    {
        path1.push_back(cur);
        cur = p[cur];
    }while(cur != ps);
    int resp2 = 0;
    sum = 0;
    for(int i = 0; i < path1.size() && K >= i; i++)
    {
        resp2 = max(resp2,sum + (K - i)*v[path1[i]]);
        sum += v[path1[i]];

    }
    // cout << resp1 << " " << resp2 << "||\n";
    if(resp1 > resp2) cout << "Bodya\n";
    else if(resp1 < resp2) cout << "Sasha\n";
    else cout << "Draw\n";
    
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
