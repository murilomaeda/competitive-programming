#include <bits/stdc++.h>
using namespace std;
char matriz1[510][510];
char matriz2[510][510];
int dI[4]={1,-1,0,0};
int dJ[4]={0,0,1,-1};
int distancia100[510][510];
int distancia1nm[510][510]; 
int distancia200[510][510]; 
int distancia2nm[510][510];
int n,m;
bool visitados2[510][510];
bool final[510][510];
bool encontrei;
void BFS(int x,int y,char matriz[510][510],int distancia[510][510])
{
    bool visitados[510][510]={false};
    distancia[x][y]=0;
    visitados[x][y]=true;
    queue<pair<int,int>>fila;
    fila.push({x,y});
    while(!fila.empty())
    {
        pair<int,int> origem=fila.front();
        fila.pop();
        for(int i=0;i<4;i++)
        {
            pair<int,int>proximo;
            proximo.first=origem.first+dI[i];
            proximo.second=origem.second+dJ[i];
            if(proximo.first>=n||proximo.first<0||proximo.second>=m||proximo.second<0)continue;
            else
            {
                if(matriz[proximo.first][proximo.second]=='#')
                {
                    continue;
                }
                if(visitados[proximo.first][proximo.second])continue;
                distancia[proximo.first][proximo.second]=distancia[origem.first][origem.second]+1;
                visitados[proximo.first][proximo.second]=true;
                fila.push(proximo);
            }
        }
    }
}
void DFS(int x,int y)
{
    for(int i=0;i<4;i++)
    {
        int X=x+dI[i];
        int Y=y+dJ[i];
        if(X>=n||X<0||Y>=m||Y<0)continue;
        if(final[X][Y])
        {
            if(X==n-1&&Y==m-1)
            {
                encontrei=true;
            }
            if(visitados2[X][Y])continue;
            else
            {
                visitados2[X][Y]=true;
                DFS(X,Y);
            }
        }
    }
}
int main()
{

    cin>>n>>m;
    encontrei=false;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            cin>>matriz1[i][j];
        }
    }
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            cin>>matriz2[i][j];
        }
    }
    for(int i=0;i<510;i++)
    {
        for(int j=0;j<510;j++)
        {
            distancia100[i][j]=-1;
            distancia200[i][j]=-1;
            distancia1nm[i][j]=-1;
            distancia2nm[i][j]=-1;
            final[i][j]=false;
            visitados2[i][j]=false;

        }
    }
    if(n==1 &&m==1)
    {
        cout<<"YES"<<endl;
        return 0;
    }
    visitados2[0][0]=true;
    BFS(0,0,matriz1,distancia100);
    BFS(n-1,m-1,matriz1,distancia1nm);
    BFS(0,0,matriz2,distancia200);
    BFS(n-1,m-1,matriz2,distancia2nm);
    if(distancia100[n-1][m-1]!=distancia200[n-1][m-1])
    {
        cout<<"NO"<<endl;
        return 0;
    }
    int D=distancia100[n-1][m-1];
    if(D==-1)
    {
        cout<<"NO"<<endl;
        return 0;
    }
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            if(distancia100[i][j]==-1||distancia200[i][j]==-1||distancia1nm[i][j]==-1||distancia2nm[i][j]==-1)continue;
            if(distancia100[i][j]+distancia1nm[i][j]==D&&distancia200[i][j]+distancia2nm[i][j]==D)
            {
                final[i][j]=true;
            }
        }
    }
    DFS(0,0);
    if(encontrei)cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
}