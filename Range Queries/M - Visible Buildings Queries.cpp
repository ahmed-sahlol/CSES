#include <bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
void work() {
    int n, q;
    cin >> n >> q;
 
    vector<int> v(n);
    for (auto &i: v)cin >> i;
 
    stack<int> st;
    vector<int> nxt(n + 2, n);
    for (int i = n - 1; i >= 0; --i) {
        while (st.size() && v[st.top()] <= v[i]) st.pop();
        if (st.size()) nxt[i] = st.top();
        st.push(i);
    }
 
    int LOG = 19;
    vector<vector<int>> up(n + 2, vector<int>(LOG + 2));
    vector<vector<int>> tot(n + 2, vector<int>(LOG + 2));
 
    for (int i = 0; i < n; ++i) up[i][0] = nxt[i], tot[i][0] = 1;
 
    for (int k = 1; k < LOG; ++k) {
        for (int i = 0; i < n; ++i) {
            if (up[i][k - 1] == n) {
                up[i][k] = n;
                tot[i][k] = tot[i][k - 1];
                continue;
            }
            up[i][k] = up[up[i][k - 1]][k - 1];
            tot[i][k] = tot[i][k - 1] + tot[up[i][k - 1]][k - 1];
        }
    }
 
    while (q--) {
        int l, r;
        cin >> l >> r;
        l--, --r;
        int res = 1;
        for (int k = LOG - 1; k >= 0; --k) {
            if (up[l][k] <= r) {
                res += tot[l][k];
                l = up[l][k];
            }
        }
        cout << res << el;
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
