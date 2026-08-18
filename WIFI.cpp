#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;

struct Evento
{
    int type, x, y1, y2, id;

    Evento(int a = 0, int b = 0, int c = 0, int d = 0, int e = 0) : x(a), y1(b), y2(c), type(d), id(e) {}

    bool operator< (Evento outro)
    {
        if(x == outro.x) return type > outro.type;

        return x < outro.x;
    }
};

struct Retangulo
{
    int x1, y1, x2, y2;

    Retangulo(int a, int b, int c, int d) : x1(a), y1(b), x2(c), y2(d) {}
};

set<pair<int,int>> line;
vector<Retangulo> ret;
vector<Evento> ev;
int qtdFilho[MAXN];

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 0; i < n; i++)
    {
        int x1,y1,x2,y2; cin >> x1 >> y1 >> x2 >> y2;

        ev.emplace_back(x1,y1,y2,0,i);
        ev.emplace_back(x2,y1,y2,1,i);

        ret.emplace_back(x1,y1,x2,y2);
    }

    sort(ev.begin(),ev.end());

    int pts = 0;
    for(auto cur : ev)
    {
        if(cur.type == 0)
        {
            auto aux = (line.lower_bound({cur.y1, 0}));

            if(aux != line.begin())
            {
                aux--;
                int id = aux -> second;
                int y = aux -> first;

                // cerr << y << " " << id << " " << cur.y1 << " " << cur.y2 << "||\n";

                if(cur.y2 < ret[id].y1) qtdFilho[id]++;
            }

            line.emplace(cur.y1,cur.id);
            line.emplace(cur.y2,cur.id);
        }

        if(cur.type == 1)
        {
            // cerr << "auga";
            line.erase({cur.y1,cur.id});
            line.erase({cur.y2,cur.id});
        }
    }

    int resp = 0;
    for(int i = 0; i < n; i++) if(!qtdFilho[i]) resp++;

    cout << resp;
}
