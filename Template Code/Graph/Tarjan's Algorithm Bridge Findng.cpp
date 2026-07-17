vector<vector<int>> adj; // adjacency list of graph
vector<bool> visited;
vector<int> tin, low, sub; // sub = subtree size
int timer;
int n, m; // node, edge

void init(int _n){ // 1 based node
    timer = 0;
    visited.assign(_n + 1, false);
    tin.assign(_n + 1, -1);
    low.assign(_n + 1, -1);
    sub.assign(_n + 1, 1);
    adj.assign(_n + 1, vector<int>());
}

void dfs(int v, int p = -1) {
    visited[v] = true;
    tin[v] = low[v] = timer++;
    bool parent_skipped = false;
    for (int to : adj[v]) {
        if (to == p && !parent_skipped) {
            parent_skipped = true;
            continue;
        }
        if (visited[to]) {
            low[v] = min(low[v], tin[to]);
        } else {
            dfs(to, v);
            low[v] = min(low[v], low[to]);
            if (low[to] > tin[v]){
                // the edge (v, to) is a bridge 
                cal_ans(n - sub[to], sub[to]);
                // cout << "! " << sub[v] << " " << sub[to] << nl; 
            }
            sub[v] += sub[to];
                
        }
    }
}
// Only for Undirected Graph
// Tarjan's Algo (1 based node)
void find_bridges(int n) { 
    for (int i = 1; i <= n; ++i) {
        if (!visited[i]){
            dfs(i);
        }
    }
}