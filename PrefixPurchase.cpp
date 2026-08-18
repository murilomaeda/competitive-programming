#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define int long long
using namespace std;
 
void solve()
{
    int N; cin >> N;

    vector<int> v(N + 1);

    for(int i = 1; i <= N; i++) cin >> v[i];
    int K; cin >> K;

    stack<pair<int,int>> cand;
    vector<int> marc(N + 1);
    int mn = INF;

    for(int i = N; i >= 1; i--)
    {
        if(v[i] < mn) cand.push({v[i],i});
        mn = min(v[i],mn);
    }

    pair<int,int> ant = cand.top(); cand.pop();
    int qtd = K/ant.first;
    while(qtd != 0 and !cand.empty())
    {  
        pair<int,int> cur = cand.top(); cand.pop();
        int x = 0;
        while(qtd > 0 and K >=   (qtd - 1)*ant.first + (x + 1)*cur.first)
        {
            qtd--;
            x++;
        }

        K -= qtd*ant.first;
        marc[ant.second] = qtd;

        ant = cur;
        qtd = x;
    }
    marc[ant.second] = qtd;

    vector<int> resp(N + 1);

    int cur = 0;
    for(int i = N; i >= 1; i--)
    {
        cur += marc[i];
        resp[i] = cur;
    }

    for(int i = 1; i <= N; i++) cout << resp[i] << " ";
    cout << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
