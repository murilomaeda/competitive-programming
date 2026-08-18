#include <bits/stdc++.h>
using namespace std;
char tabuleiro[1001][1001];
int Ax,Ay,Bx,By;
int dI[4]={0,0,1,-1};
int dJ[4]={1,-1,0,0};
int n,m;
string reversa;
char caminho[1001][1001];
bool ja_passei[1001][1001];
char funcao(int k)
{
    if(k==0)return 'R';
    if(k==1)return 'L';
    if(k==2)return 'D';
    if(k==3)return 'U';
}
int main()
{
    bool encontrei=false;
    cin>>n>>m;
    queue<pair<int,int>>fila;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            ja_passei[i][j]=false;
        }
    }

    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            cin>>tabuleiro[i][j];
            if(tabuleiro[i][j]=='A')
            {
                Ax=i;Ay=j;
            }
            if(tabuleiro[i][j]=='B')
            {
                Bx=i;By=j;
            }
        }
    }
    ja_passei[Ax][Ay]=true;
    fila.push({Ax,Ay});
    while(!fila.empty()&&!encontrei)
    {
        for(int k=0;k<4;k++)
        {
            if((fila.front()).first+dI[k]>=n||(fila.front()).first+dI[k]<0||(fila.front()).second+dJ[k]>=m||(fila.front()).second+dJ[k]<0)continue;
            if(ja_passei[(fila.front()).first+dI[k]][(fila.front()).second+dJ[k]])continue;
            
            if(tabuleiro[(fila.front()).first+dI[k]][(fila.front()).second+dJ[k]]=='.' )
            {
                ja_passei[(fila.front()).first+dI[k]][(fila.front()).second+dJ[k]]=true;
                fila.push({(fila.front()).first+dI[k],(fila.front()).second+dJ[k]});
                caminho[(fila.front()).first+dI[k]][(fila.front()).second+dJ[k]]=funcao(k);
            }
            else if(tabuleiro[(fila.front()).first+dI[k]][(fila.front()).second+dJ[k]]=='B')
            {
                encontrei=true;
                caminho[(fila.front()).first+dI[k]][(fila.front()).second+dJ[k]]=funcao(k);
                break;
            }
            
        }
        fila.pop();
    }
    int copiax=Bx;
    int copiay=By;
    if(encontrei)
    {
        while(copiax!=Ax || copiay!=Ay)
        {
            if(caminho[copiax][copiay]=='L')
            {
                copiay++;
                reversa+='L';
            }
            else if(caminho[copiax][copiay]=='R')
            {
                copiay--;
                reversa+='R';
            }
            else if(caminho[copiax][copiay]=='U')
            {
                copiax++;
                reversa+='U';
            }
            else if(caminho[copiax][copiay]=='D')
            {
                copiax--;
                reversa+='D';
            }
   
        }
        cout<<"YES"<<endl;
        cout<<reversa.size()<<endl;
        for(int i=(int)reversa.size()-1;i>=0;i--)
        {
            cout<<reversa[i];
        }
        cout<<endl;   
    }
    else cout<<"NO"<<endl;

}