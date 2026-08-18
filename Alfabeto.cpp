#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,K; cin >> N >> K;

    string alfabeto, mensagem; cin >> alfabeto >> mensagem;

    map<char,bool> marc;

    for(char cur : alfabeto)
    {
        marc[cur] = true;
    }

    bool eh = true;

    for(char cur : mensagem)
    {
        if(!marc[cur])
            eh = false;
    }

    if(eh) cout << "S\n";
    else cout << "N\n";
}
