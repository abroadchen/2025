//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
node 表示一个二维点 (x,y)。
operator-：向量相减，返回 (this - o) 构成的向量，即从点 o 指向 this 的向量。
operator&：向量叉积（cross product）‍，x*o.y - y*o.x。
叉积结果的正负可判断两向量的相对方向（旋转方向）：
> 0：o 在 this 的逆时针方向；
< 0：顺时针方向；
= 0：共线。
p[N]：存储所有点。
n：点数。
f[i]：统计"恰好有 i 个点在某个凸多边形内部"的个数（见后）。
ans、res：答案相关累加变量。
b[i][j]：一个 bitset<N>，记录从 i 到 j 这条有向边一侧的点
读入点数 n 和所有点坐标。
ans = C(n,5)（五点组合数，n(n-1)(n-2)(n-3)(n-4)/120），即所有五点集合总数
这是预处理阶段（用逗号表达式塞 && 里），解析成 for 循环等价为：

for (int i=1;i<=n;++i)
  for (int j=1;j<=n;++j)
    if (i != j)
      for (int k=1;k<=n;++k) {
          if ( ((p[j]-p[i]) & (p[k]-p[i])) > 0 )     // 叉积>0
              b[i][j].set(k);                         // 记录点 k
      }
对每一条有向边 i→j，计算叉积 (p[j]-p[i]) × (p[k]-p[i])。
叉积 >0 表示点 k 位于有向边 i→j 的左侧（逆时针侧）‍。
若满足，就把 bitset b[i][j] 的第 k 位置 1。
结果：b[i][j] 存了"所有在有向边 (i→j) 左侧的点"的集合。这是后续判断"点是否在某三角形内部"的基础。
枚举三角形的三个顶点 i<j<k。
判断三角形方向：叉积 (p[j]-p[i])×(p[k]-p[i]) 决定 i,j,k 是逆时针还是顺时针（取逆时针排列）。
取三条有向边的"左侧点集合"做 交（&）：
逆时针时：b[i][j] & b[j][k] & b[k][i]（三角形三条边按逆时针，其左侧交集 = 三角形内部点）。
顺时针时：改用 b[i][k] & b[k][j] & b[j][i]。
交集结果（bitset）就是严格落在该三角形内部的点集合。
tmp.count() 返回 bitset 中 1 的个数 = 三角形内部点数。
++f[内部点数]：累加"内部点数为 p 的三角形个数"。
核心原理：三角形内部点 ⇔ 同时位于三条边（按正确朝向）的同一侧。i<j<k 的枚举避免重复
long long res = 0;
for (int i=0;i<=n;++i) res += (ll)i * f[i];         // res = Σ i·f[i]
ans -= (n-4)*res >> 1;                              // ans -= (n-4)*res/2
for (int i=0;i<=n;++i) ans += (ll)(i*(i-1)/2) * f[i]; // 加上每个三角形内部点对数的和
res = Σ i·f[i]	所有三角形内部点数总和
ans -= (n-4)*res/2	容斥一：扣除某种重叠计数
ans += Σ C(i,2)·f[i]	容斥二：加回三角形内点对的贡献
cout << ans	输出最终答案
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
#define ld long double
#define ll long long
using namespace std;

constexpr int N = 457;
struct node {
    ld x, y;
    node operator-(const node &o) const { return {x - o.x, y - o.y}; }
    ld operator&(const node &o) const { return x * o.y - y * o.x; }
} p[N];

int n, f[N];
ll ans, res;
bitset<N> b[N][N];
int main() {
    fast;
    cin >> n; ans = (ll)n*(n-1)*(n-2)*(n-3)*(n-4)/120;
    rep(i,n) cin >> p[i].x >> p[i].y;
    rep(i,n) rep(j,n) if (i != j)
        rep(k,n) ((p[j]-p[i])&(p[k]-p[i]))>0 && (b[i][j].set(k),1);
    rep(i,n) for (int j = i + 1; j <= n; ++j)
        for (int k = j + 1; k <= n; ++k)
            b[0][0] = ((p[j]-p[i])&(p[k]-p[i])) > 0 ? b[i][j]&b[j][k]&b[k][i] :
                b[i][k]&b[k][j]&b[j][i], ++f[b[0][0].count()];
    rep(i,n) res += (ll)i*f[i];
    ans -= (n-4)*res>>1;
    rep(i,n) ans += (ll)(i*(i-1)>>1)*f[i];
    cout << ans;
    return 0;
}