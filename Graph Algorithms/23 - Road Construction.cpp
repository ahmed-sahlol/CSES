#include <bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
struct dsu {
    vector<int> parent, group;
    int sz, mx_sz;
 
    dsu(int n) {
        sz = n;
        mx_sz = 1;
        parent = vector<int>(n + 1);
        iota(parent.begin(), parent.end(), 0);
        group = vector<int>(n + 1, 1);
    }
 
    int find(int i) {
        if (parent[i] == i) {
            return i;
        }
        return parent[i] = find(parent[i]);
    }
 
    bool samegroup(int x, int y) {
        return find(x) == find(y);
    }
 
    bool merge(int x, int y) {
        int leader1 = find(x);
        int leader2 = find(y);
        if (leader1 == leader2) return 0;
        if (group[leader1] > group[leader2]) swap(leader1, leader2);
        group[leader2] += group[leader1];
        sz--;
        mx_sz = max(mx_sz, group[leader2]);
        parent[leader1] = leader2;
        return 1;
    }
 
    int getsize(int x) {
        return group[find(x)];
    }
};
 
void work() {
    int n, m;
    cin >> n >> m;
    dsu ds(n);
    for (int i = 1, u, v; i <= m; ++i) {
        cin >> u >> v;
        ds.merge(u, v);
        cout << ds.sz << ' ' << ds.mx_sz << el;
    }
}
 
int32_t main() {
#ifndef ONLINE_JUDGE
    freopen("D:\\Work\\input.txt", "r", stdin);
    freopen("D:\\Work\\output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tc = 1;
//    cin >> tc;
    while (tc--) {
        work();
    }
}
