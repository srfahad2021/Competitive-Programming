vi topoLogicalSort(vector<pii> edges, int n) {
	vi inDeg(n + 1, 0); vector<vi> adjList(n + 1);
	for(auto edge : edges) {
		inDeg[edge.second] += 1;
		adjList[edge.first].push_back(edge.second);
	}
	// if answer is needed lexicographically small/large, use priority queue.
	queue<int> inDeg0;
	// if node range is 1 to n, loop should run from 1 to n
	for(int i = 0; i <n; i++){if(inDeg[i] == 0) inDeg0.push(i);}
	vi v;
	while (!inDeg0.empty()) {
		int node = inDeg0.front(); v.push_back(node); inDeg0.pop();
		for (auto x: adjList[node]) {
			inDeg[x]--;
			if(inDeg[x] == 0) inDeg0.push(x);
		}
	}
	return v;
}
