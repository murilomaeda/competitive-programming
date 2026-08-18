#include<bits/stdc++.h>
#define int long long
#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("avx2")
using namespace std;

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,Q; cin >> N >> Q;

    multiset<int> cur;

    for(int i = 1; i <= N; i++)
    {
        int x; cin >> x;
        cur.insert(x);
    }

    multiset<int> aux = cur;
    vector<int> v;

    // cerr << aux.size() << "\n";
    while(!aux.empty())
    {
        v.push_back(*aux.begin());

        aux.erase(aux.begin());
    }

    int resp = 0;
    for(int i = 0; i < N; i++)
    {
        resp += abs(v[i] - v[N/2]);
    }

    // cerr << v[N/2] << "||\n";

    cout << resp << "\n";

    for(int i = 1; i <= Q; i++)
    {
        int type; cin >> type;

        if(type == 1)
        {
            int x; cin >> x;

            cur.erase(cur.find(x));
        }
        else
        {
            int x; cin >> x;

            cur.insert(x);
        }

        aux = cur;
        v.clear();

        while(!aux.empty())
        {
            v.push_back(*aux.begin());

            aux.erase(aux.begin());
        }

        resp = 0;
        for(int i = 0; i < v.size(); i++)
        {
            resp += abs(v[i] - v[v.size()/2]);
        }

        if(cur.empty())
            resp = -1;

        cout << resp << "\n";
    }
}
