#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e6 + 10;

int opt[MAXN];

int calc(int N)
{
    if(opt[N] != 0) return opt[N];
    if(N <= 1) return 0;

    if(N%2 == 1)
    {
        return opt[N] = ((N - 1) + 2*calc(N/2));
    }
    else
    {
        return opt[N] = ((N - 2)/2 + (N - 1) + 2*calc((N - 2)/2));
    }
}

vector<int> build(int N)
{
    // cerr << N << "\n";
    vector<int> resp;

    if(N < 1) return resp;
    if(N == 1) return resp = {1};

    if(N%2 == 1)
    {
        vector<int> side = build(N/2);
        for(int x : side)
        {
            resp.push_back(x);
            resp.push_back(x + (N + 1)/2);
        }
        resp.push_back((N + 1)/2);
        return resp;
    }
    else
    {
        vector<int> side = build((N - 2)/2);
        for(int x : side)
        {
            resp.push_back(x);
            resp.push_back(x + N/2 + 1);
        }
        resp.push_back(N/2 + 1);
        resp.push_back(N/2);
        return resp;
    }
}

int checker(vector<int> ordem, int N, int resp)
{
    vector<int> marc(N + 1);

    int custo = 0;
    for(int i = 1; i < ordem.size(); i++)
    {
        for(int j = ordem[i] - 1; j >= 1; j--)
        {
            if(marc[j] == 0) break;
            // cerr << j << " beeeeeh\n";
            custo++;
        }

        for(int j = ordem[i] + 1; j <= N; j++)
        {
            // cerr << i << " " << ordem[i] << " " << j << " bo\n";
            if(marc[j] == 0) break;
            custo++;
        }
        marc[ordem[i]] = 1;
    }
    return custo;

    // if(custo != resp) {cout << "EXPECTED: " << resp << "\n" << "FOUND: " << custo << "\n"; return false;}
    // return true;
}

int solve(int N, int C)
{

    int qtBloco = N - C;
    int tam = C/(N - C + 1);
    int restinho = C - tam*qtBloco;


    if(C < (N - C + 1)) 
    {
        tam = 1;
        restinho = 0;
    }


    // cerr << qtBloco << " " << tam << " " << restinho << "\n";
    int resp = qtBloco*calc(tam) + calc(restinho);
    return resp;

    vector<int> v1 = build(tam), v2 = build(restinho);

    // for(int x : v2) 
    //  cerr << x << " ";
    // cerr << "||\n";

    int cnt = 0;
    int ini = 0;
    int cur = 0;
    vector<int> ordem(C + 1);
    for(int i = 1; i <= C; i++)
    {
        while(cnt < qtBloco and cur == v1.size())
        {
            cnt++;
            cur = 0;
            ini += tam + 1;
        }


        // cerr << "\n" << i << " " << ini << " pos||\n";

        if(cnt == qtBloco)
        {
            ordem[i] = v2[cur] + ini;
            cur++;
        }
        else
        {
            ordem[i] = v1[cur] + ini;    
            cur++;
        }
    }

    if(!checker(ordem, N, resp))
    {
        cout << "ERRADO: " << N << " " << C << "||\n";
        for(int i = 1; i < ordem.size(); i++) cerr << ordem[i] << " ";
        cerr << "  <---- ordem \n"; 
        return false;
    }
    return true;
}

int true_solver(int N, int C)
{
    vector<int> tot;

    for(int i = 1; i <= N; i++) tot.push_back(i);

    int resp = 1e9 + 10;
    do
    {
        vector<int> ordem = {0};
        for(int i = 1; i <= C; i++) ordem.push_back(tot[i - 1]);
        resp = min(resp,checker(ordem,N,0));
        if(N == 6 )
    }while(next_permutation(tot.begin(),tot.end()));
    return resp;
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    for(int i = 1; i <= N; i++)
    {
        for(int j = 1; j <= i; j++)
        {
            cerr << i << " " << j << "||\n";
            int a = solve(i,j), b = true_solver(i,j);
            if(solve(i,j) != true_solver(i,j))
            {
                cerr << a << " " << b << "\n";
                cerr << "WRONG\n";
                return 0;
            }
        }
    }
}