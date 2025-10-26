struct SparseTable{
	const static int K = 20;
	const static int mxN = 2e5 + 5;
	int st[K + 1][mxN];
	SparseTable(const vector<int>& a){
		int n = a.size();
		std::copy(array.begin(), array.end(), st[0]);

		for (int i = 1; i <= K; i++)
			for (int j = 0; j + (1 << i) <= n; j++)
				st[i][j] = min(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
	}
	SparseTable(int *a, int n){
		std::copy(array.begin(), array.end(), st[0]);
		for(int i = 0; i < n; ++i)
			st[0][i] = a[i];
		for (int i = 1; i <= K; i++)
			for (int j = 0; j + (1 << i) <= n; j++)
				st[i][j] = min(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
	}

	int query(int L, int R){
		int i = lg[R - L + 1];
		int minimum = min(st[i][L], st[i][R - (1 << i) + 1]);
		return minimum;
	}
}
