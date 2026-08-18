#include<bits/stdc++.h>
typedef long double ld;
using namespace std;
char tabuleiro[15][15];
int resp;
int atual;
int n;

int dx[] = {1,-1,1,-1};
int dy[] = {1,1,-1,-1};
void solve(int l, int r){
    resp=max(resp,atual);
    for(int i = 0; i < 4; i++)
    {
        pair<int,int> z = {l + dx[i], r + dy[i]};
        if(z.first>=1&&z.first<=n&&z.second>=1&&z.second<=n)
        {
            int X=z.first+z.first-l;
            int Y=z.second+z.second-r;
            if(X>=1&&X<=n&&Y>=1&&Y<=n)
            {
                if(tabuleiro[z.first][z.second]=='P'&&tabuleiro[X][Y]=='.')
                {
                    atual++;
                    tabuleiro[l][r]='.';
                    tabuleiro[z.first][z.second]='.';
                    tabuleiro[X][Y]='B';
                    solve(X,Y);
                    atual--;
                    tabuleiro[l][r]='B';
                    tabuleiro[z.first][z.second]='P';
                    tabuleiro[X][Y]='.';
                }
            }
            
        }
    }

}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            cin>>tabuleiro[i][j];
        }
    }
    resp=0;
    atual=0;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++){
            if(tabuleiro[i][j]=='B')solve(i,j);
        }
    }
    cout<<resp<<"\n";

}
