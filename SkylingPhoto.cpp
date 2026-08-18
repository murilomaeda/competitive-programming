#include<bits/stdc++.h>
#define int long long
using namespace std;
#define INF 0x3f3f3f3f
const int MAXN = 3e5 + 10;

int height[MAXN],beauty[MAXN];

//dp[i] = max beauty considerando [1,i];
// para cada i : voltar até o primeiro j à esquerda que é menor que height[i]
// considerar o intervalo de i até k como o intervalo que é a foto a qual pertence o i
int dp[MAXN], seg[MAXN*4];

void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos] = -INF;
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2 ,d = pos*2 + 1;

    build(e,ini,m);
    build(d,m+1,fim);

    seg[pos] = max(seg[e],seg[d]);
}

void update(int pos, int ini, int fim, int id, int val)
{
    if(id < ini || id > fim) return;
    if(ini == fim) {seg[pos] = val; return;}

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,id,val);
    update(d,m+1,fim,id,val);

    seg[pos] = max(seg[e],seg[d]);
}

int query(int pos, int ini, int fim, int p, int q)
{
    if(p > q) return 0;
    if(p > fim || q < ini) return -INF;

    if(p <= ini && fim <= q) return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return max(query(e,ini,m,p,q), query(d,m+1,fim,p,q));
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 1; i <= n; i++) cin >> height[i];

    for(int i = 1; i <= n; i++)
    {
        cin >> beauty[i];
        // psum[i] = psum[i-1] + beauty[i];
    }

    build(1,1,n);

    stack<int> pilha;
    dp[1] = beauty[1];
    pilha.push(1);
    update(1,1,n,1,dp[1]);
    // cerr << dp[1] << "||\n";
    for(int i = 2; i <= n; i++)
    {
        if(!(pilha.empty()) && !(height[i] > height[pilha.top()]))
        {
            // cerr << pilha.size();
            while(!pilha.empty() && height[i] < height[pilha.top()]) pilha.pop();
        }

        int ant;
        if(pilha.empty()) ant = 0;
        else ant = pilha.top();

        // cerr << height[ant] << "||\n"


        dp[i] = dp[ant];
        if(ant == 0) {dp[i] = beauty[i]; ant = 1;}
        dp[i] = max(dp[i],beauty[i] + query(1,1,n, ant, i-1));

        // cerr << " " << dp[i] << "\n";
        // cerr << beauty[ant] + dp[ant-1] << " " << beauty[i] + query(1,1,n,ant,i-1) << "||";
        update(1,1,n,i,dp[i]);

        pilha.push(i);
    }

    cout << dp[n];
}
