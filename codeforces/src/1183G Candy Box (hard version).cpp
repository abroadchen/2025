//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
p[x].first = 主题 x 的总题数。
p[x].second = 主题 x 中"难题"（y=1）的数量
对每个主题按 (first, second) 升序排序
逐轮考虑，i 从大到小（本轮需要 i 道不同主题的题）：
while：把题数 ≥ i 的主题的"难题数"（p[k].second）压入小根堆 q（priority_queue<int, vector<int>, less<>> 是大根堆！注意这里 less<> 是最大堆，即堆顶是最大值）。
等等——less<> 默认在 priority_queue 中构造的是大根堆（最大堆）‍，所以 q.top() 返回的是压入堆中的最大值。
若堆非空：a2 += i（这一轮成功覆盖 i 道），a1 += max(0, i - q.top())（若堆顶的最大难题数 < i，则缺口即需要补充数），然后 q.pop()
less<>（默认模板参数）是最大堆，q.top() 是最大值。所以它是每次取难题数最多的主题来"抵消"需要的扣分，这是一种贪心优化
输出 a2（最多覆盖的题目数）和 a2 - a1（扣掉需要补充的最少数量后的结果）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
#define ii pair<int,int>
using namespace std;

constexpr int N = 2e5+10;

priority_queue<int, vector<int>, less<>> q;
ii p[N];
int n, k, a1, a2;
void solve() {
    while (!q.empty()) q.pop();
    rep(i,n) { p[i].first = 0; p[i].second = 0; }
    cin >> n; k = n;
    rep(i,n) {
        int x, y; cin >> x >> y; p[x].first++;
        if (y == 1) p[x].second++;
    }
    sort(p+1,p+n+1);
    a1 = 0, a2 = 0;
    for (int i = n; i >= 1; --i) {
        while (k > 0 && p[k].first >= i) { q.push(p[k].second); k--; }
        if (!q.empty()) { a2 += i; a1 += max(0,i-q.top()); q.pop(); }
    }
    cout << a2 << ' ' << a2-a1 << '\n';
}

int main() {
    fast;
    int T; cin >> T;
    while (T--) solve();
    return 0;
}