//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
f[i][len] 表示从位置 i 之后（可能以 i 开头的后缀）能构成的不同、长度为 len 的子序列个数。

初始化：f[i][1] = 1，每个位置到结尾构成长度 1 的子序列至少 1 个（字符本身）。
递推：f[i][len] += f[j][len-1]，从 i 后面每个不重复字符 j 出发，接上从 j 开始构成长度 len-1 的子序列。
用 v[] 标记已出现的字符做去重（同样字符只能作为开头一次），避免重复计数。
每步 min(…, k) 截断，防止数值过大溢出。
f[0][len] 就是全串不同子序列中长度为 len 的数量
从 i = n 到 0 递减，即按长度从长到短（长度为 n-i）。
sum = f[0][i+1]：当前长度子序列数量。
若 k > sum：全部取走，k -= sum，价值累加 (n-i)*sum（长度 n-i × 数量）。
否则取 k 个（价值 (n-i)*k），k=0 结束。
如果所有子序列全取完仍不够 k（k>0），无解输出 -1；否则输出最小总价值 ans
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=0;i<=n;i++)
#define ll long long
using namespace std;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
constexpr int N = 200;

int n;
ll k, f[N][N], ans;
char s[N];
bool v[30];
int main() {
    fast;
    n = rd(); k = rd(); scanf("%s", s+1);
    rep(i,n) f[i][1] = 1;
    for (int len = 2; len <= n+1; len++) rep(i,n) {
        memset(v,0,sizeof(v));
        for (int j = i+1; j <= n; j++) if (!v[s[j]-'a']) {
            v[s[j]-'a'] = 1;
            f[i][len] += f[j][len-1];
            f[i][len] = min(f[i][len], k);
        }
    }
    for (int i = n; i >= 0; i--) {
        ll sum = f[0][i+1];
        memset(v,0,sizeof(v));
        if (k > sum) { k -= sum; ans += (n-i)*sum; }
        else { ans += (n-i)*k; k = 0; }
    }
    if (k > 0) { cout << "-1\n"; return 0; }
    cout << ans << '\n';
    return 0;
}