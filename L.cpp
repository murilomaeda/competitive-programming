#include<bits/stdc++.h>
#define int long long
using namespace std;

vector<array<int,4>> letras[4];
array<int,4> vetoriza(array<int,4> a, array<int,4> b)
{
    array<int,4> resp;
    for(int i = 0; i < 3; i++)
        resp[i] = b[i] - a[i];
    resp[3] = b[3];
    return resp;
}


int dot(array<int,4> a, array<int,4> b)
{
    int resp = 0;

    for(int i = 0; i < 3; i++)
    {
        resp += a[i]*b[i];
    }

    return resp;
}

map<array<int,4>,int> vetores[3];
map<array<int,4>,int> pesos[3];

int32_t main(){
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    int n; cin >> n;
    int cnt = 0;
    for(int i=0; i<n; ++i){
        char bla; cin >> bla;
        for(int j=0; j<n; ++j){
            for(int k=0; k<n; ++k){
                char c; cin >> c;
                int id = 0;
                if(c == 'B') id = 0;
                if(c == 'A') id = 1;
                if(c == 'P') id = 2;
                if(c == 'C') id = 3;

                letras[id].push_back({i, j, k,cnt++});
            }   
        }
    }

    for(int i = 0; i < letras[0].size(); i++)
    {
        for(int j = 0; j < letras[1].size(); j++)
        {
            vetores[0][(vetoriza(letras[0][i],letras[1][j]))]++;
        }
    }

    for(int i = 0; i < letras[1].size(); i++)
    {
        for(int j = 0; j < letras[2].size(); j++)
        {
            vetores[1][(vetoriza(letras[1][i],letras[2][j]))]++;
        }
    }

    for(int i = 0; i < letras[2].size(); i++)
    {
        for(int j = 0; j < letras[3].size(); j++)
        {
            vetores[2][(vetoriza(letras[2][i],letras[3][j]))]++;
        }
    }

    for(auto [v1,cnt1] : vetores[0])
    {
        for(auto [v2,cnt2] : vetores[1])
        {
            if(dot(v1,v2) == 0)
            {
                pesos[1][v2] += cnt1*cnt2;

                // cerr << cnt1 << " " << cnt2 << "||\n";
            }
        }
    }

    int resp = 0;
    for(auto [v1,cnt1] : pesos[1])
    {
        for(auto [v2,cnt2] : vetores[2])
        {
            if(dot(v1,v2) == 0)
            {
                resp += cnt1*cnt2;
                cerr << cnt1 << " " << cnt2 << "||\n";
            }
        }
    }

    cout << resp << "\n";
}