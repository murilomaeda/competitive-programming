#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 3e5 + 10;

int v[MAXN];
multiset<pair<int,int>> farmers;
vector<int> remap[MAXN*3];
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,K; cin >> N >> K;

    for(int i = 1; i <= N; i++)
        cin >> v[i];

    for(int i = 1; i <= K; i++)
        farmers.insert({v[i],i});

    int curId = K;
    for(int i = K + 1; i <= N; i++)
    {
        // cerr << i << "||\n";
        pair<int,int> cur = *farmers.begin();

        curId++;
        while(!farmers.empty() && farmers.begin() -> first == cur.first && i + remap[curId].size() - 1 <= N)
        {
            pair<int,int> at = *farmers.begin();
            // cerr << at.second << "||\n";
            farmers.erase(farmers.begin());
            remap[curId].push_back(at.second);
        }


        // cerr << "\n";

        for(int j = 0; j < remap[curId].size() && i + j <= N; j++)
        {
            farmers.insert({cur.first + v[i + j],curId});

        }
        // cerr << farmers.size() << "||\n";
        i += remap[curId].size() - 1;
    }

    int menor = farmers.begin()->first;
    cout << menor << "\n";
    // cerr << farmers.begin()->second << "||\n";
    set<int> marc;

    while(!farmers.empty() && farmers.begin() -> first == menor)
    {
        marc.insert(farmers.begin()->second);
        farmers.erase(farmers.begin());
    }

    while(*(--marc.end()) > K)
    {
        int cur = *(--marc.end());
        marc.erase((--marc.end()));

        for(int aux : remap[cur])
        {
            marc.insert(aux);
            // cerr << aux << "||\n";
        }
        // cerr << "\n";
    }

    string resp;

    for(int i = 0; i < K; i++)
    {
        resp += '0';
    }
    // cerr << "aq" << "||\n";

    while(!marc.empty())
    {
        int cur = *marc.begin();
        marc.erase(marc.begin());
        // cerr << cur << "||\n";
        resp[cur - 1] = '1';
    }
    cout << resp;




}
