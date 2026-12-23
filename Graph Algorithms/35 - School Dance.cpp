#include <bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
struct FlowEdge {
    int v, u;
    long long cap, flow = 0;
 
    FlowEdge(int v, int u, long long cap) : v(v), u(u), cap(cap) {}
};
 
struct Dinic {
    const long long flow_inf = 1e18;
    vector<FlowEdge> edges;
    vector<vector<int>> adj;
    int n, m = 0, s, t;
    vector<int> level, ptr;
    queue<int> q;
 
    /// 0 - base
    Dinic(int n, int s, int t) : n(n), s(s), t(t) {
        adj.resize(n);
        level.resize(n);
        ptr.resize(n);
    }
 
    /// if the graph is bidirectional
    /// you must add u -> v  &  v -> u
    void add_edge(int v, int u, long long cap) {
        edges.emplace_back(v, u, cap);
        edges.emplace_back(u, v, 0);
        adj[v].push_back(m);
        adj[u].push_back(m + 1);
        m += 2;
    }
 
    bool bfs() {
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int id: adj[v]) {
                if (edges[id].cap == edges[id].flow) continue;
                if (level[edges[id].u] != -1) continue;
                level[edges[id].u] = level[v] + 1;
                q.push(edges[id].u);
            }
        }
        return level[t] != -1;
    }
 
    long long dfs(int v, long long pushed) {
        if (pushed == 0) return 0;
        if (v == t) return pushed;
        for (int &cid = ptr[v]; cid < (int) adj[v].size(); cid++) {
            int id = adj[v][cid];
            int u = edges[id].u;
            if (level[v] + 1 != level[u]) continue;
            long long tr = dfs(u, min(pushed, edges[id].cap - edges[id].flow));
            if (tr == 0) continue;
            edges[id].flow += tr;
            edges[id ^ 1].flow -= tr;
            return tr;
        }
        return 0;
    }
 
    long long flow() {
        long long f = 0;
        while (true) {
            fill(level.begin(), level.end(), -1);
            level[s] = 0, q.push(s);
            if (!bfs()) break;
            fill(ptr.begin(), ptr.end(), 0);
            while (long long pushed = dfs(s, flow_inf)) {
                f += pushed;
            }
        }
        return f;
    }
 
    void dfs_cut(int v, vector<int> &vis) {
        vis[v] = 1;
        for (int id: adj[v]) {
            FlowEdge &e = edges[id];
            if (vis[e.u]) continue;
            if (e.cap - e.flow > 0) {
                dfs_cut(e.u, vis);
            }
        }
    }
 
    vector<pair<int, int>> minCutEdges() {
        vector<int> vis(n, 0);
        dfs_cut(s, vis);
        vector<pair<int, int>> ret;
        for (int i = 0; i < m; i += 2) {
            int v = edges[i].v;
            int u = edges[i].u;
            if (vis[v] && !vis[u]) {
                ret.emplace_back(v, u);
            }
        }
        return ret;
    }
};
 
const int oo = LONG_LONG_MAX;
 
void work() {
    int n, m, k;
    cin >> n >> m >> k;
    int S = 0;
    int T = n + m + 1;
    int N = T + 1;
    Dinic d(N + 8, S, T);
    for (int i = 1; i <= n; ++i) d.add_edge(S, i, 1);
    for (int i = 1, u, v, w; i <= k; ++i) {
        cin >> u >> v;
        v += n;
        d.add_edge(u, v, 1);
    }
    for (int i = 1; i <= m; ++i) d.add_edge(n + i, T, 1);
    cout << d.flow() << el;
    for (int i = 0; i < (int) d.edges.size(); i += 2) {
        int v = d.edges[i].v, u = d.edges[i].u;
        if (v >= 1 && v <= n && u >= n + 1 && u <= n + m && d.edges[i].flow == 1)
            cout << v << ' ' << u - n << el;
    }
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
