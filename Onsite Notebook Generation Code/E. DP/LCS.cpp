// LCS - Longest Common Subsequence
int L[m + 1][n + 1];
for (int i = 0; i <= m; i++) {
	for (int j = 0; j <= n; j++) {
		if (i == 0 || j == 0) L[i][j] = 0;
		else if (X[i - 1] == Y[j - 1]) L[i][j] = L[i - 1][j -1] + 1;
		else L[i][j] = max(L[i - 1][j], L[i][j - 1]);
	}
}

// LIS - Longest increasing subsequence
// O(n*logn)
const int INF=INT_MAX;
vector<int> LIS(vector<int> & inp){
	int n=inp.size();
	vector<int> a(n+2, INF);
	vector<int> res(n,1);
	a[0]=-INF; int lis=0;
	for(int i=0; i<n; i++){
		int low = lower_bound(a.begin(), a.end(), inp[i])-a.begin();
		a[low] = inp[i]; lis = low; res[i] = lis;
	}
	return res;
}
