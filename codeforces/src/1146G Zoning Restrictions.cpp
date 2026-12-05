//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
n：划分的区间长度（好像有 N≤60 的规模限制，说明 n 很小，适合 O(n³·h) 区间 DP）。
h：高度上限（每个数/段的高度不超过 h）。
m：约束条数，每条约束有 L,R（区间范围）、x（上限）、c（代价/惩罚）。
id[]：用于按 x 排序的索引数组。
dp[L][R][i]：区间 [L,R] 内，最大高度为 i 时的最优值。
vector<int> G：临时存放当前需要计入的约束
先把约束按 x 降序排好（cnt 从大往小扫）。
对每个单点 i，收集所有区间 [i,i] 的约束。
枚举高度 j：收益是 j*j，惩罚是所有 x<j 的约束的 c（因为它们要求高度不超过 x）。
用 dp[i][i][j] = max(dp[i][i][j], dp[i][i][j-1]) 保证dp 随 j 单调不降——这是后面区间合并正确性的关键（允许某区间实际高度低于上限）
枚举分隔点 k：把 [l,r] 拆成左子区间 [l,k-1]、右子区间 [k+1,r]，加上位置 k 本身。
收集横跨 k 且处于 [l,r] 内的约束：这些约束只有 k 点能"吸收"它们的代价（因为左右子区间已分别封闭处理）。
枚举共同高度上限 i，代价 = i*i 减去所有 x<i 的约束惩罚。
转移：dp[l][r][i] = max(dp[l][k-1][i]+dp[k+1][r][i]+i*i-tot)。
每轮结束后再做前缀最大，保证 dp[l][r][i] 关于 i 单调
输出"整个区间 [1,n]、最大高度不超过 h"的最优值

cnt 是当前正在检查的约束在 G 里的下标，从 G.size()-1（最大）往 0 递减。
x[G[cnt]] 是这条约束的高度上限。
由于 G 里的约束已按 x 降序排好（sort ... return x[a] > x[b]），所以越往左（cnt 越小）x 也越小。
条件是 j > x[G[cnt]]：当前枚举的高度 j 大于这条约束的高度上限 x，说明这条约束被违反（要求高度不超过 x，但你设了更高的 j）。
一旦满足条件，就：把这条约束的代价 c 加到 tot（被违反就要付惩罚），然后 cnt-- 继续看下一条（x 更小的约束，也必然是 j > x，同样违反，直到遇到 j <= x 才停）

L[id[j]]：第 j' 条约束（经过 id 排序后，其实这个循环用的是原始下标 id[j]）的左端点 L。
R[id[j]]：该约束的右端点。
L[id[j]]==i && R[id[j]]==i：意味着这组约束的区间恰好就是 [i,i]——也就是"完全只覆盖这一个点 i"的约束
*/
#include <bits/stdc++.h>
#define rep(i,n) for (int i=1; i<=(n); i++)
using namespace std;

constexpr int N = 60;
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

int n, h, m, L[N], R[N], x[N], c[N], id[N], dp[N][N][N];
vector<int> G;
int main() {
    n = rd(), h = rd(), m = rd();
    rep(i,m) L[i] = rd(), R[i] = rd(), x[i] = rd(), c[i] = rd(), id[i] = i;
    sort(id+1,id+m+1,[](int a,int b) { return x[a] > x[b]; });
    rep(i,n) {
        G.clear();
        rep(j,m) if (L[id[j]]==i && R[id[j]]==i) G.push_back(id[j]);
        int tot = 0, cnt = (int)G.size()-1;
        for (int j = 0; j <= h; j++) {
            while (cnt >= 0 && j > x[G[cnt]]) tot += c[G[cnt]], cnt--;
            dp[i][i][j] = j*j - tot;
            if (j > 0) dp[i][i][j] = max(dp[i][i][j], dp[i][i][j-1]);
        }
    }
    for (int len = 2; len <= n; len++) rep(l,n-len+1) {
        int r = l+len-1;
        for (int k = l; k <= r; k++) {
            G.clear();
            rep(j,m) if (L[id[j]]>=l&&r>=R[id[j]]&&L[id[j]]<=k&&R[id[j]]>=k) G.emplace_back(id[j]);
            int tot = 0, cnt = (int)G.size()-1;
            for (int i = 0; i <= h; i++) {
                while (cnt >= 0 && i > x[G[cnt]]) tot += c[G[cnt]], cnt--;
                dp[l][r][i] = max(dp[l][r][i],dp[l][k-1][i]+dp[k+1][r][i]+i*i-tot);
            }
        }
        rep(i,h) dp[l][r][i] = max(dp[l][r][i],dp[l][r][i-1]);
    }
    write(dp[1][n][h]), putchar('\n');
    return 0;
}