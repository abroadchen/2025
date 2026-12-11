//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
读 a,b,m，且 m--（题面给的 m 是「每个增量 ≤ m」，存下来做 m-- 可能表示最大允许增量是 m，后面用它作为位数容量）。
若 a == b：直接输出 1 a（长度 1，即自身），结束。
否则枚举 k 从 1 到 49（49 = 因为 b ≤ 1e18，2^49 超出，保险枚举到 49）。
无解输出 -1
若 m ≠ 0：
num = d / m（商），r = d % m 或边界处取 m。
把余数 r 放在 v[k]（最末增量）。
对 i = 0..k-2，若 num 的第 i 位为 1，则对应位置 v[k-i-1] = m（该步增量取满 m）。
这是用 二进制展开 表示 d = Σ (选择位置上放 m，其余位置放 0 或 r)
输出序列长度 k+1，首项 a。
逐步输出：每一项 = 前一sum + v[i] + 1，同时更新 sum += sum + v[i] + 1。
也就是说构造序列满足：next = 2*prev + v[i] + 1，其中增量 v[i]+1 ∈ [1, m+1]。由于之前 m--，所以实际增量范围是 1..m（题目给的 m 被转成「最大增量 m+1」等，属于题面口径）。最终末项正好等于 b。
b = a·2^k + Σ_{i=1..k} d_i · 2^{k-i}
令 cnt = 2^{k-1}，定义 d = b - a·2^k，需要写成 Σ d_i·2^{k-i} 且每个 d_i ≤ M（M=最大允许增量）。
代码里 d = b - cnt*a - cnt。这与 b - a·2^k 差一个 cnt，说明题面可能要求末项 b = a·2^k + Σ... - 1 或 +1 的偏移调节（与前面 v[i]+1 的 +1 偏移相对应）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
#define ll long long
using namespace std;

void solve() {
    ll a, b, m; cin >> a >> b >> m; m--;
    if (a == b) { cout << "1 " << a << '\n'; return; }
    rep(k,49) {
        ll cnt = 1ll<<(k-1), d = b-cnt*a-cnt;
        if (d < 0) break;
        if (d > m*cnt) continue;
        vector<ll> v(k+10);
        if (m != 0) {
            ll num = d/m, r = d==m*cnt ? m : d%m;
            if (r == m) num--;
            v[k] = r;
            for (int i = 0; i < k-1; i++)
                if (num>>i&1) v[k-i-1] = m;
        }
        ll sum = a;
        cout << k + 1 << ' ' << a << ' ';
        rep(i,k) {
            cout << sum+v[i]+1 << ' ';
            sum += sum + v[i] + 1;
        }
        cout << '\n';
        return;
    }
    cout << "-1\n";
}


int main() {
    fast;
    int T; cin >> T;
    while (T--) solve();
    return 0;
}