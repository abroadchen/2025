//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
get(x,t) = 直线 x 在时刻 t 的值 a_x·t + b_x。t 可为二分点 x，可为 0
对每个左点 i，考虑所有 0 时刻值 ≤ 该左点的直线，取其 x 时刻最大值 mx。
在右直线中二分得到 ≤mx 的数量 w，累加 p[w]。
后缀累加后，检查 p[i] ≥ n-i+1——这是 Hall 型匹配可行条件（贪心 + 排序判断是否能让每个左点匹配到足够多右点）。
若某处违反 → 二分值 x 不可行 → check 返回 0。
check 用来二分最小可行时刻 ans。它本身不含费用，只判可行
加有向边 a→b，容量 c，费用 d；同时加容量 0、费用 -d 的反向边（用于退流）
标准 SPFA 版最小费用流：dis 最小费用，pre 记录前驱边，inc 记录路径可增广流，vis 处理负环松弛
沿 pre 链回退更新容量（pre[i]^1 得到反向边），累计总流量与总费用
建图骨架：S=0 到 T=4n+1。

S→i(左点) 容量1费用0；i+n(右点)→T 容量1费用0。
用 n*2+1 .. n*3 与 n*3+1 .. n*4 两组后缀阶梯链（容量 inf，费用0），实现"多个排序点可共享同一流量路径"的优化建图，等价于把 upper_bound 得到的区间匹配压缩成前缀连边。
排序点连接：两组排序链各自连接到排序后的右点 id3[i].second / id4[i].second。

三类匹配边（费用 1 / 2）‍：

i → n*2+w（费用1）：左点 i 在此 x 时刻的可行范围内。
i → n*3+w（费用1）：左点 i 在 0 时刻的可行范围。
i → n*2+w（费用2）：复刻 check 的判定逻辑（取 0 时刻 ≤ 左点、x 时刻最大值后在右点二分），用作另加的第二类（较贵的）匹配。
跑费用流：要求满流 n（每个左点都匹配一个右点），输出总最小费用 cost。

整体建模：通过不同费用（1/2）区分"较优"与"较次"的匹配方式，费用流求出在保证 n 对全匹配下的最小费用。
先二分出最小可行时刻 ans（用 check），无解输出 -1；有解则输出 ans 和该时刻下的最小匹配费用（solve(ans)）。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i=j; i<=k; ++i)
#define ll long long
using namespace std;

constexpr int N = 2205, M = 9*N, inf = 1e9;
constexpr ll INF = 1e18;

ll a[N<<1], b[N<<1];
ll get(int x, ll t) { return a[x]*t + b[x]; }

int p[N<<1], id1[N<<1], n;
ll id2[N<<1];
bool check(int x) {
    memset(p,0,sizeof(p));
    rep(i,1,n<<1) id1[i] = i;
    rep(i,n+1,n<<1) id2[i-n] = get(i,x);
    sort(id1+1,id1+(n<<1)+1,[&](int a, int b) {
        return get(a,x) < get(b,x);
    });
    sort(id2+1,id2+n+1);
    rep(i,1,n) {
        ll mx = 0;
        rep(j,1,n<<1) if (get(j,0) <= get(i,0))//取满足"0 时刻 <= 左点"的直线
            mx = max(mx,get(j,x));//在 x 时刻的最大值
        int w = upper_bound(id2+1,id2+n+1,mx)-id2-1;//在右直线里数满足条件的个数
        p[w]++;
    }
    for (int i = n; i >= 1; i--) p[i] += p[i+1];//后缀"至少这么多"计数
    rep(i,1,n) if (p[i] < n-i+1) return 0;//Hall 条件违反 → 无解
    return 1;
}

int h[N<<2], e[M<<1], nxt[M<<1], cnt, f[M<<1], w[M<<1];
void add(int a, int b, int c, int d) {
    e[cnt] = b, f[cnt] = c, w[cnt] = d, nxt[cnt] = h[a], h[a] = cnt++;
    e[cnt] = a, f[cnt] = 0, w[cnt] = -d, nxt[cnt] = h[b], h[b] = cnt++;
}

int S, T, inc[N<<2], pre[N<<2];
bool vis[N<<2];
ll dis[N<<2];
bool spfa() {
    rep(i,S,T) vis[i] = 0, inc[i] = 0, pre[i] = -1, dis[i] = INF;
    queue<int> q; q.push(S); vis[S] = 1, inc[S] = inf, pre[S] = -1, dis[S] = 0;
    while (!q.empty()) {
        int t = q.front(); q.pop(); vis[t] = 0;
        for (int i = h[t]; ~i; i = nxt[i]) {
            int j = e[i];
            if (f[i] && dis[j] > dis[t] + w[i]) {
                dis[j] = dis[t] + w[i]; pre[j] = i; inc[j] = min(inc[t],f[i]);
                if (!vis[j]) vis[j] = 1, q.push(j);
            }
        }
    }
    return inc[T] > 0;//还有可增广路径
}
void func(int &flow, ll &cost) {
    while (spfa()) {
        int d = inc[T]; flow += d, cost += dis[T]*d;
        for (int i = T; i != S; i = e[pre[i]^1])
            f[pre[i]] -= d, f[pre[i]^1] += d;
    }
}

pair<ll,int> id3[N<<1], id4[N<<2];
void solve(int x) {
    S = 0, T = 4*n+1; memset(h,-1,sizeof(h));
    rep(i,1,n) id3[i] = {get(i+n,x),i+n};//右点按 x 时刻值升序
    rep(i,1,n) id4[i] = {get(i+n,0),i+n};//右点按 0 时刻值升序
    sort(id3+1,id3+n+1); sort(id4+1,id4+n+1);
    rep(i,1,n) add(S,i,1,0), add(i+n,T,1,0);//源点→左点，右点→汇点
    for (int i = n; i >= 2; i--)// 前驱链（后缀累加边的优化，形成阶梯结构减少边数）
        add(n*2+i,n*2+i-1,inf,0), add(n*3+i,n*3+i-1,inf,0);
    //每类排序点连到对应右点
    rep(i,1,n) add(n*2+i,id3[i].second,1,0), add(n*3+i,id4[i].second,1,0);
    int w;//费用为 1 和 2 的匹配边
    rep(i,1,n) if ((w=upper_bound(id3+1,id3+n+1,make_pair(get(i,x),inf))-id3-1))
        add(i,n*2+w,1,1);
    rep(i,1,n) if ((w=upper_bound(id4+1,id4+n+1,make_pair(get(i,0),inf))-id4-1))
        add(i,n*3+w,1,1);
    //与 check 相同的另建排序（id1/id2），费用 2 的边
    rep(i,1,n<<1) id1[i] = i;
    rep(i,n+1,n<<1) id2[i-n] = get(i,x);
    sort(id1+1,id1+2*n+1,[&](int a, int b) {
        return get(a,x) < get(b,x);
    });
    sort(id2+1,id2+n+1);
    rep(i,1,n) {
        ll mx = 0;
        rep(j,1,n<<1) if (get(j,0) <= get(i,0))
            mx = max(mx,get(j,x));
        int w = upper_bound(id2+1,id2+n+1,mx)-id2-1;
        if (w) add(i,n*2+w,1,2);
    }
    //跑费用流
    int flow = 0; ll cost = 0;
    func(flow, cost);
    assert(flow == n);//必须满流 n
    cout << cost;
}

int main() {
    fast;
    cin >> n;
    rep(i,1,n<<1) cin >> a[i] >> b[i];
    int l = 0, r = inf, ans = -1;
    while (l <= r) {
        int mid = (l+r)>>1;
        if (check(mid)) { r = mid-1; ans = mid; } else l = mid+1;
    }
    if (!(~ans)) cout << -1;//!(-ans) 就是判断 ans 是否为 -1 的写法。
    else {
        cout << ans << ' ';
        solve(ans);
    }
    return 0;
}