#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;
stack<tuple<int,int,int>> op;
stack<int> rolls;
int pai[MAXN],sz[MAXN];
int tmp = 0;
int num = 0;

void build(int v)
{
    sz[v] = 1;
    pai[v] = v;
    num++;
}

int find(int v) {return pai[v] == v ? v : find(pai[v]);}

void un(int a, int b)
{
    a = find(a);
    b = find(b);

    if(a == b) {op.emplace(0,0,tmp++); return;}
    if(sz[a] < sz[b]) swap(a,b);

    pai[b] = a;
    sz[a] += sz[b];
    num--;
    op.emplace(b,a,tmp++);
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n, m; cin >> n >> m;
    for(int i = 1; i <= n; i++) build(i);

    while(m--)
    {
        string q; cin >> q;
        if(q == "persist") {rolls.push(tmp++);}
        else if(q == "union")
        {
            int a,b; cin >> a >> b;
            un(a,b);
            cout << num << "\n";
        }
        else if(q == "rollback")
        {
            if(rolls.empty()) {cout << num << "\n"; continue;}
            int aux = rolls.top();
            rolls.pop();

            while(!op.empty())
            {
                auto [f,p,curt] = op.top();
                if(curt <= aux) break;
                op.pop();
                if(f == 0 && p == 0) continue;
                pai[f] = f;
                sz[p] -= sz[f];
                num++;
            }

            // cerr << "bazinga";
            cout << num << "\n";
        }

    }
}
