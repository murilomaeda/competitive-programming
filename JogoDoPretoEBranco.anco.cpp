#include<bits/stdc++.h>
#define ff first
#define ss second;
using namespace std;

int l,c,n;
pair<int,int> pontos[20];
int marc[20][20];
int dx[] = {0,0,1,-1};
int dy[] = {1,-1,0,0};
// testa se dá pra botar uma branca em (x,y);
bool teste(int x, int y)
{
    //se já tiver ocupada, nn dá
    // ocupada == (>0);
    if(marc[x][y] > 0) return false;

    for(int i = 0; i < 4; i++)
    {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if(nx > l || ny > c || nx <= 0 || ny <= 0) continue;

        // 1 == eh branca
        if(marc[nx][ny] == 1) return false;
    }

    //se nenhuma adjacente for branca, dá
    return true;
}

int resp = 0;
// id = qual ponto estamos considerando
// num = qtos brancos já tem
void calc(int id, int num)
{
    // se id >= n jah passamos por todos os pontos
    if(id >= n)
    {
        resp = max(resp,num);
        // cerr << nx << " " << ny << "||\n";
        return;
    }

    int x = pontos[id].ff;
    int y = pontos[id].ss;

    // casas que podemos tentar pintar de branco
    bool entra = false;
    for(int i = 0; i < 4; i++)
    {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if(nx > l || ny > c || nx <= 0 || ny <= 0) continue;

        // se não for casa inválida, submetemos-a ao teste
        if(teste(nx,ny))
        {
            //testamos colocar uma branca
            entra = true;
            marc[nx][ny] = 1;
            calc(id, num + 1);

            //testamos não colocar nada
            //3 = testando não ser usada
            marc[nx][ny] = 3;
            calc(id, num);
            marc[nx][ny] = 0;
        }
    }
    // se não entra(se nesse ponto já testamos tudo que era possível
    // vamos para o próximo
    if(!entra) calc(id + 1, num);
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> l >> c >> n;

    for(int i = 0; i < n; i++)
    {
        int a,b; cin >> a >> b;
        pontos[i] = {a,b};
        // 2 == eh preto
        marc[a][b] = 2;
    }

    calc(0,0);

    cout << resp;
}
