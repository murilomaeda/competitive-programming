#include<bits/stdc++.h>
#define int long long
using namespace std;
 
pair<int,int> solve1(int N, vector<int> v)
{
    int N; cin >> N;
    vector<int> v(N + 1);

    vector<int> par,impar;
    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        if((v[i]%2) == 0) par.push_back(v[i]);
        else impar.push_back(v[i]);
    }
    // cerr << "here\n";
    // cerr << N << " " << par.size() << "||\n";
    if((int) par.size() >= 2) {cout << par[0] << " " << par[1] << "\n"; return;}
        for(int i = v.size() - 1; i >= 1; i--)
        {
            if(v[i - 1] >= (v[i] + 1LL)/2LL and (v[i-1]%2 == v[i]%2))
            {
                cout << v[i - 1] << " " << v[i] << "\n";
                return;
            }
        }

        for(int i = 0; i < v.size(); i++)
        {
            for(int j = i + 1; j < v.size(); j++)
            {
                if(((v[j]%v[i])%2LL) == 0LL)
                {
                    cout << v[i] << " " << v[j] << "\n";
                    return;
                }
                // cerr << impar[i] << " " << impar[j] << "||\n";
            }
        }

    return {-1,-1};

}

pair<int,int> solve2(int N, vector<int> v)
{

    // for(int i = 1; i <= N; i++) cin >> v[i];

    for(int i = 1; i <= N; i++)
    {
        for(int j = i + 1; j <= N; j++)
        {
            if((v[j]%v[i])%2 == 0)
            {
                // cout << v[i] << " " << v[j] << "\n";
                return {v[i],v[j]};
            }
        }
    }

    return {-1,-1};
}

void sprint(int N, vector<int> v)
{
    cout << N << "\n";
    for(int i = 1; i <  v.size(); i++)
        cout << v[i] << " ";
    cout << "\n";
}

int32_t main()
{
    // cin.tie(0)->sync_with_stdio(0);
    srand(100);

    int cnt = 0;
    while(1)
    {
        // cout << (++cnt) << "\n";
        int N = rand()%10 + 2;
        // cerr << N << "||\n";
        vector<int> v; v.push_back(0);
        while((int) v.size() < N + 1){ v.push_back(rand() + 1);}
        sort(v.begin(),v.end());

        pair<int,int> r1 = solve1(N,v);
        pair<int,int> r2 = solve2(N,v);

        if(r1 == make_pair(-1LL,-1LL) and r2 != make_pair(-1LL,-1LL))
        {
            cerr << "Case 1" << "\n";
            sprint(N,v);
            break;
        }
        else
        {
            if(r1.first > r1.second or ((r1.second%r1.first)%2) != 0LL) 
            {
                cerr << "Case 2 \n";
                sprint(N,v);
                break;
            }
        }
    }
}
