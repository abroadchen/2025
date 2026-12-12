//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
p 是一个排列(双射)。这其实等价于:对每个 i,要确定 p[i],使得 {p[i]^a[i]} 恰好重排为 0..2^n-1。
a[i] ^ (p[i]^a[i]) = p[i]
随机化 + 冲突重排(augmenting 类似轮流) 的贪心构造。
维护 pre[to]:位置 to 当前匹配的 u;p:最终排列。
每次随机挑一个未处理节点 u 和一个边 (w.first, w.second),试图把 u 放到 p[w.first],即使 u ^ a[w.first] = to 的目标位置已被占,就触发一个小型交替重排链,直到找到空位。
用随机化避免局部死锁;失败(cnt ≥ n,疑似死循环)返回 0,由外层 while(1) 无限重试

如果直接 erase(g.begin()+i) 删除中间的随机元素,vector 需要把后面的所有元素整体前移,时间复杂度 O(n);
而交换到末尾再 pop_back() 只需要 O(1),不影响其余元素顺序的语义(反正我们要的是"随机取一个",顺序无关紧要)。
这是一个非常常见的"从序列中均匀随机取一个并移除"的高效写法
先从 g(待分配点点集合)中随机取出一个 u;
从 h(边候选集合)中随机取出一个 w。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<n; i++)
#define ii pair<int, int>
using namespace std;

constexpr int N = 5010;//2^12 = 4096,够用

vector<ii> h;//"边"候选集合 (u, a[u])
vector<int> g;//尚未分配 p 的点集合
int n, pre[N], a[N], t[N], p[N];
ii tr[N];//tr[to] 记录 (u, w) 这个匹配边
int solve() {
    h.clear(); g.clear();
    rep(i,n) { pre[i] = -1; tr[i] = {0,0}; g.push_back(i); h.emplace_back(i,a[i]); }
    while (!h.empty()) {//随机选一个待分配点 u,随机选一个边 (w.first, w.second)
        int i = rand()%g.size(), j = rand()%h.size();
        swap(g[i],g[g.size()-1]); swap(h[j],h[h.size()-1]);
        int u = g.back(); g.pop_back(); t[u] = 1;//u 标记已处理
        auto w = h.back(); h.pop_back(); p[w.first] = u;//把 u 赋给 p[w.first]
        int to = u^w.second, cnt = 0;
        while (pre[to] >= 0) {//to 已被占用 → 冲突,需"重排管"
            int tmp = pre[to]; h.push_back(tr[to]); pre[to] = u; tr[to] = w;//释放原来的匹配边
            int k = rand()%h.size(); swap(h[k],h[h.size()-1]);//重新随机选边
            w = h.back(); h.pop_back(); p[w.first] = tmp; to = tmp^w.second; u = tmp; ++cnt;
            if (cnt >= n) return 0;//死循环保护 → 失败重试
        }
        pre[to] = u; tr[to] = w;
    }
    return 1;
}

int ans;
int main() {
    fast;
    srand(time(NULL));
    cin >> n; n = 1<<n;
    rep(i,n) cin >> a[i], ans ^= a[i];
    if (ans) { cout << "Fou\n"; return 0; }//必要条件:所有 a[i] 的异或必须为 0
    while (1) if (solve()) break;//无限重试直到成功
    cout << "Shi\n";
    rep(i,n) cout << p[i] << ' ';// 输出排列 p
    cout << '\n';
    rep(i,n) cout << (p[i]^a[i]) << ' ';//输出 p^a(应为 0..n-1 排列)
    return 0;
}