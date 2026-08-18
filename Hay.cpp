#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 5e5 + 10;

struct corte
{
    int d,ini,fim,b;

    corte(int a, int b, int c, int  e) : ini(a), fim(b), d(c), b(e) {}
};

stack<corte> s;
int a[MAXN], psum[MAXN];

int bsearch(int ini, int fim, int b, int tempo, int ac)
{
    int m = (ini + fim)/2;

    if(tempo*(a[ini]) + ac >= b) return ini;
    if(tempo*(a[fim]) + ac < b) return -1;

    while(ini + 1 < fim)
    {
        m = (ini + fim)/2;
        if(tempo*(a[m]) + ac >= b)
            fim = m;
        else
            ini = m;
    }

    return fim;
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,m; cin >> n >> m;

    for(int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }

    sort(a + 1, a + (n + 1));

    for(int i = 1; i <= n; i++)
    {
        psum[i] = psum[i-1] + a[i];
    }

    corte inicial = corte(1LL,n,0LL,0LL);
    s.push(inicial);

    for(int i = 1; i <= m; i++)
    {
        int d,b; cin >> d >> b;

        int resp = 0LL;
        corte cur = s.top();
        while(!s.empty() && (d - cur.d)*a[cur.ini] + cur.b >= b)
        {
            // cerr << psum[cur.fim] - psum[cur.ini - 1] << "||\n";
            s.pop();
            resp += (d - cur.d)*(psum[cur.fim] - psum[cur.ini - 1]) - (cur.fim - cur.ini + 1)*(b - cur.b);
            if(!s.empty()) cur = s.top();
        }

        int id = bsearch(cur.ini, cur.fim, b, d - cur.d, cur.b);

        // cerr << id << "||\n";

        if(!s.empty() && id != -1)
        {
            s.pop();
            resp += (d - cur.d)*(psum[cur.fim] - psum[id - 1]) - (cur.fim - cur.ini + 1)*(b - cur.b);
            corte atualizado = corte(cur.ini, id - 1, cur.d, cur.b);
            s.push(atualizado);
        }

        if(id == -1 || s.empty()) id = 1;
        corte novo = corte(id, n, d, b);
        s.push(novo);

        cout << resp << "\n";

    }
}
