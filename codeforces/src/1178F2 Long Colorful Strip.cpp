//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
L=该权值最左下标，R=最右下标；单点 b[i][i] 只有在该值全局唯一（L==i且R==i）才为 1
取区间最小值为根 id。
关键约束判断：(l<=x && r>=y) 表示区间完全覆盖该权值范围；或 (r<x && l>y) 表示区间完全在该权值区间之外。其他情况（区间跨越该权值边界却不包含其全部）→ 返回 0，这是重复权值不可跨段的判据。
左右各枚举拆分（类似上题的 t1/t2）。
最后对区间内所有等于 a[id] 的位置，把中间的子区间 dfs(top+1,i-1) 乘进来——处理多段相同最小值的连通块
这里 len > 2*n 直接判 0，涉及原题对序列长度的硬性约束。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i=j; i<=k; ++i)
#define int long long
using namespace std;

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
template<class T>
void write(T x) {
    if (x < 0) { putchar('-'); x = -x; }
    T y = 1;
    int len = 1;
    for (; y <= x/10; y *= 10) ++len;
    for (; len; --len, x %= y, y /= 10) putchar(x/y+48);
}

constexpr int N = 2205, M = 2e6+5, mod = 998244353;

int b[N][N], L[M], R[M], a[M];
int dfs(int l, int r) {
    if (b[l][r] != -1) return b[l][r];
    if (l >= r) return b[l][r] = 1;
    int id = l, t1 = 0, t2 = 0, top = 0, x, y;
    rep(i,l,r) if (a[i] < a[id]) id = i;//区间最小值的下标（最小堆根）
    x = L[a[id]]; y = R[a[id]];
    //整个 [l,r] 必须在权值 a[id] 的全局区间 [x,y] 内
    if (!(l <= x && r >= y) && !(r < x && l > y)) return b[l][r] = 0;
    rep(i,l,x) t1 = (t1+dfs(l,i-1)*dfs(i,x-1)%mod)%mod;
    rep(i,y,r) t2 = (t2+dfs(y+1,i)*dfs(i+1,r)%mod)%mod;
    b[l][r] = t1*t2%mod;
    //相同权值合并段：遇到相同 a[id] 连乘
    rep(i,l,r) if (a[i] == a[id]) {
        if (top) b[l][r] = b[l][r]*(dfs(top+1,i-1)%mod)%mod;
        top = i;
    }
    return b[l][r];
}

int n, m;
void solve() {
    memset(b,-1,sizeof(b));
    int len = 0, x; n = rd(), m = rd();
    rep(i,1,m) {
        x = rd();
        if (x != a[len]) a[++len] = x;
    }
    if (len > 2*n) { cout << 0 << '\n'; return; }
    rep(i,1,len) R[a[i]] = i;//正序填：R=最后一次出现
    for (int i = len; i >= 1; i--) L[a[i]] = i;//逆序填：L=第一次出现
    rep(i,1,len) b[i][i] = L[a[i]] == i && R[a[i]] == i;
    dfs(1,len);
    write(b[1][len]%mod);
}

signed main() {
    fast;
    solve();
    return 0;
}