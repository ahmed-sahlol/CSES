#include <bits/stdc++.h>
 
#define ll long long
 
#define el '\n'
 
using namespace std;
 
struct MO {
 
    struct query {
 
        int l, r, query_idx, block_idx;
 
        query(int L = 0, int R = 0, int Query_idx = 0, int Block_idx = 0) {
            l = L, r = R, query_idx = Query_idx, block_idx = Block_idx;
        }
 
        bool operator<(const query &q) const {
            if (block_idx != q.block_idx) return block_idx < q.block_idx;
            else return (block_idx & 1 ? r < q.r : r > q.r);
        }
    };
 
    int curr_l, curr_r, ans, n, m, Sqrt_N;
    vector<ll> answers, nums, freq;
    vector<query> queries;
 
    MO(int N = 0, int M = 0, int mx = 0) {
        curr_l = 1, curr_r = 0, ans = 0, n = N, m = M, Sqrt_N = sqrtl(N) + 1;
        queries = vector<query>(m);
        answers = vector<ll>(m);
        nums = vector<ll>(N + 5);
        freq.assign(mx + 5, 0);
    }
 
    void Get_Data(vector<ll> &v) {
        // get the array and set the queries
        nums = v;
 
        for (int i = 0; i < m; i++) {
            int l, r;
            cin >> l >> r;
            l--, --r;
            queries[i] = query(l, r, i, l / Sqrt_N);
        }
    }
 
    // add the idx to the current range
    void add(int idx) {
        freq[nums[idx]]++;
        if (freq[nums[idx]] == 1)++ans;
    }
 
    // remove the idx from the current range
    void remove(int idx) {
        freq[nums[idx]]--;
        if (freq[nums[idx]] == 0)--ans;
    }
 
    void set_range(query &q) {
        // add the new range and remove the old range
        while (curr_l > q.l) add(--curr_l);
        while (curr_r < q.r) add(++curr_r);
        while (curr_l < q.l) remove(curr_l++);
        while (curr_r > q.r) remove(curr_r--);
    }
 
    void Process() {
 
        sort(queries.begin(), queries.end());
 
        // to start with the first query
        curr_l = queries[0].l, curr_r = queries[0].l - 1;
 
        for (int i = 0; i < m; i++) {
            set_range(queries[i]);
            answers[queries[i].query_idx] = ans;
        }
    }
 
    void Print_queries_answers() {
        for (int i = 0; i < m; i++)
            cout << answers[i] << '\n';
    }
};
 
ll n, q;
 
void work() {
    cin >> n >> q;
 
    vector<ll> val(n);
    vector<pair<ll, int>> mp;
 
    ll mx = 0;
    for (int i = 0; i < n; ++i) cin >> val[i], mp.push_back({val[i], i});
 
    sort(mp.begin(), mp.end());
 
    val[mp[0].second] = 0;
 
    for (int i = 1; i < mp.size(); ++i) {
        bool add = (mp[i].first != mp[i - 1].first);
        val[mp[i].second] = val[mp[i - 1].second] + add;
        mx = max(mx, val[mp[i].second]);
    }
 
 
    MO mo(n, q, mx);
    mo.Get_Data(val);
    mo.Process();
    mo.Print_queries_answers();
}
 
int32_t main() {
#ifndef ONLINE_JUDGE
    freopen("D:\\test\\input.txt", "r", stdin);
    freopen("D:\\test\\output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int tc = 1;
//    cin >> tc;
    for (int T = 1; T <= tc; ++T) {
//        cout << "Case " << T << ":" << el;
        work();
    }
}
