//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
sum：所有 k[i] 之和。
n：科目/类目数。
k[i]：第 i 类需要准备的次数/容量。
now[i]：运行时副本。
v[N]：邻接表——v[x] 存若干 y，表示"在时间点 x 会涉及 y"。
读 n,m。
读 k[i] 并累加 sum（总需求量）。
读 m 条边 (x,y)，把 y 放入 v[x]（表示在时刻 x 消耗/考试科目 y）
判断在x 天/个时间单位内能否完成所有任务。

nx = x：剩余可用时间/空闲槽位。
ns = sum：还需要完成的总任务量。
now[i] = k[i]：复制各需求量。
l：某种计数（成功完成的事件数）。
从大到小反向遍历每个时间点 i = x .. 1：
先处理该时刻的任务：遍历 v[i] 里的每个 j，在 now[j] 和 nx 都还有余量时，把任务消耗掉——nx--、ns--、now[j]--。即"截止/发生在时刻 i 的任务必须在该时刻或之前执行"。
然后是自由槽位判断：if (nx >= i) nx--, l++。若剩余槽位足够到达时刻 i（即当前还剩的可用时间能"覆盖"到 i），就占用一个槽位并 l++。
判定条件 return l >= ns*2：
需要完成的自由安排任务数量满足某个下界（l 至少是剩余任务量 ns 的两倍关系)
二分上下界：l = sum，r = 2*sum。
因为最少也要 sum（每个需要至少一个单元），最多 2*sum 肯定可行（上界充足）。
标准二分：
mid 可行 → 答案更小方向找，r = mid。
不可行 → 答案更大，l = mid+1。
最终输出 l，即满足 check 的最小值。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
using namespace std;

constexpr int N = 1e4+5;

int sum, n, now[N], k[N];
vector<int> v[N];
bool check(int x) {
    int nx = x, ns = sum, l = 0;
    rep(i,n) now[i] = k[i];
    for (int i = x; i >= 1; i--) {
        for (int j : v[i]) while (now[j] && nx) nx--, ns--, now[j]--;
        if (nx >= i) nx--, l++;
    }
    return l >= ns*2;
}

int m;
int main() {
    fast;
    cin >> n >> m;
    rep(i,n) { cin >> k[i]; sum += k[i]; }
    rep(i,m) { int x, y; cin >> x >> y; v[x].push_back(y); }
    int l = sum, r = sum<<1;
    while (l < r) {
        int mid = (l+r)>>1;
        if (check(mid)) r = mid; else l = mid+1;
    }
    cout << l;
    return 0;
}