//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
读入 n 个数，用 cnt 记录每个值出现次数。
数组升序排序（把相同值聚在一起，便于处理重复）。
cnt[0]++：多加一个"哨兵"（值 0 出现 1 次），用于 DP 边界
用公式递推 1..n 的模逆元（O(n)），用于"除以某个数"转成乘以逆元，表示概率。
assert 检查逆元正确性。
f[i][j] 表示从 i 出发、当前考虑位置 j 时的期望/概率（状态定义倾向于：已经处理到某个位置，剩余随机选择时的期望）
while (k>j && a[k]!=a[j]) k--;：k 从 j 向左推进，跳过所有与 a[j] 不相同的元素，最终停在最后一个与 a[j] 相同的下标（因为已排序，相同值连续）。即 k 指向 a[j] 这个值出现的最左端。
f[i][j] = inv[n-i]*(cnt[a[j]]-1)：贡献一部分来自"当前这个值 a[j] 剩余还有 cnt-1 个相同的可以选"的概率。
f[i][j] += inv[n-i] * suf[k]：suf[k] 是 f[i][k..n] 的后缀和，表示"从 k 及之后某个位置转移过来的期望"的和。这里 k 保证只累加与 a[j] 相等的那些位置对应的后缀贡献（因为 k 停在相同值左端）。
后缀和 suf：每算完一行 i 的所有 j，重新计算 suf[j-1] = suf[j] + f[i][j]，供下一轮 i 使用。

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
#define ll long long
using namespace std;

constexpr int N = 5010, mod = 998244353;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int n, a[N], cnt[N];
ll ans, inv[N], f[N][N], suf[N];
void solve() {
    n = rd();
    rep(i,n) a[i] = rd(), cnt[a[i]]++;
    sort(a+1,a+n+1); cnt[0]++; inv[1] = 1ll;
    for (int i = 2; i <= n; i++) {
        inv[i] = (mod-mod/i)*inv[mod%i]%mod;
        assert(1ll*i*inv[i]%mod == 1);
    }
    rep(i,n) f[n][i] = 0ll;
    for (int i = n-1; i >= 0; i--) {
        for (int j = n, k = n; j >= i; j--) {
            while (k > j && a[k] != a[j]) k--;
            f[i][j] = inv[n-i]*(cnt[a[j]]-1)%mod;
            f[i][j] += inv[n-i]*suf[k]%mod;
            if (f[i][j] >= mod) f[i][j] -= mod;
        }
        suf[n] = 0ll;
        for (int j = n; j; j--) suf[j-1] = (suf[j]+f[i][j])%mod;
    }
    cout << f[0][0] << '\n';
}

int main() {
    fast;
    solve();
    return 0;
}