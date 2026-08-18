#include<bits/stdc++.h>
using namespace std;
const int INF = 1000001;

vector<pair<int,int>> pontos(5);

int resp = 0;

bool cmpXDir(pair<int,int> a, pair<int,int> b)
{
	if(a.first == b.first) return a.second < b.second;
	return a.first > b.first;
}

bool cmpYCima(pair<int,int> a, pair<int,int> b)
{
	if(a.second == b.second) return a.first < b.first;
	return a.second > b.second;
}

bool cmpYBaixo(pair<int,int> a, pair<int,int> b)
{
	if(a.second == b.second) return a.first < b.first;
	return a.second < b.second;
}
	

bool aproximaXEsq()
{
	sort(pontos.begin(),pontos.end());

	int menor = INF;
	for(int i = 1; i < pontos.size(); i++)
	{
		if(pontos[i] == pontos[i - 1]) continue;
		menor = pontos[i].first;
		break;
	}

	if(menor == INF) return false;

	bool mexeu = false;
	resp += menor - pontos[0].first;
	for(int i = 0; i < pontos.size(); i++)
	{
		if(pontos[i].first < menor) {pontos[i].first = menor; mexeu = true;}
	}
	return mexeu;
}

bool aproximaXDir()
{
	sort(pontos.begin(),pontos.end(),cmpXDir);

	int maior = -1;
	for(int i = 1; i < pontos.size(); i++)
	{
		if(pontos[i] == pontos[i - 1]) continue;
		maior = pontos[i].first;
		break;
	}

	if(maior == -1) return false;

	bool mexeu = false;
	resp += pontos[0].first - maior; 
	for(int i = 0; i < pontos.size(); i++)
	{
		if(pontos[i].first > maior) {pontos[i].first = maior; mexeu = true;}
	}
	return mexeu;
}

bool aproximaYCima()
{
	sort(pontos.begin(),pontos.end(),cmpYCima);

	int maior = -1;
	for(int i = 1; i < pontos.size(); i++)
	{
		if(pontos[i] == pontos[i - 1]) continue;
		maior = pontos[i].second;
		break;
	}

	if(maior == -1) return false;

	bool mexeu = false;
	resp += pontos[0].second - maior; 
	for(int i = 0; i < pontos.size(); i++)
	{
		if(pontos[i].second > maior) {pontos[i].second = maior; mexeu = true;}
	}
	return mexeu;	
}

bool aproximaYBaixo()
{

	sort(pontos.begin(),pontos.end(),cmpYBaixo);

	int menor = INF;
	for(int i = 1; i < pontos.size(); i++)
	{
		if(pontos[i] == pontos[i - 1]) continue;
		menor = pontos[i].second;
		break;
	}

	if(menor == INF) return false;

	bool mexeu = false;
	resp += menor - pontos[0].second; 
	for(int i = 0; i < pontos.size(); i++)
	{
		if(pontos[i].second < menor) { pontos[i].second = menor; mexeu = true;}
	}
	return mexeu;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	for(int i = 0; i < 5; i++) cin >> pontos[i].first >> pontos[i].second;

	while(1)
	{
		bool mexeu = (aproximaXDir() || aproximaXEsq() || aproximaYCima() || aproximaYBaixo());
		if(!mexeu) break;
	}

	sort(pontos.begin(),pontos.end());
	int menorX = pontos[0].first;

	sort(pontos.begin(),pontos.end(),cmpXDir);
	int maiorX = pontos[0].first;

	sort(pontos.begin(),pontos.end(),cmpYCima);
	int maiorY = pontos[0].second;

	sort(pontos.begin(),pontos.end(),cmpYBaixo);
	int menorY = pontos[0].second;

	pair<int,int> meio = {-1,-1};
	for(int i = 0; i < pontos.size(); i++)
	{
		int cnt = 0;
		if(pontos[i].first == menorX) cnt++;
		if(pontos[i].first == maiorX) cnt++;
		if(pontos[i].second == menorY) cnt++;
		if(pontos[i].second == maiorY) cnt++;
		if(cnt == 0) meio = pontos[i];

		// cerr << pontos[i].first << " " << pontos[i].second << "||\n";
	}
	if(meio == make_pair(-1,-1)) meio = pontos[0];

	// cerr << resp << "||\n";	

	resp += 2*(maiorX - menorX) + 2*(maiorY - menorY);

	if(meio.first != menorX and meio.first != maiorX and meio.second != menorY and meio.second != maiorY) resp += min(maiorX - menorX,maiorY - menorY);

	cout << resp << "\n";
}