#include <bits/stdc++.h>
using namespace std;
 
const int N = 1e5+10;
vector<int> g[N];
bool vis[N];
bool ok = true;
 
int dfs(int v){
    vis[v] = 1;
 
    int total = 1;
    int certo = -1;
 
    for(auto u : g[v]){
        if(!vis[u]){
            int tam = 0;
            tam+=dfs(u);
 
            if(certo == -1) certo = tam;
            else if(tam != certo) ok = false;
 
            total += tam;
        }
    }
 
    return total;
}
 
int main(){
 
    int n;
    cin >> n;
 
    for(int i=0; i<n; i++){
        int u, v;
        cin >> v >> u;
 
        // g[v].push_back(u);
        g[u].push_back(v);
    }
 
    dfs(0);
 
    if(ok) cout << "bem\n";
    else cout << "mal\n";
 
    return 0;
}