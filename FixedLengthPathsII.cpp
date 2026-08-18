#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;

vector<int> grafo[MAXN];

int resp = 0;
void merge(vector<int> &u, vector<int>&v)
{
    if(u.size() < v.size()) swap(u,v);

    
}

vector<int> dfs(int v, int p)
{
    vector<int> at;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);


}
