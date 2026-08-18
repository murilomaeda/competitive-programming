#include<bits/stdc++.h>
using namespace std;
int N1 = 1;
bool query(int a, int b, int c)
{
	cout << "? " << a << " " << b << " " << c << "\n";
	string answer; cin >> answer;
	return(answer == "Yes");
}

bool compare(int a, int b)
{
	return(!query(N1,a,b));
}

void merge_sort(vector<int> &v, int ini, int fim)
{
	if(ini == fim) return;

	int m = (ini + fim)/2;

	merge_sort(v,ini,m);
	merge_sort(v,m+1,fim);

	vector<int> aux = v;
	int p1 = ini, p2 = m + 1;
	int idAux = p1;
	while(p1 <= m && p2 <= fim)
	{
		if(compare(v[p1],v[p2])) {aux[idAux] = v[p1]; p1++;}
		else {aux[idAux] = v[p2]; p2++;}
		idAux++;
	}

	while(p1 <= m) {aux[idAux] = v[p1]; p1++; idAux++;}

	while(p2 <= fim) {aux[idAux] = v[p2]; p2++; idAux++;}

	v = aux;
}

int main()
{
	int N; cin >> N;

	for(int i = 2; i <= N; i++)
	{
		if(!query(i,i,N1))
		{
			N1 = i;
			// i = 0;
		}
	}

	vector<int> v;
	for(int i = 1; i <= N; i++) v.push_back(i);

	merge_sort(v,0,N-1);
	
	vector<int> resp(N + 1);
	for(int i = 0; i < N; i++)
		resp[v[i]] = i + 1;
	cout << "! ";
	for(int i = 1; i <= N; i++)
		cout << resp[i] << " ";
	cout << "\n";
}