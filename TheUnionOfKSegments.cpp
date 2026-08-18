#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;

//0 - begin
//1 - end
multiset<pair<int,int>> aux;
vector<pair<int,int>> resp;
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,K; cin >> N >> K;

    for(int i = 1; i <= N; i++)
    {
        int a,b; cin >> a >> b;
        aux.insert({a,1});
        aux.insert({b + 1,-1});

    }

    int last = INF;
    int cont = 0;
    int edge = 0;
    while(!aux.empty())
    {
        int cur = aux.begin() -> first;

        while(!aux.empty() && (*aux.begin()).first == cur && (*aux.begin()).second == -1)
        {
            edge = aux.begin() -> first;
            pair<int,int> at = *aux.begin();
            aux.erase(aux.begin());
            cont += at.second;
        }

        if(cont < K)
        {
            if(last != INF)
            {
                resp.push_back({last,cur - 1});
                last = INF;
            }
        }

        while(!aux.empty() && (*aux.begin()).first == cur && (*aux.begin()).second == 1)
        {
            edge = aux.begin() -> first;
            pair<int,int> at = *aux.begin();
            aux.erase(aux.begin());
            cont += at.second;
        }

        if(cont >= K)
        {
            if(last == INF)
                last = cur;
        }
    }

    if(last != INF)
    {
        resp.push_back({last,edge});
    }

    // if(resp.size() != 0 && resp[0].second == 9822)
        // cout << last << " " << edge  << " " << cont << "||\n";

    cout << resp.size() << "\n";

    for(auto [u,v] : resp)
        cout << u << " " << v << "\n";
}
