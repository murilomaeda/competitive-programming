#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;

void solve()
{
    int a,b;
    pair<int,int> king, queen;

    cin >> a >> b;
    cin >> king.ff >> king.ss;
    cin >> queen.ff >> queen.ss;

    set<pair<int,int>> posk;
    set<pair<int,int>> posq;


    int dx[] = {a,-a,a,-a,b,-b,b,-b};
    int dy[] = {b,-b,-b,b,a,-a,-a,a};
    for(int i = 0; i < 8; i++)
    {
        int x = king.ff + dx[i];
        int y = king.ss + dy[i];

        posk.insert({x,y});

        x = queen.ff + dx[i];
        y = queen.ss + dy[i];

        posq.insert({x,y});
    }

    int cnt = 0;
    while(!posk.empty())
    {
        auto cur = *posk.begin();
        posk.erase(posk.begin());
        // cerr << cur.ff << " " << cur.ss << "||\n";
        for(auto comp : posq)
        {
            // cerr << comp.ff << " " << comp.ss << "||\n";
            if(cur == comp)
                cnt++;
        }

    }
    cout << cnt << "\n";
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T; cin >> T;

    while(T--)
        solve();
}
