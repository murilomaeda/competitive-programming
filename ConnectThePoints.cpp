#include<bits/stdc++.h>
#define INF 0x3f3f3f3f3f3f3f3f
#define int long long
using namespace std;

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    // vector<int> order = {0,1,2};
    vector<pair<int,int>> pontos;

    for(int i = 1; i <= 3; i++)
    {
        int x,y; cin >> x >> y;
        pontos.push_back({x,y});

    }
    sort(pontos.begin(),pontos.end());

    if(pontos[0].second < pontos[1].second)
    {
        if(pontos[1].second < pontos[2].second)
        {
            cout << 4 << "\n";
            cout << pontos[0].first << " " << pontos[0].second << " " << pontos[0].first << " " << pontos[1].second << "\n";
            cout << pontos[0].first << " " << pontos[1].second << " " << pontos[1].first << " " << pontos[1].second << "\n";
            cout << pontos[1].first << " " << pontos[1].second << " " << pontos[1].first << " " << pontos[2].second << "\n";
            cout << pontos[1].first << " " << pontos[2].second << " " << pontos[2].first << " " << pontos[2].second << "\n";
        }
        else if(pontos[0].second < pontos[2].second && pontos[2].second < pontos[1].second)
        {
            cout << 4 << "\n";
            cout << pontos[0].first << " " << pontos[0].second << " " << pontos[0].first << " " << pontos[2].second << "\n";
            cout << pontos[0].first << " " << pontos[2].second << " " << pontos[1].first << " " << pontos[2].second << "\n";
            cout << pontos[1].first << " " << pontos[2].second << " " << pontos[1].first << " " << pontos[1].second << "\n";
            cout << pontos[1].first << " " << pontos[2].second << " " << pontos[2].first << " " << pontos[2].second << "\n";
        }
        else
        {
            cout << 4 << "\n";
            cout << pontos[0].first << " " << pontos[0].second << " " << pontos[1].first << " " << pontos[0].second << "\n";
            cout << pontos[1].first << " " << pontos[0].second << " " << pontos[1].first << " " << pontos[1].second << "\n";
            cout << pontos[1].first << " " << pontos[0].second << " " << pontos[2].first << " " << pontos[0].second << "\n";
            cout << pontos[2].first << " " << pontos[0].second << " " << pontos[2].first << " " << pontos[2].second << "\n";
        }
    }
    else
    {
        if(pontos[1].second > pontos[2].second)
        {
            cout << 4 << "\n";
            cout << pontos[0].first << " " << pontos[0].second << " " << pontos[0].first << " " << pontos[1].second << "\n";
            cout << pontos[0].first << " " << pontos[1].second << " " << pontos[1].first << " " << pontos[1].second << "\n";
            cout << pontos[1].first << " " << pontos[1].second << " " << pontos[1].first << " " << pontos[2].second << "\n";
            cout << pontos[1].first << " " << pontos[2].second << " " << pontos[2].first << " " << pontos[2].second << "\n";
        }
        else if(pontos[0].second > pontos[2].second && pontos[2].second > pontos[1].second)
        {
            cout << 4 << "\n";
            cout << pontos[0].first << " " << pontos[0].second << " " << pontos[0].first << " " << pontos[2].second << "\n";
            cout << pontos[0].first << " " << pontos[2].second << " " << pontos[1].first << " " << pontos[2].second << "\n";
            cout << pontos[1].first << " " << pontos[2].second << " " << pontos[1].first << " " << pontos[1].second << "\n";
            cout << pontos[1].first << " " << pontos[2].second << " " << pontos[2].first << " " << pontos[2].second << "\n";
        }
        else
        {
            cout << 4 << "\n";
            cout << pontos[0].first << " " << pontos[0].second << " " << pontos[1].first << " " << pontos[0].second << "\n";
            cout << pontos[1].first << " " << pontos[0].second << " " << pontos[1].first << " " << pontos[1].second << "\n";
            cout << pontos[1].first << " " << pontos[0].second << " " << pontos[2].first << " " << pontos[0].second << "\n";
            cout << pontos[2].first << " " << pontos[0].second << " " << pontos[2].first << " " << pontos[2].second << "\n";
        }
    }
}
