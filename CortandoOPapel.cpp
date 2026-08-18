#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 1e5 + 10;

struct Evento
{
    // 0 -> vale
    // 1 -> pico
    int type, altura;
    int edge;

    Evento(int a = 0, int b = 0, int c = 0) : type(a), altura(b), edge(c) {}

    bool operator< (Evento outro)
    {
        if(altura == outro.altura) return type < outro.type;

        return altura < outro.altura;
    }
};

vector<Evento> e;
int v[MAXN];
vector<int> v2;

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> v[i];

    for(int i = 1; i <= n; i++)
    {
        if(v[i] == v[i-1]) continue;
        v2.push_back(v[i]);
    }

    for(int i = 0; i < v2.size(); i++)
    {
        if(i == 0) {v2[i] < v2[i+1] ? e.emplace_back(0,v2[i]) : e.emplace_back(1,0,1); continue;}
        if(i == v2.size() - 1) {v2[i] < v2[i-1] ? e.emplace_back(0,v2[i],1) : e.emplace_back(1,v2[i]); continue;}


        if(v2[i] > v2[i-1] && v2[i] > v2[i+1]) e.emplace_back(1,v2[i]);
        else if(v2[i] < v2[i-1] && v2[i] < v2[i+1]) e.emplace_back(0,v2[i]);
    }

    sort(e.begin(),e.end());
    // for(auto cur : e) cerr << cur.altura << "||\n";

    int pedacos = 1;
    int maior = 0;
    int id = 0;


    int tp0 = 0, tp1 = 0;
    while(id < e.size())
    {
        auto cur = e[id];

        if(cur.type) tp1++;
        else tp0++;

        int nvale = 0;
        int nedge = 0;
        while(e[id].altura == cur.altura)
        {
            // cerr << e[id].altura << "||\n";
            if(e[id].type == 0) pedacos++;
            else {pedacos--;}

            if(e[id].edge)
            {
                // cerr << "aq";
                if(e[id].type == 0) pedacos--;
                if(e[id].type == 1) pedacos += 2;
            }
            id++;
        }
        // cerr << "\n";
        if(nvale != 0) pedacos += (nvale + 1);
        pedacos -= nedge;
        // if(pedacos == 5004) cerr << "Bonga";
        // cout << pedacos << "||\n";
        maior = max(maior,pedacos);
    }

    // cout << tp0 << " " << tp1 << "\n";
    cout << maior;
}
