//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
N：数字字符串最大长度。
M=114：足够大的桶，给 b 用（实际只用 b[1..9]，因为数字只有 1-9，0 不参与映射）。
a[i]：存第 i 位数字的整数值。
c[i]：读入用的字符数组。
b[x]：数字 x 替换成的值
读入数字字符串长度 n，逐字符读入 c[i]，并转成整数值 a[i] = c[i]-'0'
读入 9 个映射值 b[1]..b[9]（分别对应数字 1–9 的替换目标）
初始化 l = n+1（默认没有合适起点，即不替换）。
从头往后扫，找第一个满足 b[a[i]] > a[i]（映射值严格大于原数字）的位置，作为区间起点 l。
⚠️ 用 > 而不是 >=，是为了让替换后的数字严格变大才开始区间（等值替换无意义，可被跳过）
从 l 开始向后遍历：
若 b[a[i]] >= a[i]（映射值不小于原值），就替换：a[i] = b[a[i]]。
一旦遇到 b[a[i]] < a[i]（映射变小），立即 break 停止——即区间到此为止，后面不再替换。
这样保证：替换发生的是一段从 l 开始的、连续的区间，且区间内每个位置替换后不小于原值，区间用尽到第一个"变小"的位置后结束。
⚠️ 注意这里 l 处用的是 >（出发），而区间内用 >=（继续）。若 l=n+1，循环体不执行，整个串不改
逐位输出替换后（或未替换）的数字串
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 2e5+5, M = 114;
int n, a[N], b[M];
char c[N];
int main() {
    fast;
    cin >> n;
    rep(i,n) { cin >> c[i]; a[i] = c[i] - '0'; }
    rep(i,9) cin >> b[i];
    int l = n+1;
    rep(i,n) if (b[a[i]] > a[i]) { l = i; break; }
    for (int i = l; i <= n; i++) { if (b[a[i]] >= a[i]) a[i] = b[a[i]]; else break; }
    rep(i,n) cout << a[i];
    return 0;
}