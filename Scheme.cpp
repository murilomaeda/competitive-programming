#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;
int pai[MAXN],inGrau[MAXN],idCiclo[MAXN],repCiclo[MAXN],paiCiclo[MAXN],marc[MAXN],ancIn[MAXN], rev[MAXN], fAnc[MAXN], ehRep[MAXN];
vector<int> folhas;
int n;


int qtdCiclo = 0, comFolha = 0, entra = 0;


void folha()
{
    for(int cur : folhas)
    {
        // cerr << fAnc[idCiclo[cur]] << "\n";
        if(fAnc[idCiclo[cur]] == 0)
        {
            fAnc[idCiclo[cur]] = cur;
            comFolha++;
            ehRep[cur] = 1;
        }
    }
}

void acheiciclo(int v)
{
    int cur = v;
    qtdCiclo++;
    repCiclo[qtdCiclo] = cur;
    bool achou = false;
    int aux;
    while(!marc[cur])
    {
        // if(ancIn[cur] > 1) {achou = true; aux = cur;}
        marc[cur] = 1;
        paiCiclo[cur] = cur;
        cur = pai[cur];
        idCiclo[cur] = qtdCiclo;
    }

    // if(achou) folha(aux);
}

void lenhadora()
{
    queue<int> q;
    vector<int> processados;

    for(int i = 1; i <= n; i++)
    {
        if(inGrau[i]) continue;

        marc[i] = 1;
        folhas.push_back(i);
        q.push(i);
    }

    while(!q.empty())
    {
        int cur = q.front();
        q.pop();

        processados.push_back(cur);
        marc[cur] = 1;

        inGrau[pai[cur]]--;
        if(!inGrau[pai[cur]]) q.push(pai[cur]);
    }

    for(int i = 1; i <= n; i++) if(!marc[i])
        acheiciclo(i);

    for(int i = processados.size() - 1; i >= 0; i--)
    {
        int cur = processados[i];
        paiCiclo[cur] = paiCiclo[pai[cur]];
        idCiclo[cur] = idCiclo[pai[cur]];
    }
}




int main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n;
    for(int i = 1; i <= n; i++)
    {
        int fi; cin >> fi;

        pai[i] = fi;
        inGrau[fi]++;
        ancIn[fi]++;
        rev[fi] = i;
    }

    lenhadora();
    folha();

    int resp = 0;
    resp += qtdCiclo;
    resp += folhas.size();
    resp -= comFolha;

    if(qtdCiclo == 1 && folhas.size() == 0) resp = 0;

    int cnt = 0;
    // int entra = 0;

    cout << resp << "\n";
    // if(resp == 370) cout << cnt << " " << entra <<  "\n";

    for(int cur : folhas)
    {
        if(ehRep[cur] != 0 && qtdCiclo > 1) continue;

        cout << paiCiclo[cur] << " " << cur << "\n";
        // cnt++;
    }

    if(qtdCiclo == 1) return 0;
    for(int i = 1; i <= qtdCiclo; i++)
    {
        int nxt = i + 1;
        if(i == qtdCiclo) nxt = 1;

        if(fAnc[nxt] == 0)
        {
            cout << repCiclo[i] << " " << repCiclo[nxt] << "\n";
        }
        else
        {
            cout << repCiclo[i] << " " << fAnc[nxt] << "\n";
        }
    }
}
