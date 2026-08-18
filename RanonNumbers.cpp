#include<bits/stdc++.h>
using namespace std;
#define int  long long

void solve()
{
    string s; cin >> s;
    int marc[5],aux[5];
    vector<int> virado(s.length() + 1);
    vector<char> maior(s.length() + 1);
    map<char,int> m;
    m['A'] = 1;
    m['B'] = 10;
    m['C'] = 100;
    m['D'] = 1000;
    m['E'] = 10000;

    for(int i = 0; i < 5; i++) {marc[i] = 0;}

    int resp = 0;
    for(int i = s.length() - 1; i >= 0; i--)
    {
        char cur = s[i];
        int id = (int) (cur - 'A');
        marc[id]++;

        bool soma = true;
        for(int j = id + 1; j < 5; j++)
        {
            if(marc[j] > 0)
                soma = false;
        }

        if(soma) resp += m[cur];
        else {resp -= m[cur]; virado[i] = 1;}

        if(i != s.length() - 1) maior[i] = max(maior[i+1],cur);
        else maior[i] = cur;
    }

    for(int i = 0; i < 5; i++) {marc[i] = 0; aux[i] = resp;}

    for(int i = 0; i < s.length(); i++)
    {
        char cur = s[i];
        int id = (int) (cur - 'A');

        if(marc[id] == 0)
        {

            for(int j = 1; j + id < 5; j++)
            {
                int temp = resp;
                char novo = (char) (cur + j);
                // cerr << novo << "||\n";

                if(virado[i])
                {
                    if(novo >= maior[i])
                    {
                        temp += m[novo];
                        temp += m[cur];
                    }
                    else
                    {
                        temp -= m[novo];
                        temp += m[cur];
                    }
                }
                else
                {
                    temp += m[novo];
                    temp -= m[cur];
                }

                for(int k = i - 1; k >= 0; k--)
                {
                    if(s[k] >= novo) break;
                    // cerr  << "BLAONGA";
                    if(s[k] < novo && virado[k] == 0) temp -= 2*m[s[k]];
                }

                // cerr << temp << " " << novo << "||\n";

                aux[id] = max(aux[id],temp);
            }
        }

        marc[id]++;
    }

    // for(int i = 0; i < 5; i++) marc[i] = 0;
    int marc2[5];

    for(int i = 0; i < 5; i++) marc2[i] = 0;

    maior[s.length()] = 0;
    for(int i = s.length() - 1; i >= 0; i--)
    {
        char cur = s[i];
        int id = (int) (cur - 'A');

        if(marc2[id] == 0)
        {

            // cerr << resp << "\n";
            for(int j = 1; id - j >= 0; j++)
            {
                int temp = resp;
                char novo = (char) (cur - j);
                // cerr << novo << "\n";

                if(virado[i])
                {
                    temp -= m[novo];
                    temp += m[cur];
                }
                else
                {
                    if(novo >= maior[i+1])
                    {
                        temp += m[novo];
                        temp -= m[cur];
                    }
                    else
                    {
                        temp -= m[novo];
                        temp -= m[cur];
                    }
                }

                for(int k = i - 1; k >= 0; k--)
                {
                    if(s[k] > novo) novo = s[k];
                    if(novo >= maior[i + 1])
                    {
                        if(s[k] >= novo && virado[k] == 1)
                        {
                            temp += m[s[k]]*2;
                            // cerr << maior[i + 1];
                        }

                    }
                }


                // cerr << temp << " " << novo << "\n";
                aux[id] = max(aux[id],temp);
            }
        }

        marc2[id]++;
    }

    sort(aux,aux+5);

    cout << aux[4] << "\n";
    // cerr << resp << "||\n";
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;

    while(t--) solve();
}
