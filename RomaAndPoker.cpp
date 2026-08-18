#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,K; cin >> N >> K;

    vector<int> dif(N + 1);
    vector<char> v(N + 1);

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        dif[i] = dif[i - 1] + (v[i] == 'W') - (v[i] == 'L');
    }

    int high = -N - 1;
    int low = N + 1;

    stack<int> naoSabe;
    for(int i = N - 1; i >= 1; i--)
    {
        if(v[i] == '?')
        {
            if(high >= K)
                v[i] = 'L';
            else if(low <= -K)
                v[i] = 'W';
            else
                naoSabe.push(i);

        }

        high = -N;
        low = N;
        for(int j = i; j <= N-1; j++)
        {
            dif[j] = dif[j - 1] + (v[j] == 'W') - (v[j] == 'L');

            high = max(high,dif[j]);
            low = min(low,dif[j]);
        }
        dif[N] = dif[N - 1] + (v[N] == 'W') - (v[N] == 'L');
    }

    if(high >= K || low <= -K)
    {
        cout << "NO\n";
        return 0;
    }

    high = -N;
    low = N;

    bool especial = (v[N] == '?');
    bool especial2 = (v[N] == 'D');

    if(especial2)
    {
        cout << "NO\n";
        return 0;
    }

    if(especial) v[N] = 'W';

    for(int i = 1; i <= N; i++)
    {
        dif[i] = dif[i - 1] + (v[i] == 'W') - (v[i] == 'L');
    }

    if(v[N] == 'W')
    {
        for(int i = N - 1; i >= 1; i--)
        {
            if(v[i] == '?')
            {
                if(dif[N] < K)
                    v[i] = 'W';
                else v[i] = 'D';
            }

            high = -N;
            low = N;
            for(int j = i; j <= N-1; j++)
            {
                dif[j] = dif[j - 1] + (v[j] == 'W') - (v[j] == 'L');

                high = max(high,dif[j]);
                low = min(low,dif[j]);
            }
            dif[N] = dif[N - 1] + (v[N] == 'W') - (v[N] == 'L');
        }

        if((especial) && (dif[N] < K || high >= K || low <= -K))
        {

        }
        else if(dif[N] < K || high >= K || low <= -K)
        {
            cout << "NO\n";
            return 0;
        }
        else
        {
            for(int i = 1; i <= N; i++)
                cout << v[i];
            cout << "\n";
            return 0;
        }
    }

    if(especial)
    {
        v[N] = 'L';

        while(!naoSabe.empty())
        {
            int cur = naoSabe.top();
            v[cur] = '?';
            naoSabe.pop();
        }

        for(int i = 1; i <= N; i++)
        {
            dif[i] = dif[i - 1] + (v[i] == 'W') - (v[i] == 'L');
        }
    }

    high = -N;
    low = N;

    if(v[N] == 'L')
    {
        for(int i = N - 1; i >= 1; i--)
        {
            if(v[i] == '?')
            {
                if(dif[N] > -K)
                    v[i] = 'L';
                else v[i] = 'D';
            }

            high = -N;
            low = N;
            for(int j = i; j <= N-1; j++)
            {
                dif[j] = dif[j - 1] + (v[j] == 'W') - (v[j] == 'L');

                high = max(high,dif[j]);
                low = min(low,dif[j]);
            }
            dif[N] = dif[N - 1] + (v[N] == 'W') - (v[N] == 'L');
        }

        if(dif[N] > -K || high >= K || low <= -K)
        {
            cout << "NO\n";
            return 0;
        }

        for(int i = 1; i <= N; i++)
            cout << v[i];
        cout << "\n";
    }
}
