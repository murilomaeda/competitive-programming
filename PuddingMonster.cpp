#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
const int MAXN = 3e5 + 10;

vector<int> freq(MAXN*2);
vector<int> w(1);
int n, resp = 0;

void func(const vector<int> &lft, const vector<int> &rgt)
{
    vector<int> mnpref(rgt.size()), mxpref(rgt.size());

    int menor = INF,maior = 0;
    for(int i = 0; i < rgt.size(); i++)
    {
        menor = min(menor, rgt[i]);
        maior = max(maior,rgt[i]);

        mnpref[i] = menor;
        mxpref[i] = maior;
    }

    int idmx = -1, idmn = -1;
    menor = INF, maior = 0;
    // cerr << ini << " " << fim << "||\n";
    for(int l = 0; l < lft.size(); l++)
    {
        menor = min(menor, lft[l]);
        maior = max(maior, lft[l]);

        while(idmx + 1 < rgt.size() && rgt[idmx + 1] < maior)
        {
            idmx++;
            freq[idmx - mxpref[idmx] + MAXN]--;
        }

        while(idmn + 1 < rgt.size() && rgt[idmn + 1] > menor)
        {
            idmn++;
            freq[idmn - mxpref[idmn] + MAXN]++;
        }

        int r = maior - menor - l - 1;
        if(r <= min(idmx,idmn) && r >= 0) resp++;
        resp += max(0LL,freq[-l - menor - 1 + MAXN]);

    }


    for(int i = 0; i < rgt.size(); i++)
        freq[i - mxpref[i] + MAXN] = 0;
}

void dc(int ini, int fim)
{
    if(ini == fim)
        return;

    int m = (ini + fim) >> 1;

    vector<int> lft(m - ini + 1), rgt(fim - m);
    for (int i = ini; i <= m; i++) lft[i-ini] = w[i];
    for (int i = m+1; i <= fim; i++) rgt[i-(m+1)] = w[i];

    reverse(lft.begin(), lft.end());
    func(lft, rgt);
    // cerr << ini << " " << fim << " " << resp << "||\n";
    func(rgt, lft);
    // cerr << ini << " " << fim << " " << resp << "||\n";

    dc(ini,m);
    dc(m+1,fim);
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n;
    vector<int> v(n + 1);

    for(int i = 1; i <= n; i++)
    {
        int id; cin >> id;
        cin >> v[id];
    }

    w = v;

    dc(1,n);

    cout << resp + n << "\n";
}
