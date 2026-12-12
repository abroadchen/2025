//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
a[i] = 0 或 1(坏/好);
s[0] = 所有坏元素权重和,s[1] = 所有好元素权重和;
没有把 a[i] 改成 -1——保留 0/1,靠下标 s[] 分类,这是和之前版本的一个区别
抽到好元素,权重 +1;抽到坏元素,权重 -1。但对期望而言,同类内部哪个具体元素被抽到不影响后续状态——因为权重都 +1 或都 -1。
所有好元素权重每次 +1,所有坏元素权重每次 -1。所以状态可以压缩成:
s[0] 减去抽到坏的次数 → 当前坏类总权重;
s[1] 加上抽到好的次数 → 当前好类总权重。
i = 抽到坏元素的次数;
j = 抽到好元素的次数;
所以已抽 i+j 次,当前
坏类总权重 = s[0] - i(抽到坏就减);
好类总权重 = s[1] + j(抽到好就加);
当前总权重 = s[0] - i + s[1] + j
iv = 当前总权重 s[0]-i+s[1]+j 的模逆元;
从 f[i][j] 出发:
抽到坏:概率 (s[0]−i)/总权重,i+1;
抽到好:概率 (s[1]+j)/总权重,j+1。
这与之前的"确定性权重演变"思路一致,但状态少一维
完成 m 次抽取后,总抽取次数 = m,即 i+j=m。
e[0] = 坏类总权重的期望 = Σ 概率 × (s[0]−i);
e[1] = 好类总权重的期望 = Σ 概率 × (s[1]+i)。
注意 x 的循环边界 min(m, s[0]):抽到坏次数 i 不能超过坏类初始权重总和 s[0](权重减到 0 就不能再减)。这行 e[0] 用了 s[0]-i,所以 i 上限是 min(m,s[0]);e[1] 用的是第二维做 m-i
对每个元素 i:
它属类 a[i];
该类的期望总权重是 e[a[i]];
元素 i 在类内占比 = w[i] / s[a[i]](初始权重除以该类初始权重和);
所以元素 i 被抽中次数的期望 ≈ e[a[i]] × w[i] / s[a[i]],即 e[a[i]] * w[i] % mod * v[a[i]] % mod。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i=j; i<=k; ++i)
#define ll long long
using namespace std;

constexpr int N = 2e5+1, M = 3002, mod = 998244353;

ll ksm(ll b, int e) {
    ll s = 1;
    for (; e; e/=2, b=b*b%mod)
        (e&1) && ((s = s * b % mod));
    return s;
}

int n, m, a[N], w[N], s[2];
ll v[2], f[M][M], e[2];
int main() {
    fast;
    cin >> n >> m;
    rep(i,1,n) cin >> a[i];
    rep(i,1,n) { cin >> w[i]; s[a[i]] += w[i]; }
    //好类初始权重的逆元(用于最后比例)
    v[0] = ksm(s[0],mod-2), v[1] = ksm(s[1],mod-2); f[0][0] = 1;
    rep(i,0,min(m,s[0])) rep(j,0,m-i) {
        ll iv = ksm(s[0]-i+s[1]+j,mod-2);
        f[i+1][j] = (f[i+1][j]+f[i][j]*(s[0]-i)%mod*iv%mod)%mod;
        f[i][j+1] = (f[i][j+1]+f[i][j]*(s[1]+j)%mod*iv%mod)%mod;
    }
    rep(i,0,min(m,s[0])) e[0] = (e[0]+f[i][m-i]*(s[0]-i)%mod)%mod;
    rep(i,0,m) e[1] = (e[1]+f[m-i][i]*(s[1]+i)%mod)%mod;
    rep(i,1,n) cout << e[a[i]]*w[i]%mod*v[a[i]]%mod << '\n';
    return 0;
}