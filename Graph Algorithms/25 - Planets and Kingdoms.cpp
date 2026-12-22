#include <bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
int n, m;
vector<vector<int>> adj, rev_adj, comp;
vector<int> out, curr_path, roots;
vector<bool> vis;
 
void dfs0(int u) {
    vis[u] = 1;
    for (auto v: adj[u])
        if (!vis[v])
            dfs0(v);
    out.push_back(u);
}
 
void dfs1(int u) {
    vis[u] = 1;
    for (auto v: rev_adj[u])
        if (!vis[v])
            dfs1(v);
    curr_path.push_back(u);
}
 
void scc() {
    for (int i = 1; i <= n; ++i)
        if (!vis[i]) dfs0(i);
 
    vis.assign(n + 5, 0);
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
 
void init(int N) {
    adj.assign(N + 5, {});
    rev_adj.assign(N + 5, {});
    vis.assign(N + 5, 0);
    roots.assign(N + 5, 0);
}
 
void work() {
    cin >> n >> m;
    init(n);
    for (int i = 1, u, v; i <= m; ++i) {
        cin >> u >> v;
        adj[u].push_back(v);
        rev_adj[v].push_back(u);
    }
    scc();
    cout << comp.size() << el;
    map<int, int> mp;
    int id = 1;
    for (auto v: comp) {
        for (auto j: v) mp[j] = id;
        ++id;
    }
    for (int i = 1; i <= n; ++i) cout << mp[i] << ' ';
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
