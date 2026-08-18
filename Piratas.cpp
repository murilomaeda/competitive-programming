#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,K; cin >> N >> K;

    // guarda a quantidade de piratas que serão jogados para fora caso a distribuição atual dê errado
    int jogados = 0;
    //guarda quantas moedas o pirata mais velho que não foi jogado para fora ficou
    int resposta = 0;
    for(int i = 1; i <= N; i++)
    {
        //O pirata i só vai ter que dar uma moeda para cada um dos piratas dentre os (i-1)/2 com menor ganho que tiver ganho 0
        int custo = (i - 1)/2 - jogados;

        //Se não tiver moedas suficientes, é jogado pra fora
        if(custo > K)
            jogados++;
        else
        {
            //Se tiver, reseta o número de jogados e calcula com quantas moedas ele fica
            jogados = 0;
            resposta = K - custo;
        }
    }

    cout << jogados << " " << resposta;
}
