#include <bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
 
const int MAXN=2e5+10;
vector<int> adj[MAXN];
int prof[MAXN];
int pai[MAXN];
vector<int> low(MAXN,INF);
int visited[MAXN]={false};
vector<int> pontes;
 
 
void dfs(int v,int p,int profun){
 
    
    visited[v]=true;
    pai[v]=p;
    prof[v]=profun;
    
    for(int viz:adj[v]){
 
        if(viz==p) continue;
 
        if(visited[viz]){
            low[v]=min(low[v],prof[viz]);
            continue;
        }
        //cerr << v << " " << viz << "||\n";
        dfs(viz,v,profun++);
        low[v]=min(low[v],low[viz]);
    }
 
 
 
}
 
int main(){
 
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
 
    int N,M;
    cin>>N>>M;
 
    int A,B;
    for(int i=0;i<M;i++){
 
        cin>>A>>B;
        adj[A].push_back(B);
        adj[B].push_back(A);
 
    }
 
    dfs(1,1,0);
 
    for(int i=2;i<=N;i++){
 
 
        if(low[i]>prof[pai[i]]){
 
            pontes.push_back(i);
 
        }
 
    }
 
 
    cout<<pontes.size()<<'\n';
 
    for(auto x:pontes){
        cout<<x<<" "<<pai[x]<<'\n';
    }
 
 
 
}