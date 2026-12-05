//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
N=2005（2n 上限），M=1005（n 上限），mod=998244353（常用大质数）。
add(a)：做一次取模减法（a -= mod 若 a>=mod），保持 a<mod。
ksm(a,n,p)：快速幂，求 a^n mod p
每个 dis[x] 表示节点 x 与它所在根的关系（异或偏移，即 0/1 值）。
find(x)：路径压缩，同时更新 dis[x] = dis[x] ^ dis[父]，即维护"x 与其根节点的异或值"。
merge(a,b,c)：把 a、b 放入同一集合，并约束 值[a] ^ 值[b] = c。
若 a、b 已同根（x==y），则检查它们当前异或是否和要求的 c 一致：dis[a]^dis[b]^c^1——若一致返回 1（成功），不一致返回 0（冲突）。
否则合并，并设置 dis[x] = dis[a]^dis[b]^c，维护新根的偏移。
核心作用：用异或关系约束一组变量的值，若有矛盾（自相矛盾）则 return 0

2n 个节点各自成集合。
对 i 和 n-i+1 施加 值相等（异或 0）的约束。
这是"长度为 n 的前半段内部回文"的约束：a[i] = a[n-i+1]
下标范围 n+1 .. n+l 是后半段，长度为 l。
对这些下标内的 i 施加对称相等约束 → "后半段内部回文"
下标 n+l+1 .. n+n（后半段中超出长度 l 的部分）都与哨兵节点 n+n 合并（值相等）。
含义：后半段超出 l 的部分被"约束为同一值"（常用于把尾部未知部分强制统一）
前半段第 1 个元素与后半段第 1 个元素（n+1）相等
遍历原串 s（倒序 s[n-i+1]）。
若该位是 ?，跳过（不确定，不约束）。
否则 merge(n+i, i, s[n-i+1]-48)，即约束 值[n+i] ^ 值[i] = s[n-i+1]（这里 s[n-i+1]-48 把字符 '0'/'1' 转成 0/1）。
若合并冲突（return 0），说明该 l 下的方案不可行，直接返回 0
统计并查集里有多少个"根"（fa[i]==i），即连通分量个数 = 自由变量组数。
每个连通分量内变量被约束确定后，整个图共有 cnt 个分量，但第一个分量作为参考基准固定（-1），其余 cnt-1 个分量各可自由取 0/1 → 方案数 = 2^(cnt-1)
读入字符串 s（从下标 1 开始），长度 n。
对 l = 1..n-1 逐一调用 solve(l)，累加方案数到 ans（add 做取模）。
输出总答案。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
using namespace std;

constexpr int N = 2005, M = 1005, mod = 998244353;
inline int& add(int &a) { return a < mod ? a : a -= mod; }
inline int ksm(int a, int n, int p) {
    int ans = 1; a %= p;
    for (; n; n>>=1,a=1ll*a*a%p)
        if (n&1) ans=1ll*ans*a%p;
    return ans;
}

int fa[N], dis[N];
int find(int x) {
    if (fa[x] == x) return x;
    int rt = find(fa[x]); dis[x] ^= dis[fa[x]];
    return fa[x] = rt;
}
bool merge(int a, int b, int c) {
    int x = find(a), y = find(b);
    if (x == y) return dis[a]^dis[b]^c^1;
    fa[x] = y;
    dis[x] = dis[a]^dis[b]^c;
    return 1;
}

int n;
char s[M];
int solve(int l) {
    rep(i,n+n) fa[i] = i, dis[i] = 0;
    rep(i,n/2) merge(i,n-i+1,0);
    rep(i,l/2) merge(n+i,n+l-i+1,0);
    for (int i = l+1; i < n; ++i) merge(n+i,n+n,0);
    merge(1,n+1,0);
    rep(i,n) {
        if (s[n-i+1] == '?') continue;
        if (!merge(n+i,i,s[n-i+1]-48)) return 0;
    }
    int cnt = 0;
    rep(i,n+n) cnt += fa[i] == i;
    return ksm(2,cnt-1,mod);
}

int main() {
    fast;
    scanf("%s", s+1); n = strlen(s+1);
    int ans = 0;
    rep(i,n-1) add(ans+=solve(i));
    cout << ans << '\n';
    return 0;
}