#include<bits/stdc++.h>
using namespace std;

struct evento
{
    int pos, t, id;

    evento(int pos = 0, int t = 0, int id = 0) : pos(pos), t(t), id(id) {}


    bool operator<(evento outro)
    {
        if(pos == outro.pos) return t > outro.t;
        return pos < outro.pos;
    }
};

int getMin(vector<evento> &ev)
{
    int cnt = 0;
    set<int> active;
    for(evento cur : ev)
    {
        if(cur.t == 0)
            active.insert(cur.id);
        else
        {
            if(active.find(cur.id) == active.end()) continue;
            while(!active.empty())
                active.erase(active.begin());
            cnt++;
        }
    }
    return cnt;
}

void solve()
{
    int M,N; cin >> M >> N;

    vector<evento> ev;
    for(int i = 1; i <= N; i++)
    {
        int a,b; cin >> a >> b;

        ev.emplace_back(a,0,i);
        ev.emplace_back(b,1,i);
    }

    sort(ev.begin(),ev.end());

    int inspections = getMin(ev);



    cout << inspections << " " << 0 << "\n";
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
