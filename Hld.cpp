const int mxN = 2e5 + 5;
int parent[mxN], heavy[mxN], head[mxN], d[mxN], pos[mxN]; 
int a[mxN];
vector<int> adj[mxN];
int dfs_hld(int u){
	int max_sz = 1;
	int sz = 1;
	for(int v: adj[u]){
		if(v == parent[u]) continue;
		parent[v] = u;
		d[v] = d[u] + 1;
		int v_sz = dfs_hld(v);	
		if(v_sz > max_sz)
			heavy[u] = v, max_sz = v_sz;
		sz += v_sz;
	}
	return sz;
}
 
void decompose(int u, int p, int& cur){
	head[u] = p, pos[u] = ++cur;
	if(heavy[u])
		decompose(heavy[u], p, cur);
 
	for(int v: adj[u]){
		if(v != parent[u] && v != heavy[u])
			decompose(v, v, cur);
	}
}
 
int query(int u, int v){
	int res = 0;
 
	for(;head[u] ^ head[v]; v = parent[head[v]]){
		if(d[head[u]] > d[head[v]])
			swap(u, v);
 
		//res = max(res, st.prod(pos[head[v]], pos[v] + 1));
	}
 
	if(d[u] > d[v]) swap(u, v);
	//res = max(res, st.prod(pos[u], pos[v] + 1));	
	return res;
}
