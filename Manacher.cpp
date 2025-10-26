class Manacher{
private:
	std::vector<int> d_odd, d_even;
public:
	Manacher(const std::string &s) {
		int n = s.size();
		d_odd.resize(n);
		d_even.resize(n);
		
		std::string t = "";
		for(int i = 0; i < n; ++i){
			t += "#";
			t += s[i];
		}	
		t += "#";	
		std::vector<int> d = manacher_odd(t);
		for(int i = 0; i < n; ++i)
			d_odd[i] = d[i * 2 + 1] >> 1, d_even[i] = d[i * 2 + 2] - 1 >> 1;
	}

	std::vector<int> manacher_odd(std::string s){
	    int n = s.size();
		s = "$" + s + "^";
		vector<int> p(n + 2);
		int l = 1, r = 1;
		for(int i = 1; i <= n; i++) {
			p[i] = max(0, min(r - i, p[l + (r - i)]));
			while(s[i - p[i]] == s[i + p[i]]) {
				p[i]++;
			}
			if(i + p[i] > r) {
				l = i - p[i], r = i + p[i];
			}
		}
		return vector<int>(begin(p) + 1, end(p) - 1);	
	}

	bool check(int l, int r){
		int m = l + r >> 1;
		if(r - l + 1 & 1)
			return m - d_odd[m] < l;
		return m - d_even[m] < l;
	} 

	std::vector<int> get_odd(){
		return d_odd;
	}

	std::vector<int> get_even(){
		return d_even;
	}
};
