//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
nxt[i]：读入的"下一个/后继线索"。其中可能有值可能是 -1（需要补全）。
lb[i]：i 所属"左界/最左可达祖"。
a[i]：要构造排列（输出 1..n 的排列，每个位置给一个值）。
st[]：单调栈，用于补全 -1 并验证合法性。
dfs：给 a 赋值
读 n 和 nxt 数组。top 维护一个单调栈，栈顶 st[top] 记录当前"有效边界下标"（初始 st[1]=n+1 作为哨兵）。
对每个 i：
先 while (st[top] <= i) top--：弹出所有 ≤ i 的栈顶（因为 i 已前进，这些下标不再作为后续边界）。
若 nxt[i] == -1：填入栈顶值 st[top]（补全 —— 用当前最近的合法后继）。
否则：校验合法性
nxt[i] > st[top] → 非法，输出 -1（因为后继比当前边界还大即破坏了单调）。
nxt[i] < st[top] → 压栈 st[++top] = nxt[i]，扩大边界
初始化 lb[i]=i（每个位置自成一棵）。
遍历时，把 lb[nxt[i]] 更新为 min(lb[nxt[i]], lb[i])。
效果：沿着 nxt 关系把下标"向上合并"，lb[i] 表示 i（经 nxt 链）能到达的最小左边界下标——本质是并查集"最左可达祖"（不带路径压缩，仅按链直接取 min）
dfs(l, r, mv)：处理区间 [l,r]，mv 是起始值（从 mv 开始递增赋值）。
从右往左遍历 i：
若 nxt[i] != nxt[r]（i 与右端 r 的后继不同，属于不同子树/不同链）→ 递归 dfs(lb[i], i, x)，并把 x 加 (i-lb[i]+1)，跳 i = lb[i]（处理完整棵左子树后越过它）。
否则 nxt[i] == nxt[r]（同一链/同一棵子树），收集进 v。
最后对 v 中的每个下标按 从大到小→递增顺序 赋 ++x

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
using namespace std;

constexpr int N = 5e5+5;

int nxt[N], lb[N], a[N];
void dfs(int l, int r, int mv) {
    int x = mv;
    vector<int> v;
    for (int i = r; i >= l; i--) {
        if (nxt[i] != nxt[r]) dfs(lb[i],i,x), x += i-lb[i]+1, i = lb[i];
        else v.push_back(i);
    }
    for (int i : v) a[i] = ++x;
}

int n, st[N];
void solve() {
    cin >> n;
    rep(i,n) cin >> nxt[i];
    int top = 1; st[1] = n+1;
    rep(i,n) {
        while (st[top] <= i) top--;
        if (nxt[i] == -1) nxt[i] = st[top];
        else {
            if (nxt[i] > st[top]) { cout << "-1\n"; return; }
            if (nxt[i] < st[top]) st[++top] = nxt[i];
        }
    }
    rep(i,n) lb[i] = i;
    rep(i,n) lb[nxt[i]] = min(lb[nxt[i]],lb[i]);
    dfs(1,n,0);
    rep(i,n) cout << a[i] << ' ';
    cout << '\n';
}


int main() {
    fast;
    int T; cin >> T;
    while (T--) solve();
    return 0;
}