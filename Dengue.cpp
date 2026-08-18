#include <bits/stdc++.h>
using namespace std;
 
const int N = 1e4+10;
vector<int> g[N];
bool vis[N];
int dist[N];
int ans = 0;
 
void dfs(int v){
    vis[v] = 1;
 
    for(auto u : g[v]){
        if(!vis[u]){
            dist[u] = dist[v] + 1;
            ans += dist[u];
            dfs(u);
        }
    }
}
 
int main(){
    int n, o=0;
    cin >> n;
    while(n!=0){
        o++;
 
        for(int i=0; i<n-1; i++){
            int v, u;
            cin >> v >> u;
 
            g[v].push_back(u);
            g[u].push_back(v);
        }        
 
        int resp = 1e9;
        int vert = 1;
 
        for(int i=1; i<=n; i++){
 
            for(int j=1; j<=n; j++){
                vis[j] = 0;
                dist[j] = 0;
            }
 
            ans = 0;
            dfs(i);
 
            int x = resp;
            resp = min(resp, ans);
 
            if(x != resp){
                vert = i;
            }
        }
 
        cout << "Teste " << o << '\n' << vert << "\n\n";
 
        for(int i=1; i<=n; i++){
            vis[i] = 0;
            dist[i] = 0;
            g[i].clear();
        }
 
        ans = 0;
        cin >> n;
    }
 
}