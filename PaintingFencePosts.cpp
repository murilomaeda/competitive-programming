#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;

int marc[MAXN];
pair<int,int> ponto[MAXN];
map<pair<int,int>,int> getId;
map<int,set<int>> row;
map<int,set<int>> col;
vector<int> order;
vector<int> grafo[MAXN];
int dist[MAXN];
int dSum[MAXN];

struct node
{
    int lz, sum;
    node(int lz = 0, int sum = 0) : lz(lz), sum(sum) {}

    node operator+(node outro)
    {
        node resp;
        resp.lz = 0;
        resp.sum = outro.sum + sum;
        return resp;
    }
};

node seg[MAXN*4];

void dfs(int v)
{
    // cerr << v << "||\n";
    marc[v] = 2;
    order.push_back(v);

    for(int viz : grafo[v])
    {
        if(marc[viz] == 2) continue;

        dfs(viz);
    }
}

int getDist(int id1, int id2)
{
    pair<int,int> p1 = ponto[order[id1]];
    pair<int,int> p2 = ponto[order[id2]];

    return abs(p1.first - p2.first) + abs(p1.second - p2.second);
}

void refresh(int pos, int ini, int fim)
{
    if(seg[pos].lz == 0) return;

    int val = seg[pos].lz;
    seg[pos].lz = 0;

    seg[pos].sum += val*(fim - ini + 1);

    int e = pos*2 ,d = pos*2 + 1;

    if(ini == fim) return;

    seg[e].lz += val;
    seg[d].lz += val;
}

void update(int pos, int ini, int fim, int p, int q, int val)
{
    refresh(pos,ini,fim);

    if(p > fim || q < ini) return;

    if(p <= ini && fim <= q)
    {
        seg[pos].lz += val;

        refresh(pos,ini,fim);

        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,p,q,val);
    update(d,m+1,fim,p,q,val);

    seg[pos] = seg[e] + seg[d];
}

int query(int pos, int ini, int fim, int id, int val)
{
    refresh(pos,ini,fim);

    if(id > fim || id < ini) return 0;

    if(ini == fim) return seg[pos].sum;

    int m = (ini + fim)/2;
    int e = pos*2 ,d = pos*2 + 1;

    return query(e,ini,m,id,val) + query(d,m+1,fim,id,val);
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,P; cin >> N >> P;

    int cur;
    int mxSum = 0;
    for(int i = 1; i <= P; i++)
    {
        int x,y; cin >> x >> y;

        getId[{x,y}] = i;
        ponto[i] = {x,y};
        col[x].insert(y);
        row[y].insert(x);

        if(x + y > mxSum)
        {
            mxSum = x + y;
            cur = i;
        }
    }

    queue<pair<int,int>> proc;
    proc.push({cur,1});
    vector<int> aux;
    while(!proc.empty())
    {
        int cur = proc.front().first;
        int dir = proc.front().second;

        proc.pop();
        // cerr << cur << "||\n";

        int x = ponto[cur].first;
        int y = ponto[cur].second;

        aux.push_back(cur);
        if(dir == 1)
        {
            int next = getId[{*row[y].upper_bound(x),y}];
            int last = getId[{*(--row[y].lower_bound(x)),y}];
            // cerr << row[y][0] << "||\n";

            if(*(--row[y].end()) != x && !marc[next])
            {
                marc[next] = 1;
                proc.push({next,dir*(-1)});

                grafo[cur].push_back(next);
                grafo[next].push_back(cur);
            }

            if(*(row[y].begin()) != x && !marc[last])
            {
                marc[last] = 1;
                proc.push({last,dir*(-1)});

                grafo[cur].push_back(last);
                grafo[last].push_back(cur);
            }
        }
        else
        {

            int next = getId[{x,*col[x].upper_bound(y)}];
            int last = getId[{x,*(--col[x].lower_bound(y))}];

            if(*(--col[x].end()) != y && !marc[next])
            {
                marc[next] = 1;
                proc.push({next,dir*(-1)});

                grafo[cur].push_back(next);
                grafo[next].push_back(cur);
            }

            if(*(col[x].begin()) != y && !marc[last])
            {
                marc[last] = 1;
                proc.push({last,dir*(-1)});

                grafo[cur].push_back(last);
                grafo[last].push_back(cur);
            }
        }
    }

    int ini = 1;
    for(int i = 1; i <= P; i++)
    {
        if(grafo[i].size() == 1)
            ini = i;

    }

    dfs(ini);

    for(int i = 0; i < order.size(); i++)
    {
        dist[i] = getDist(i,i + 1);
    }

    dist[order.size()] = getDist(order.size() - 1,0);

    for(int i = 0; i <= order.size(); i++)
    {
        int ant;
        if(i == 0) ant = 0;
        else ant = i - 1;
        dSum[i] = dSum[ant] + dist[i];
    }

    for(int i = 1; i <= N; i++)
    {

    }

}
