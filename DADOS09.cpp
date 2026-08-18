#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e4 + 10;
vector<int> dados[MAXN];

int resp = 0;
int sum = 0;
int n;
void test(int top, int id)
{
    if(id == n) {resp = max(resp,sum); return;}
    int idtop, idbot;

    for(int i = 0; i < 6; i++)
        if(dados[id][i] == top) idtop = i;

    if(idtop == 0) idbot = 5;
    if(idtop == 1) idbot = 3;
    if(idtop == 2) idbot = 4;
    if(idtop == 3) idbot = 1;
    if(idtop == 4) idbot = 2;
    if(idtop == 5) idbot = 0;

    int add = 0;
    for(int i = 0; i < 6; i++)
    {
        if(i == idbot || i == idtop) continue;
        add = max(add, dados[id][i]);
    }

    sum += add;
    test(dados[id][idbot], id + 1);
    sum -= add;
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n;

    for(int i = 0; i < n; i++)
    {
        for(int k = 0; k < 6; k++)
        {
            int aux; cin >> aux;

            dados[i].push_back(aux);
        }
    }

    for(int i = 1; i <= 6; i++)
        test(i,0);

    cout << resp;
}
