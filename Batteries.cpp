#include<bits/stdc++.h>
using namespace std;

map<pair<int,int>,int> marc;

int query(int a, int b)
{
    if(marc[{a,b}]) return 0;
    marc[{a,b}] = marc[{b,a}] = 1;
    cout << a << " " << b << endl;
    int resp; cin >> resp;
    return resp;
}

void solve()
{
    marc.clear();
    int N; cin >> N;
    vector<vector<int>> block(N + 1);
    set<int> cur;
    for(int i = 1; i <= N; i++)
    {
        block[i].push_back(i);
        cur.insert(i);
    }
    vector<int> buffer;
    while(1)
    {

        while(cur.size() >= 2)
        {
            int a,b;
            a = *cur.begin(); cur.erase(cur.begin());
            b = *cur.begin(); cur.erase(cur.begin());

            for(int x : block[a])
            {
                for(int y : block[b])
                {
                    if(query(x,y)) return;
                }
            }

            for(int y : block[b]) block[a].push_back(y);
            buffer.push_back(a);
        }

        for(int x : buffer) cur.insert(x);
        buffer.clear();
    }
}
int main()
{
    int t; cin >> t;
    while(t--)
      solve();
}