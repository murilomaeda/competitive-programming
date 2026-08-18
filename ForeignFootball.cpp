#include<bits/stdc++.h>
#define int long long
typedef long long ll;
using namespace std;
#pragma GCC optimize("Ofast")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
const int MAXN = 510;
const int zoing = 1e9 + 7;



mt19937 rng((int) chrono::steady_clock::now().time_since_epoch().count());
 
int uniform(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}
 
template<int MOD> struct str_hash {
    static int P;
    vector<ll> h, p;
    str_hash(string s = " ") : h(s.size()), p(s.size()) {
        p[0] = 1, h[0] = s[0];
        for (int i = 1; i < s.size(); i++)
            p[i] = p[i - 1]*P%MOD, h[i] = (h[i - 1]*P + s[i])%MOD;
    }
    ll operator()(int l, int r) { // retorna hash s[l...r]
        ll hash = h[r] - (l ? h[l - 1]*p[r - l + 1]%MOD : 0);
        return hash < 0 ? hash + MOD : hash;
    }
};
template<int MOD> int str_hash<MOD>::P = uniform(256, MOD - 1); // l > |sigma|

str_hash<zoing> comb[MAXN][MAXN];
string reais[MAXN][MAXN];
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    //Wtf
    int menMax = 10000100;
    int id = 1;
    for(int i = 1; i <= N; i++)
    {
        int loc = 0;
        for(int j = 1; j <= N; j++)
        {
            string aux; cin >> reais[i][j];
            loc = max(loc,(int)reais[i][j].size());
            comb[i][j] = str_hash<zoing>(reais[i][j]);
            // cerr << reais[]
        }
        if(loc < menMax)
        {
            id = i;
            menMax = loc;
        }
    }

    int cnt = 0;
    //vector<string> imprime(N + 1);
    vector<int> hashado(N + 1);

    vector<string> plapplap(N + 1);
    bool passou = false;
    for(int i = 1; i <= 1000000 && !passou; i++)
    {
        bool valid = true;
        int aux = id + 1;
        if(id == N) aux == id - 1;
        if(reais[id][aux].size() <= i || passou) break;

        //Checo se todos os prefixos de tamanho i na linha do i são iguais
        // imprime[id] = reais[id][aux].substr(0,i);
        hashado[id] = comb[id][aux](0LL,i - 1);
        for(int j = 1; j <= N && valid; j++)
        {
            if(j == id) continue;
            if(reais[id][j].size() <= i)
            {
                valid = false;
                passou = true;
                break;
            }
            else
            {
                if(comb[id][j](0LL,i - 1) != hashado[id])
                {                
                    valid = false;
                    passou = true;
                    break;
                }

                // imprime[j] = reais[id][j].substr(i,reais[id][j].size() - i);
                hashado[j] = comb[id][j](i,reais[id][j].size() - 1);
            }

            // cerr << imprime[j] << "||\n";
            
        }
        // cerr << "chegou\n";
        if(!valid) continue;
        // cerr << i << " <------\n";
        
        //Checo se a linha j tá certa
        for(int j = 1; j <= N && valid; j++)
        {
            if(j == id) continue;
            if((int)reais[j][id].size() <= i)
            {
                passou = true;
                break;
            }
            for(int k = 1; k <= N && valid; k++)
            {
                // cerr << j << " " << k << "||\n";
                if(k == j) continue;
                // cerr <<  k << " " << j << "||\n";
                if((int)reais[j][k].size() < ((int)reais[id][j].size() - i) + ((int)reais[id][k].size() - i))
                {
                    valid = false;
                    break;
                }
               

                if(comb[j][k](0LL,reais[id][j].size() - i - 1) != hashado[j])
                {
                    valid = false;
                    break;
                }
//  cerr << j << " " << k << "||\n";
                if(comb[j][k]((int)(reais[id][j].size() - i),reais[j][k].size() - 1) != hashado[k])
                {
                    valid = false;
                    break;
                }
                //  cerr << j << " " << k << "||\n";
                
            }
        }

        if(valid && cnt == 0)
        {
            cnt++;
            plapplap[id] = reais[id][aux].substr(0,i);
            for(int j = 1; j <= N; j++)
            {
                if(j == id) continue;
                plapplap[j] = reais[id][j].substr(i,reais[id][j].size() - i);
            }
        }
        else if(valid)
        {
            cnt++;
        }

        // cerr << i << " " << reais[id][aux].size() << "||\n";
        if(cnt >= 2)
            break;
    }

    if(cnt == 0)
    {
        cout << "NONE\n";
    }
    else if(cnt == 1)
    {
        cout << "UNIQUE\n";
        for(int i = 1; i <= N; i++)
            cout << plapplap[i] << "\n";
    }
    else
    {
        cout << "MANY\n";

    }
}