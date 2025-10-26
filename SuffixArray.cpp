struct SuffixArray{
	const int alphabet = 256;
	SuffixArray(){
		
	}

	vector<int> get_suffix_array(const string& s){
		vector<int> sa =  build(s + "#");
		sa.erase(sa.begin());
		return sa;
	}
	vector<int> build(const string& s){
		int n = s.size();
		vector<int> p(n), c(n);
		vector<int> cnt(max(alphabet, n));
		for(int i = 0; i < n; ++i)
			cnt[s[i]]++;
		for(int i = 1; i < alphabet; ++i)
			cnt[i] += cnt[i - 1];

		for(int i = 0; i < n; ++i)	
			p[--cnt[s[i]]] = i;
			
		c[p[0]] = 0;
		int classes = 1;

		for(int i = 1; i < n; ++i){
			if(s[p[i]] != s[p[i - 1]])
				++classes;
			c[p[i]] = classes - 1;
		}		

		vector<int> pn(n), cn(n);
		for(int k = 1; k < n; k <<= 1){
			for(int i = 0; i < n; ++i){
				pn[i] = p[i] - k;
				if(pn[i] < 0)
					pn[i] += n;
			}	
			for(int i = 0; i < classes; ++i)
				cnt[i] = 0;

			for(int i = 0; i < n; ++i)
				cnt[c[pn[i]]]++;

			for(int i = 1; i < classes; ++i)
				cnt[i] += cnt[i - 1];
			
			for(int i = n - 1; i >= 0; --i)
				p[--cnt[c[pn[i]]]] = pn[i];

			cn[p[0]] = 0;
			classes = 1;
			
			for(int i = 1; i < n; ++i){
				if(c[p[i]] != c[p[i - 1]] ||
				   c[(p[i] + k) % n] != c[(p[i - 1] + k) % n])
					++classes;
				cn[p[i]] = classes - 1;
			}	
			c.swap(cn);
		}
		return p;
	}

	vector<int> get_lcp(const string& s, const vector<int> &p){
		int n = s.size();
		vector<int> rank(n);

		for(int i = 0; i < n; ++i)
			rank[p[i]] = i;

		int k = 0;
		vector<int> lcp(n - 1);
		for(int i = 0; i < n; ++i){
			if(rank[i] == n - 1){
				k = 0;
				continue;
			}
				
			int j = p[rank[i] + 1];
			while(i + k < n && j + k < n && s[i + k] == s[j + k])
			   ++k;	
			
			lcp[rank[i]] = k;
			if(k)
				--k;
		}
		return lcp;
	}
};
