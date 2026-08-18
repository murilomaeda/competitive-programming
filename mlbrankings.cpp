#include<bits/stdc++.h>
using namespace std;
map<string,int> teams;
int games[50][50];
int answer[50][50];
int ngames[50], points[50];
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int cnt = 0;
    for(int i = 1; i <= 820; i++)
    {
        string team1,team2;
        int score1,score2;

        i

        if(!teams[team1]) teams[team1] = ++cnt;
        if(!teams[team2]) teams[team2] = ++cnt;

        games[teams[team1]][teams[team2]]++;
        games[teams[team2]][teams[team1]]++;

        ngames[teams[team1]]++;
        ngames[teams[team2]]++;

        points[teams[team1]] += (score1 - score2);
        points[teams[team2]] += (score2 - score1);
    }

    for(int i = 1; i <= 30; i++)
    {
        for(int j = 1; j <= 30; j++)
        {
            if(i == j)
                answer[i][j] = ngames[i];
            else
                answer[i][j] = -games[i][j];
        }
    }

    for(int i = 1; i <= 30; i++)
    {
        for(int j = 1; j <= 30; j++)
            cout << answer[i][j] << " ";
        cout << "\n";
    }

    cout << "\n";

    for(int i = 1; i <= 30; i++) cout << points[i] << " ";

}
