//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
M=32：位压缩需要 32 位 bitmask（int 32 位）。
读入字符串 s，转成数字数组 a[1..len]（数位DP上限的数字位）
枚举所有互质数对 (i,j)，1≤i<j≤9。
对每一组调用 dfs，累加结果，然后 memset(vis) 清空记忆化数组（因为状态带 c1,c2 但数组没这维）
x：当前处理到第几位（剩余位数）。
a1：乘 c1 后的进位。
a2：乘 c2 后的进位。
s1：位压缩状态——哪些"目标得数"已被 c1 侧产生。
s2：位压缩状态——哪些"目标得数"已被 c2 侧产生。
lim：与上限的比较状态（数位DP的 tight 标志），取值 0/1/2
x==0（所有位处理完）：
lim==2 或还有进位 a1/a2 → 非法，返回 0。
否则返回 s1 & s2 != 0——即必须有一类 lx 和一类 ly 都出现（两个集合有交集）才算一个合法数字
枚举当前位数字 i∈[0,9]。
nx = i*c1 + a1：当前位乘 c1 再加进位。
lx = nx % 10：个位（将成为 b1 对应位的新数位，进位 nx/10 传入下一位）。
同样对 c2 得 ny, ly
数位DP的 tight 状态机（0=严格小于, 1=等于, 2=严格大于），但因为这里两位同时判断，用的是 ly（c2 侧的个位）来跟上限比较。含义：lim 表示"当前构造的数与上限 S 的大小关系"，从高位向低位推。
lx 是 i·c1 的个位。若它正好是 c1 的某个倍数 lx = k·c1（1≤k≤4），则在 s1 里第 k-1 位打标记。
同样 ly 是 c2 倍数则标记 s2。
这样 s1 记录"c1 侧出现过的目标倍数 k"，s2 记录"c2 侧出现过的目标倍数 k"。最终条件 s1&s2 要求某个 k 在两侧都出现过
进位 nx/10, ny/10 传入下一位递归
枚举的是 i<j 的互质对（每对只一遍），ans*2 可能意图是补上 (j,i) 的有序对方向，但代码里实际上 DFS 内同时处理两列，数学上值得商榷——这里存在写法上的疑惑，若原题统计的是"无序对"或需除 2，可能需核对题意。我标注为待确认。
最后加上 t（= S 本身的数）——这通常在数位DP里是把"等于 S 的数"加上（因为数位DP统计的是 < S 的，需要额外 +1 或强制含等于），对应 [0,S] 闭区间含 S。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define int long long
using namespace std;

constexpr int N = 100, M = 32, mod = 998244353;
int gcd(int x, int y) { return y ? gcd(y,x%y) : x; }

int f[N+1][10][10][M][M][3], vis[N+1][10][10][M][M][3], c1, c2, a[N+5];
int dfs(int x, int a1, int a2, int s1, int s2, int lim) {
    if (!x) {
        if (lim == 2 || a1 || a2) return 0;
        return (bool)(s1&s2);
    }
    int &ret = f[x][a1][a2][s1][s2][lim];
    if (vis[x][a1][a2][s1][s2][lim]) return ret;
    vis[x][a1][a2][s1][s2][lim] = 1; ret = 0;
    for (int i = 0; i <= 9; i++) {
        int nx = i*c1+a1, ny = i*c2+a2, lx = nx%10, ly = ny%10, ni = 0;
        if (lim == 0) ni = ly > a[x] ? 2 : 0;
        if (lim == 1) ni = ly == a[x] ? 1 : ly < a[x] ? 0 : 2;
        if (lim == 2) ni = ly < a[x] ? 0 : 2;
        int n1 = s1, n2 = s2;
        if (lx && lx%c1 == 0 && lx/c1 <= 4) n1 |= 1<<(lx/c1-1);
        if (ly && ly%c2 == 0) n2 |= 1<<(ly/c2-1);
        (ret+=dfs(x-1,nx/10,ny/10,n1,n2,ni))%=mod;
    }
    return ret;
}

string s;
int len, ans, t;
signed main() {
    fast;
    cin >> s; len = s.size();
    rep(i,len) a[i] = s[i-1]-'0';
    rep(i,9) for (int j = i+1; j <= 9; j++) if (gcd(i,j) == 1) {
        c1 = i, c2 = j;
        (ans += dfs(len,0,0,0,0,1)) %= mod;
        memset(vis,0,sizeof(vis));
    }
    ans = ans*2ll%mod;
    rep(i,len) t = (t*10+a[i])%mod;
    cout << (ans+t)%mod;
    return 0;
}