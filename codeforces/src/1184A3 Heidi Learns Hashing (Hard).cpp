//
// Created by Psy.C on 2026/12/18.
//

/**
真正学会的起点..
欧拉线性筛，求出 [2, N] 的所有质数，存进 pr[]。ispr[x]=1 表示 x 是合数，ispr[x]=0 表示质数。注意 ispr[0]、ispr[1] 初始为 0 但并非质数，代码里 i 从 2 开始，且后面用 !ispr[p] 判断时隐含从质数中挑
这是随机化求模数 + 原根的核心：
(1) 对两个字符串的差值 c[i] = s1[i]-s2[i]，按模 d 聚合成系数 a[j] = Σ c[i] (i ≡ j mod d)。这是把问题转成多项式求根：考虑多项式 。
(2) 枚举候选质数 mod（满足 mod = p+1 且 ispr[p+1]==0，即 mod-1 是质数的情形，且要求 p ≡ 0 (mod d)，即 mod ≡ 1 (mod d)）——这类质数是让  幂运算形成循环群的合适模数。
用随机  作为模 mod 的元素，测试 （保证 r 是"良序"的阶进而可枚举 d个不同点）。
对 （每次 r = r*r0 后一个取幂）代入多项式求值 res；若某处 res == 0，说明找到了 root，输出 mod（模数）和 r（那个密钥），exit(0)。
若d个点都不为零，break 重新随机/枚举下一个 mod。
这就是随机化多项式求根法：在一个模 m（质数）下，随机取点验证多项式是否在该点取 0，从而反推出"加密模数"和密钥
输入 n、m 和两个字符串；
c[i] = s1[i]-s2[i] 字符差值；
对每个质数 d（从 3 开始），调用 solve(d,…) 尝试求解
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<=n; i++)
#define ll long long
using namespace std;

constexpr int N = 1e6+5, M = 1e5+5;

bool ispr[N];
int pr[N], cnt;
void init() {
    for (int i = 2; i <= N; i++) {
        if (!ispr[i]) pr[++cnt] = i;
        for (int j = 1; j <= cnt && i*pr[j] <= N; j++) {
            ispr[i*pr[j]] = 1;
            if (i%pr[j] == 0) break;
        }
    }
}

ll ksm(ll b, ll n, ll p) {
    b %= p;
    ll res = 1;
    while (n) {
        if (n&1) (res*=b)%=p;
        (b*=b)%=p;
        n>>=1;
    }
    return res;
}

int a[M], c[M];
mt19937 rnd(time(0));
void solve(int d, int n, int m) {
    rep(i,d-1) a[i] = 0;
    rep(i,n-1) a[i%d] += c[i];
    for (int p = m/d*d+d; p < N; p += d) {
        if (ispr[p+1]) continue;
        int mod = p+1, r, r0;
        while (1) {
            r = rnd()%(mod-2)+1;
            if (ksm(r,p/d,mod) != 1) {
                r0 = ksm(r,p/d,mod), r = r0;
                for (int i = 1; i <= d; i++) {
                    int res = 0, x = 1;
                    rep(j,d-1) (res+=1ll*a[j]*x%mod)%=mod, x=1ll*x*r%mod;
                    if (!res) { cout << mod << ' ' << r << '\n'; exit(0); }
                    r = 1ll*r*r0%mod;
                }
                break;
            }
        }
    }
}

char s1[M], s2[M];
int main() {
    fast;
    init();
    int n, m; cin >> n >> m >> s1 >> s2;
    rep(i,n-1) c[i] = s1[i] - s2[i];
    for (int i = 3; i <= N-5; i++)
        if (!ispr[i]) solve(i,n,m);
    return 0;
}