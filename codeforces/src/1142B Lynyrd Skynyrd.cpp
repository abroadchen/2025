//
// Created by Psy.C on 2026/11/30.
//

/**
真正学会的起点..
fa[j][i] 是倍增跳转表：fa[0][i] 表示从位置 i 跳一步到达的位置；fa[j][i] = fa[j-1][fa[j-1][i]]
，即跳 2^j 步。
jump(u, step) 按 step 的二进制位从高位到低位组合跳转，复杂度 O(24)
这是标准的 ST算法解决RMQ（区间最值查询）‍：预处理 O(n log n)，查询 O(1)
。由于 min 运算可重复覆盖，查询用 min(st[lg][l], st[lg][r-2^lg+1])
n: 模式串（循环）长度;  m: 文本串长度;  q: 询问次数
nxt 记录每个值在模式序列中的后继元素，并首尾相连成环（KMP 的 nxt 数组在此被改造为"值→下一值"的跳转图）
从后往前扫文本串，fa[0][i] 记录：从位置 i 出发，下一个能接续匹配模式串后继的文本位置。jump(i, n-1) 则从位置 i 起跳过 n 步，得到若以 i 为起点，完整匹配 n 个字符的循环模式串后所到达的结束位置
对每个起点 i 记录"匹配完循环模式串 n 个字符后的位置"，存入 ST 表（第 0 层）；qry(l, r) 求出区间 [l, r] 内这些落点的最小值，若最小值 ≤ r，说明区间内存在某个起点能在文本 [l, r] 范围内完整匹配一段长度为 n 的模式串，输出 1，否则 0
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
#define per(i,n) for (int i=n; i>=0; i--)
using namespace std;

constexpr int N = 2e5+10, inf = 0x3f3f3f3f;

int fa[25][N];
int jump(int u, int step) {
    per(i,24) if (step>>i&1) u = fa[i][u];
    return u;
}

int st[25][N], m;
void init() {
    for (int j = 1; 1<<j <= m; j++)
        for (int i = 1; i + (1<<j) - 1 <= m; i++)
            st[j][i] = min(st[j-1][i],st[j-1][i+(1<<(j-1))]);
}

int qry(int l, int r) {
    int len = r-l+1;
    if (len <= 0) return inf;
    int lg = __lg(len);
    return min(st[lg][l], st[lg][r-(1<<lg)+1]);
}

int n, q, a[N], nxt[N], lst[N], b[N], s[N];
int main() {
    fast;
    cin >> n >> m >> q;
    rep(i,n) {
        cin >> a[i];
        if (i > 1) nxt[a[i-1]] = a[i];
    }
    nxt[a[n]] = a[1];
    rep(i,m+1) fa[0][i] = m+1;
    rep(i,n) lst[i] = m+1;
    rep(i,m) cin >> b[i];
    //从文本位置 i 往后，下一个等于"b[i]的后继"的位置
    for (int i = m; i >= 1; i--) { fa[0][i] = lst[nxt[b[i]]]; lst[b[i]] = i; }
    rep(j,24) for (int i = m+1; i >= 1; i--) fa[j][i] = fa[j-1][fa[j-1][i]];
    rep(i,m) s[i] = jump(i,n-1);
    rep(i,m) st[0][i] = s[i];
    init();
    while (q--) {
        int l, r; cin >> l >> r;
        cout << (qry(l,r) <= r);
    }
    return 0;
}