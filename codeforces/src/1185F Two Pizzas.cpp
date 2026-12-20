//
// Created by Psy.C on 2026/12/20.
//

/**
真正学会的起点..
st[i]：第 i 位顾客的所需配菜掩码。
t[mask]：有多少顾客掩码等于 mask（桶统计）。
mx[mask], mn[mask]：套餐配菜集合恰好为 mask 的套餐中，最便宜（mx）和第二便宜（mn）的套餐编号（以 w 排序）。
num[mask]：能被套餐覆盖的顾客数（覆盖子集统计）。
w[i], c[i]：套餐 i 的价格、其配菜掩码。
a, b：答案选的两个套餐编号；ans：最大覆盖顾客数
rep(i,n) 从 1 到 n；st[i] 累加得到该顾客的完整需求掩码；t[st[i]]++ 做桶计数
对每个套餐，计算其配菜掩码 c[i]。
在同一掩码 mask 内维护：
价格最便宜的套餐 → mx[mask]；
价格第二便宜的 → mn[mask]。
比较时用 w[mx[..]]（价格），保证买到该 mask 时能取到最便宜的两个
遍历所有掩码对 (i,j)，若 (i&j)==j（即 j 是 i 的子集），则套餐掩码为 i 时它能满足需求为 j 的顾客 → num[i] 累加 t[j]。
结果：num[mask] = 使用一个掩码为 mask 的套餐能覆盖的顾客总数
两个套餐掩码分别为 i、j，其联合覆盖能力 = 掩码 i|j（并集）能覆盖的顾客数 num[i|j]。
两种情况：
num[i|j] > ans：发现更多顾客 → 无条件更新 ans，并选该对（用该 mask 下最便宜的套餐，即 mx[i], mx[j]；同一个 mask 用 mx[i], mn[i]）。
num[i|j] == ans：覆盖数并列最优 → 比价格，选总价更低的一对。
if (mx[i] && mn[i])：保证两个套餐都存在（mask 非空）。if (mx[i] && mx[j]) 同理。
细节：a==b 表示选的是同一个套餐（用于 i==j 场景，即同一配菜集合选两个最便宜的套餐）；num[i|j] 依赖子集计数，所以 i|j 充分刻画联合覆盖
输出所选的两个套餐编号。
*/
#include <bits/stdc++.h>
#define rep(i,n) for (int i = 1; i <= n; i++)
#define r0(i,n) for (int i = 0; i <= n; i++)
#define ll long long
using namespace std;

constexpr int N = 1e5+10, M = 2048;
constexpr ll inf = 1e15;

int n, m, st[N], t[N], mx[M], mn[M], num[N], a, b;
ll w[N], c[N], ans;
int main() {
    scanf("%d%d",&n,&m);
    rep(i,n) {
        int x, y; scanf("%d",&x);
        rep(j,x) scanf("%d",&y), st[i] |= 1<<(y-1);
        t[st[i]]++;
    }
    w[0] = inf;
    rep(i,m) {
        int x, y; scanf("%d",&w[i]); scanf("%d",&x);
        rep(j,x) scanf("%d",&y), c[i] |= 1<<(y-1);
        if (w[i] < w[mx[c[i]]]) mn[c[i]] = mx[c[i]], mx[c[i]] = i;
        else if (w[i] < w[mn[c[i]]]) mn[c[i]] = i;
    }
    int tot = (1<<9)-1;
    r0(i,tot) r0(j,tot) if ((i&j) == j) num[i] += t[j];
    r0(i,tot) r0(j,tot) {
        if (num[i|j] == ans) {
            if (i == j) {
                if (w[mx[i]]+w[mn[i]] < w[a]+w[b]) a = mx[i], b = mn[i];
            } else {
                if (w[mx[i]]+w[mx[j]] < w[a]+w[b]) a = mx[i], b = mx[j];
            }
        } else if (num[i|j] > ans) {
            if (i == j) {
                if (mx[i] && mn[i]) { a = mx[i]; b = mn[i]; ans = num[i|j]; }
            } else {
                if (mx[i] && mx[j]) { a = mx[i]; b = mx[j]; ans = num[i|j]; }
            }
        }
    }
    printf("%d %d\n",a,b);
    return 0;
}