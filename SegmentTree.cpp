#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

int seg[MAXN*4], v[MAXN];
//Raiz da seg é o vértice 1
//No vértice x, o vértice à esquerda é 2*x e o à direita é 2*x + 1;

//Inicializa a seg com os valores em v
//Nó de índice pos, que representa [ini,fim]
void build(int pos, int ini, int fim)
{
	if(ini == fim)
	{
		//pos é folha
		seg[pos] = v[ini];
		return;
	}

	//pos não é folha
	int e = pos*2, d = pos*2 + 1;
	int m = (ini + fim)/2;

	build(e,ini,m);
	build(d,m+1,fim);

	seg[pos] = seg[e] + seg[d];
}

//Update
//Quero fazer v[id] = val
void update(int pos, int ini, int fim, int id, int val)
{
	//Se id não estiver no intervalo representado
	if(id > fim || id < ini) return;

	if(ini == fim)
	{
		//Chegamos em id
		seg[pos] = val;
		return;
	}

	int e = pos*2, d = pos*2 + 1;
	int m = (ini + fim)/2;

	update(e,ini,m,id,val);
	update(d,m+1,fim,id,val);

	seg[pos] = seg[e] + seg[d];
}

//Query
//Quero saber a soma no intervalo [p,q];
int query(int pos, int ini, int fim, int p, int q)
{
	//Se o intervalo que eu tô representando é disjunto
	if(p > fim || q < ini) return 0;

	//Se o intervalo que eu tô representando tá inteiramente contido em p q
	//p ini fim q
	if(p <= ini && fim <= q) return seg[pos];

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,Q; cin >> N >> Q;

	for(int i = 1; i <= N; i++)
		cin >> v[i];


	build(1,1,N);
	while(Q--)
	{
		int type; cin >> type;

		if(type == 1)
		{
			int id,val; cin >> id >> val;
			//Só pra esse problema pq o vetor é 0 indexado
			id++;
			update(1,1,N,id,val);
		}
		else
		{
			int p,q; cin >> p >> q;
			//Só pra esse problema pq a query é [p,q[
			p++;
			cout << query(1,1,N,p,q) << "\n";
		}
	}
}