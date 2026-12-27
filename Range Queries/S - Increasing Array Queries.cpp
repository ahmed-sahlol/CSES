#include <bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
void work() {
    int n, q;
    cin >> n >> q;
    vector<int> v(n), prefix(n + 5, 0);
    for (int i = 0; i < n; ++i) {
        cin >> v[i];
        prefix[i] = v[i];
        if (i) prefix[i] += prefix[i - 1];
    }
    stack<int> st;
    vector<int> nxt(n + 2, n);
    for (int i = n - 1; i >= 0; --i) {
        while (st.size() && v[st.top()] <= v[i]) st.pop();
        if (st.size()) nxt[i] = st.top();
        st.push(i);
    }
 
 
    int LOG = 20;
    vector<vector<int>> up(n + 2, vector<int>(LOG + 5));
    vector<vector<int>> tot(n + 2, vector<int>(LOG + 5));
    for (int i = 0; i < n; i++) {
        up[i][0] = nxt[i];
        int j = nxt[i];
        if (j == n) {
            tot[i][0] = v[i] * (n - i - 1) - (prefix[n - 1] - prefix[i]);
            continue;
        }
        int sum = (j < n ? prefix[j - 1] : prefix[n]) - (i ? prefix[i - 1] : 0);
        tot[i][0] = v[i] * (j - i) - sum;
    }
 
    for (int lg = 1; lg < LOG; ++lg) {
        for (int i = 0; i < n; ++i) {
            if (up[i][lg - 1] == n) {
                up[i][lg] = n;
                tot[i][lg] = tot[i][lg - 1];
                continue;
            }
            up[i][lg] = up[up[i][lg - 1]][lg - 1];
            tot[i][lg] = tot[i][lg - 1] + tot[up[i][lg - 1]][lg - 1];
        }
    }
 
    while (q--) {
        int l, r;
        cin >> l >> r;
        l--, --r;
 
        int me = l, res = 0;
        for (int k = LOG - 1; k >= 0 && me != r; --k) {
            if (up[me][k] <= r) {
                res += tot[me][k];
                me = up[me][k];
            }
        }
        
        if (me < r) {
            int sum = prefix[r] - prefix[me];
            res += v[me] * (r - me) - sum;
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
