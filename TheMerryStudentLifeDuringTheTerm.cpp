#include <bits/stdc++.h>
#define int long long
using namespace std;
typedef long long ll;
bool compara(pair<pair<ll,ll>,int>x,pair<pair<ll,ll>,int >y)
{
    return x.first.first*y.first.second<x.first.second*y.first.first;
}
long long soma[1000];
long long COST[1000];
vector<pair<pair<ll,ll>,int>>Labs[510];
pair<pair<ll,ll>,int> aula[510];
int32_t main()
{
    freopen("student.in", "r", stdin);
    freopen("student.out", "w", stdout);
    int N;cin>>N;
    for(int i=1;i<=N;i++)
    {
        int K;
        cin>>K;
        Labs[i].resize(K);
    }
    int contador=0;
    for(int i=1;i<=N;i++)
    {
        for(int j=0;j<Labs[i].size();j++)
        {
            contador++;
            long long a;cin>>a;
            Labs[i][j].first.first=a;
            Labs[i][j].second=contador;
        }
    }
    for(int i=1;i<=N;i++)
    {
        for(int j=0;j<Labs[i].size();j++)
        {
            long long a;cin>>a;
            Labs[i][j].first.second=a;
        }
    }
    for(int i=1;i<=N;i++)
    {
        sort(Labs[i].begin(),Labs[i].end(),compara);
    }
    
    for(int i=1;i<=N;i++)
    {
        long long cost=0;ll time=0;
        for(int j=0;j<Labs[i].size();j++)
        {
            time+=Labs[i][j].first.first;
            cost+=Labs[i][j].first.second;
            COST[i]+=Labs[i][j].first.second*time;
        }
        aula[i].first.first=time;
        aula[i].first.second=cost;
        aula[i].second=i;
    }
    sort(aula+1,aula+N+1,compara);
    for(int i=1;i<=N;i++)
    {
        for(int j=0;j<Labs[aula[i].second].size();j++)
        {
            soma[i]+=Labs[aula[i].second][j].first.second;
        }
    }
    vector<int>resp;
    long long aux_tempo=0;
    long long custo=0;
    for(int i=1;i<=N;i++)
    {
        custo+=aux_tempo*soma[i];
        custo+=COST[aula[i].second];
        aux_tempo+=aula[i].first.first;

    }
    cout<<custo<<"\n";
    for(int i=1;i<=N;i++)
    {
        int aux=aula[i].second;
        for(int j=0;j<Labs[aux].size();j++)
        {
            if(i==N&&j==Labs[aux].size()-1)cout<<Labs[aux][j].second;
            else cout<<Labs[aux][j].second<<" ";
        }
    }
    cout<<"\n";
}