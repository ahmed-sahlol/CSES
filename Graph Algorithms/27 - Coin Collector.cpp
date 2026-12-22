#include <bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
vector<int> val;
 
struct SCC {
    int N, M, id;
    vector<vector<int>> adj, rev_adj, comp;
    vector<int> out, curr_path, roots, tot;
    vector<bool> vis;
 
    SCC(int n, vector<vector<int>> graph) {
        N = n;
        adj = graph;
        id = 0;
        rev_adj.assign(N + 5, {});
        vis.assign(N + 5, 0);
        tot.assign(N + 5, 0);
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
            int sum = 0;
            for (auto u: curr_path) roots[u] = comp.size() - 1, sum += val[u];
            tot[comp.size() - 1] = sum;
            curr_path.clear();
        }
    }
 
    vector<vector<int>> get_tree() {
        vector<vector<int>> tree(N + 5);
        for (int v = 1; v <= N; v++)
            for (auto u: adj[v])
                if (roots[v] != roots[u])
                    tree[roots[v]].push_back(roots[u]);
        return tree;
    }
};
 
void work() {
    int n, m;
    cin >> n >> m;
    val = vector<int>(n + 2);
    vector<vector<int>> adj(n + 4);
    for (int i = 1; i <= n; ++i) cin >> val[i];
    for (int i = 1, u, v; i <= m; ++i) {
        cin >> u >> v;
        adj[u].push_back(v);
    }
 
    SCC scc(n, adj);
 
    adj = scc.get_tree();
 
    vector<int> dp(n + 3, -1);
    function<int(int)> dfs0 = [&](int u) -> int {
        if (~dp[u]) return dp[u];
        dp[u] = 0;
        for (auto v: adj[u]) dp[u] = max(dp[u], dfs0(v));
        return dp[u] = scc.tot[u] + dp[u];
    };
 
    int ans = 0;
    for (int i = 0; i < scc.comp.size(); ++i) ans = max(ans, dfs0(i));
    cout << ans << el;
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
