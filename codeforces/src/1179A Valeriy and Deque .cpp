//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
cnt 记录已执行的操作次数。
每轮：取队首 a,b → a=max, b=min 存入 ans[cnt] → 大的前插，小的后插。
注意 ans 存储的是 (mx=a, mn=b)，即 (较大值, 较小值)。
持续执行 init()，直到队首就是全局最大值 mx。
此时 cnt = 前若干次操作的次数（这些是"非循环"的前缀部分，ans[1..cnt] 已存好）。
q.pop_front()：把 mx 移出队首。
因为 mx 已经到队首，之后每一轮都是 mx 与当前队首比较，mx 必胜留队首，把另一个放到队尾。
于是连续 pop n-1 次，记录 res[i] = (mx, 当前队首)。
由于只剩 n-1 个元素（去掉 mx 后）轮流从队首到队尾循环，所以这 n-1 个结果是周期为 n-1 的循环节
每个查询给出"第 p 次操作的比较结果"。
如果 p ≤ cnt：属于"前缀"阶段，直接查 ans[p]。
否则：属于"循环"阶段，把 p 映射到循环节下标：
cnt 是前缀已用的次数，p-cnt 是从前缀结束后数第几轮，再减 1 转成 0 基下标，再对 n-1 取模 → res[len % (n-1)]。
len = p-cnt-1，例如 p = cnt+1（前缀后的第 1 轮）→ len=0 → res[0]，正确对应循环节第一项
第一步，入队并找 mx。
第二步，模拟直到最大值在队首（前缀 ans），移走 mx。
第三步，n-1 次构造循环节 res。
第四步，O(1) 回答每个查询。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
#define int long long
using namespace std;

constexpr int N = 1e5+5;
struct node { int mx, mn; } ans[N], res[N];

int a, b, cnt;
deque<int> q;
void init() {
    a = q.front(); q.pop_front();
    b = q.front(); q.pop_front();
    ans[++cnt].mx = a; ans[cnt].mn = b;
    q.push_front(max(a,b)); q.push_back(min(a,b));
}

int n, m, mx;
signed main() {
    fast;
    cin >> n >> m;
    rep(i,n) { int x; cin >> x; mx = max(x,mx); q.push_back(x); }
    while (q.front() != mx) init();
    q.pop_front();
    for (int i = 0; i < n-1; i++) {
        res[i].mx = mx; res[i].mn = q.front(); q.pop_front();
    }
    rep(i,m) {
        int p; cin >> p;
        if (p <= cnt) cout << ans[p].mx << ' ' << ans[p].mn << '\n';
        else {
            int len = p-cnt-1;
            cout << res[len%(n-1)].mx << ' ' << res[len%(n-1)].mn << '\n';
        }
    }
    return 0;
}