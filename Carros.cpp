#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 1e6 + 10;

int E1[MAXN],E2[MAXN];

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,M; cin >> N >> M;

    for(int i = 1; i <= N; i++)
        cin >> E1[i];

    for(int i = 1; i <= M; i++)
        cin >> E2[i];

    vector<int> ajustado(M + 1);

    //pré calculo o vetor ajustado
    for(int i = 1; i <= M; i++)
        ajustado[i] = E2[i] - 2*(M - i);

    int resp = INF;
    for(int i = 1; i <= N; i++)
    {
        int atualE1 = E1[i] + 2*(i - 1);

        //faço a busca binária no vetor ajustado
        int id = upper_bound(ajustado.begin(),ajustado.end(),atualE1) - ajustado.begin();
        id--;

        //comparo com a resposta atual
        resp = min(resp,(i - 1) + (M - id));
    }
    //considero a possibilidade de só tirar tudo de E1 ou tirar tudo de E2
    resp = min(resp,min(N,M));
    cout << resp;
}
