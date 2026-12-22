#include<bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
struct Two2Sat {
    int n, timer;
    vector<vector<int>> adj;
    vector<int> in, low, id, id_ans;
    stack<int> st;
    vector<bool> stacked;
 
    Two2Sat(int N) {
        n = 2 * N;
        adj.assign(n, {});
        timer = 1;
    }
 
    int get_neg(int u) { return u ^ 1; }
 
    void add_edge(int node_u, int node_v) {
        adj[get_neg(node_u)].push_back(node_v);
        adj[get_neg(node_v)].push_back(node_u);
    }
 
    // {01, 10, 11} at least one
    void OR(int u, bool neg_u, int v, bool neg_v) {
        u = (u << 1) ^ neg_u, v = (v << 1) ^ neg_v;
        add_edge(u, v);
    }
 
    // {1}
    void MUST(int u, bool neg_u) {
        u = (u << 1) ^ neg_u;
        add_edge(u, u);
    }
 
    void build() {
        in.assign(n, 0);
        low.assign(n, 0);
        stacked.assign(n, 0);
        id.assign(n, -1);
        id_ans.assign(n, -1);
 
        for (int u = 0; u < n; ++u)
            if (!in[u]) dfs0(u);
    }
 
    void dfs0(int u) {
        in[u] = low[u] = timer++;
        st.push(u), stacked[u] = 1;
        for (auto v: adj[u]) {
            if (!in[v]) dfs0(v), low[u] = min(low[u], low[v]);
            else if (stacked[v]) low[u] = min(low[u], in[v]);
        }
        if (low[u] == in[u]) {
            int v = -1, root_comp = -1;
            while (v != u) {
                v = st.top(), st.pop(), stacked[v] = 0;
                if (root_comp == -1) root_comp = v;
                id[v] = root_comp;
                if (~id[get_neg(v)]) id_ans[v] = 0;
                else id_ans[v] = 1;
            }
        }
    }
 
    // check if can split
    bool can() {
        build();
        for (int i = 0; i < n - 1; i += 2)
            if (id[i] == id[i + 1]) return 0;
        return 1;
    }
 
    // return one if idx in set
    bool get_val(int idx) { return id_ans[idx * 2]; }
};
 
void work() {
    int n, m;
    cin >> n >> m;
    Two2Sat tsat1(m), tsat2(m);
    for (int i = 1; i <= n; ++i) {
        char c1, c2;
        int x1, x2;
        cin >> c1 >> x1 >> c2 >> x2;
        x1--, x2--;
        tsat1.OR(x1, (c1 == '-'), x2, (c2 == '-'));
        tsat2.OR(x1, (c1 == '-'), x2, (c2 == '-'));
        if (i == 1) {
            tsat1.MUST(x1, (c1 == '-'));
            tsat2.MUST(x2, (c2 == '-'));
        }
    }
 
    if (tsat1.can()) {
        for (int i = 0; i < m; ++i) {
            if (tsat1.get_val(i)) cout << "+";
            else cout << "-";
        }
        cout << el;
        return;
    }
 
    if (tsat2.can()) {
        for (int i = 0; i < m; ++i) {
            if (tsat2.get_val(i)) cout << "+";
            else cout << "-";
        }
        cout << el;
        return;
    }
    cout << "IMPOSSIBLE" << el;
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
