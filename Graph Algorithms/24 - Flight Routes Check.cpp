#include <bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
struct SCC {
    int N, M;
    vector<vector<int>> adj, rev_adj, comp;
    vector<int> out, curr_path, roots;
    vector<bool> vis;
 
    SCC(int n, vector<vector<int>> graph) {
        N = n;
        adj = graph;
        rev_adj.assign(N + 5, {});
        vis.assign(N + 5, 0);
        roots.assign(N + 5, 0);
        for (int i = 1; i <= n; ++i)
            for (auto v: adj[i])
                rev_adj[v].push_back(i);
        scc();
    }
 
    void dfs0(int u) {
        vis[u] = 1;
        for (auto v: adj[u])
            if (!vis[v]) dfs0(v);
        out.push_back(u);
    }
 
    void dfs1(int u) {
        vis[u] = 1;
        for (auto v: rev_adj[u])
            if (!vis[v]) dfs1(v);
        curr_path.push_back(u);
    }
 
    void scc() {
        for (int i = 1; i <= N; ++i) if (!vis[i]) dfs0(i);
 
        vis.assign(N + 5, 0);
        reverse(out.begin(), out.end());
 
        for (auto v: out) {
            if (vis[v]) continue;
            dfs1(v);
            comp.push_back(curr_path);
            int root = *min_element(curr_path.begin(), curr_path.end());
            for (auto u: curr_path) roots[u] = root;
            curr_path.clear();
        }
    }
};
 
void work() {
    int n, m;
    cin >> n >> m;
 
    vector<vector<int>> adj(n + 5);
 
    for (int i = 1, u, v; i <= m; ++i) {
        cin >> u >> v;
        adj[u].push_back(v);
    }
 
    SCC scc(n, adj);
    cout << (scc.comp.size() == 1 ? "YES" : "NO") << el;
    if (scc.comp.size() > 1)
        cout << scc.comp[1][0] << ' ' << scc.comp[0][0] << el;
}
 
int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int tc = 1;
//    cin >> tc;
    for (int T = 1; T <= tc; ++T) {
//        cout << "Case " << T << ": ";
        work();
    }
}
