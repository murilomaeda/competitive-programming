#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e6 + 10;
vector<int> primes;
int marc[MAXN];
void sieve()
{
	for(int i = 2; i < MAXN; i++)
	{
		if(marc[i]) continue;
		primes.push_back(i);
		for(int j = i; j*i < MAXN; j++)
			marc[j*i] = 1;
	}
}

bool isPrime(int x)
{
	for(int i = 2; i <= sqrt(x)  + 1; i++) if(x%i == 0) return false;
	return true;
}

vector<int> getDiv(int x)
{
	vector<int> resp;
	for(int i = 0; i < primes.size() && primes[i] <= sqrt(x) + 1; i++)
		if(x%primes[i] == 0) resp.push_back(primes[i]);
	return resp;
}

int32_t main()
{
	int Y,K; cin >> Y >> K;
	int aux = Y;
	sieve();

	int resp = 1;

	while(K > 0)
	{
		// cerr << resp << "||\n";
		if(Y <= resp)
		{
			resp += K * Y;
			K = 0;
			break;	
		}

		vector<int> div = getDiv(aux); 
		if(isPrime(aux)) div.push_back(aux);
		for(int i = 0; i < div.size(); i++)
		{
			if(K <= div[i] - 1)
			{
				resp += K*resp;
				K = 0;
				break;
			}
			else
			{
				resp += (div[i] - 1)*resp;
				K -= (div[i] - 1);
			}
			aux/=div[i];
			if(aux >= div[i] && aux%div[i] == 0) i--;
		}
	}

	cout << resp << "\n";
}