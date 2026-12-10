//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
在本地编译（定义了 local）时用，用于对拍/自测：
init() 读入真实边，预处理全源距离 dis[i][j]。
qry() 模拟评测机：对 d 计算答案向量。
这段不影响交互逻辑，只是方便本地验证。
输出 ? d1 d2 ... dn 询问，endl 刷新缓冲区（交互必须）。
读回 n 个 0/1 作为答案向量。
fast（close sync）+ endl 保证及时刷新输出、评测机才能返回
状态 (l, r, A, B)：A 是"已确定在区间内的锚点集"，B 是待确定位置的点集，要确定 B 中每个点的深度（到根的距离）落在 [l,r] 的哪一半。
用两次 decide 询问把 B 拆成：
C：深度 ∈ [l+1, mid]（左半）→ 若左半只有一个深度 l+1==mid 则直接确定，否则进入递归 (l,mid,A,C);
D：深度 = mid+1（右半下界，确切深度，直接赋值）；
E：深度 ∈ [mid+2, r]（右半剩余）→ 若 mid+2>=r 只到下界直接确定，否则递归 (mid+1,r,D,E)。
od∈{0,1} 奇偶分组：用两次独立向量 zl/zr 同时问多组不互相干扰的区间（把不同区间的信号分开到不同位置），分奇偶是为了让同一轮中不同区间的查询互不冲突，从而并行化减少询问次数。
效果：二分地把每个点锁定到确切深度 dep[i]（以点 1 为根，dep[1]=1）。每个深度对 log2(n) 级别，总询问次数 O(n log n)
把点按 dep % 3 分成 3 类 vd[0]/vd[1]/vd[2]。
关键性质：父亲与儿子的深度差为 1，所以 dep[父亲] % 3 = (dep[儿子] % 3 + 2) % 3，即 x = (r+1) % 3——父亲必在下一类。这样同一问题里父子不会在同一类，可安全用同一查询向量。
对每个位 d：把"深度类 r 中第 d 位为 1"的点设为查询源（在 z 对应位置给一个距离信号），询问后，读回的答案里第 d 位为 1 的 x 类点，其父亲第 d 位也为 1 → fa[i] |= 1<<d。
逐位累加后 fa[i] 就是每个点的父亲编号
输出 !，然后 n-1 条边 fa[i] i（每个非根点连向它的父亲）。交互结束。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i=j; i<=k; ++i)
#define vi vector<int>
#define vt vector<tuple<int,int,vi,vi>>
using namespace std;

constexpr int N = 1003;

int n;
namespace Ju {
    vi G[N];
    int dis[N][N];
    void dfs(int u, int pre, int *dis) {
        for (auto v : G[u]) if (v != pre) {
            dis[v] = dis[u] + 1;
            dfs(v, u, dis);
        }
    }
    void init() {
        rep(i,2,n) { int u, v; cin >> u >> v; G[u].emplace_back(v); G[v].emplace_back(u); }
        rep(i,1,n) dfs(i,0,dis[i]);
    }
    vi qry(vi d) {
        vi a(n,0);
        rep(i,1,n) rep(j,1,n) if (i != j && dis[i][j] <= d[j-1]) {
            a[i-1] = 1; break;
        }
        return a;
    }
}

vi ask(vi d) {
    cout << "? ";
    for (auto x : d) cout << x << ' ';
    cout << endl;
    #ifdef local
    return Ju::qry(d);
    #else
    vi a(n,0);
    for (auto &x : a) { char c; cin >> c; x = c == '1'; }
    return a;
    #endif
}

int dep[N];
void solve(vt d) {
    vt nxt;
    rep(od,0,1) {
        vi zl(n,0), zr(n,0);
        for (int i = od; i < d.size(); i += 2) {
            auto [l,r,A,B] = d[i];
            assert(l+1 < r);
            int mid = (l+r)>>1;
            for (auto x : A) { zl[x-1] = mid-l; zr[x-1] = mid+1-l; }
        }
        vi tl = ask(zl), tr = ask(zr);
        for (int i = od; i < d.size(); i += 2) {
            auto [l,r,A,B] = d[i];
            int mid = (l+r)>>1;
            vi C, D, E;
            for (auto x : B) {
                if (tl[x-1]) C.emplace_back(x);
                else if (tr[x-1]) D.emplace_back(x);
                else E.emplace_back(x);
            }
            if (l+1 == mid) { for (auto x : C) dep[x] = l+1; }
            else nxt.emplace_back(l,mid,A,C);
            for (auto x : D) dep[x] = mid+1;
            if (mid + 2 >= r) { for (auto x : E) dep[x] = r; }
            else nxt.emplace_back(mid+1,r,D,E);
        }
    }
    ranges::sort(nxt);
    if (nxt.empty()) return;
    solve(nxt);
}
bool bit(int s, int k) { return s>>k&1; }
vi vd[N];
int fa[N];
int main() {
    fast;
    cin >> n;
    if (n == 2) { cout << "!\n1 2"; return 0; }
    #ifdef local
    Ju::init();
    #endif
    dep[1] = 1;
    {
        vi A{1}, B;
        rep(i,2,n) B.emplace_back(i);
        solve({make_tuple(1,n,A,B)});
    }
    rep(i,1,n) vd[dep[i]%3].emplace_back(i);
    rep(r,0,2) {
        int x = (r+1)%3;
        rep(d,0,__lg(n)) {
            vi z(n);
            for (auto i : vd[r]) if (bit(i,d)) z[i-1] = 1;
            vi t = ask(z);
            for (auto i : vd[x]) if (t[i-1]) fa[i] |= 1<<d;
        }
    }
    cout << "!\n";
    rep(i,2,n) cout << fa[i] << ' ' << i << '\n';
    return 0;
}