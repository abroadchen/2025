//
// Created by Psy.C on 2026/12/8.
//

/**
真正学会的起点..
输入 n, k，然后输入 n 个 0/1 序列 a[i]。
c 统计 0 的个数，cnt 统计前 c 个位置中 0 的个数（即"初始状态下，目标区段内 0 的个数"）
beg.a[cnt][0] = 1：初始状态向量，表示从"当前区段内有 cnt 个 0"出发。
状态 i 表示区段内 0 的个数（0 到 c）。
fac 是转移矩阵，fac.a[i][j] 表示从状态 i 转移到状态 j 的概率（模意义下）
fac.a[i][i]：停留在状态 i 的情况（比如交换两个同类别的位置，或一个在区内一个在区外但不影响个数等情况）。
fac.a[i][i-1]：状态 i → i-1（0 个数减少）。
fac.a[i][i+1]：状态 i → i+1（0 个数增加）
最后用 ksm(s, mod-2) 求 s 的模逆元，即做概率归一化，得到最终期望值

全局变量 c（0 的个数），矩阵的维度
矩阵结构体，默认构造把所有元素清零
矩阵乘法重载：三重循环按 i,k,j 顺序计算标准矩阵乘积，所有运算都在模意义下。外层的 rep(i,c) 等配合全局 c 只计算 (c+1)×(c+1) 的子矩阵（状态 0-c）。由于右操作数是固定矩阵做幂，用 i,k,j 顺序能更好命中缓存。
beg：初始状态向量（用 1 列矩阵表示）。
fac：转移矩阵。
ans：中间/结果
与整数快速幂同构：先置单位矩阵（对角线上 1），b 不断右移、a 每次自乘（利用重载的 *），当 b 当前最低位为 1 时把 a 累乘进 ans。用于快速计算 fac^k（O(c³ log k)），从而支持大 k。
读入 n, k
读入 n 个数，!a[i] 在 a[i]==0 时为 1，故 c 统计 0 的个数。
cnt 统计前 c 个位置中 0 的个数。由于最终目标是把 0 都归到某个长度为 c 的区段，这里定义当前该区段内已有 cnt 个 0
初始向量：状态为 cnt 的概率为 1（作为列矩阵的某个元素）
停留概率（状态 i → i）：包括三种"交换后个数不变"的情况：
两个都在区内且同为…、或在区外且同为…（c*(c-1)/2 与 (n-c)*(n-c-1)/2 的组合数）；
一个在区内、一个在区外但交换后不改变区内 0 个数（i*(c-i)）
这里补充分支：当状态 i 满足下界条件 i ≥ 2c-n 时，再累加一种停在 i 的情况。2c-n 是关键的可行性下界
状态 i → i-1：区内 0 个数减少 1，对应某种交换的组合数 (c-i+1)^2。
状态 i → i+1：区内 0 个数增加 1，组合数 (i+1)*(n-2c+i+1)，同样需要满足下界条件 i+1 ≥ 2c-n
转移 k 步：矩阵快速幂求出 fac^k，再乘初始向量，得到 k 步后处于各状态的概率 ans.a[i][0]
对所有状态概率求和，得到总概率 s（用于归一化）
ksm(s, mod-2) 求 s 的模逆元（费马小定理：s^(mod-2) 即 s^(-1)）。用逆元做除法，得到"当归一化到总概率为 1 时，处于目标状态 c 的概率 / 期望值"

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<=n; i++)
#define rep1(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 101, mod = 1e9+7;
inline int add(int a, int b) { return a+b < mod ? a+b : a+b-mod; }
inline int sub(int a, int b) { return a < b ? a-b+mod : a-b; }
inline int mul(int a, int b) { return 1ll*a*b%mod; }
inline int ksm(int a, int b) {
    int ans = 1;
    for (; b; b>>=1, a=mul(a,a))
        if (b&1) ans=mul(ans,a);
    return ans;
}

int c;
struct mtx {
    int a[N][N];
    mtx() { memset(a,0,sizeof(a)); }
    mtx operator*(const mtx& o) const {
        mtx ans;
        rep(i,c) rep(k,c) rep(j,c)
            ans.a[i][j] = add(ans.a[i][j],mul(a[i][k],o.a[k][j]));
        return ans;
    }
} beg, fac, ans;

mtx ksm(mtx a, int b) {
    mtx ans;
    rep(i,c) ans.a[i][i] = 1;
    for (; b; b>>=1, a=a*a)
        if (b&1) ans=ans*a;
    return ans;
}

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int n, k, a[N], cnt;
int main() {
    fast;
    n = rd(), k = rd();
    rep1(i,n) a[i] = rd(), c += !a[i];
    rep1(i,c) cnt += !a[i];
    beg.a[cnt][0] = 1;
    rep(i,c) {
        fac.a[i][i] = (1ll*c*(c-1)/2+1ll*(n-c)*(n-c-1)/2+1ll*i*(c-i))%mod;
        if (i >= 2*c-n) fac.a[i][i] = add(fac.a[i][i],mul(c-i,n-2*c+i));
        if (i) fac.a[i][i-1] = mul(c-i+1,c-i+1);
        if (i != c && i+1 >= 2*c-n) fac.a[i][i+1] = mul(i+1,n-2*c+i+1);
    }
    ans = ksm(fac,k)*beg;
    int s = 0;
    rep(i,c) s = add(s,ans.a[i][0]);
    s = mul(ksm(s,mod-2),ans.a[c][0]);
    cout << s << '\n';
    return 0;
}