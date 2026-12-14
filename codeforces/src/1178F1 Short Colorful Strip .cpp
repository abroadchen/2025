//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
id = 区间内最小权值位置。
若最小权值唯一在 id，那么左子树 [l,id-1]、右子树 [id+1,r] 形态数 = dfs(l,id-1) × dfs(id+1,r)。
但这里把左半拆成两段枚举、右半也枚举，t1×t2 等价于"左右两侧各自内部的组合计数"——设计上想处理最小元素可在 id 附近多处出现的计数（多次拆分），这是笛卡尔树计数去掉模歧义的常见写法
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for(int i=j; i<=k; ++i)
#define int long long
using namespace std;

constexpr int N = 505, mod = 998244353;

int b[N][N], a[N];
int dfs(int l, int r) {
    if (b[l][r]) return b[l][r];
    if (l >= r) b[l][r] = 1;//空/单点区间只有 1 种
    else {
        int id = l, t1 = 0, t2 = 0;
        rep(i,l,r) if (a[i] < a[id]) id = i;
        rep(i,l,id) t1 = (t1+dfs(l,i-1)*dfs(i,id-1)%mod)%mod;//左半拆分
        rep(i,id,r) t2 = (t2+dfs(id+1,i)*dfs(i+1,r)%mod)%mod;
        b[l][r] = t1*t2%mod;
    }
    return b[l][r];
}
int n, m;
void solve() {
    cin >> n >> m;
    rep(i,1,n) cin >> a[i];
    dfs(1,m);
    cout << b[1][m]%mod << '\n';
}

signed main() {
    fast;
    solve();
    return 0;
}