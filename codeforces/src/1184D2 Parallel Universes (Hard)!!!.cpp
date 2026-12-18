//
// Created by Psy.C on 2026/12/18.
//

/**
真正学会的起点..
poly = 255 长的数组，表示一个多项式（系数索引 3..m+1）。
g[i][j]：由 i、j 两个下标索引的多项式数组，是本算法核心的中间量。
a：用于高斯消元的系数矩阵。
v[i][j]：比值表 = j/i * (mod 逆元)，即 j * inv(i) mod p，用于做分数比例乘法的取模表示
for (i=3..m) {
    找到第i列非零行p（从下往上找，第m行起，保证p有值）；
    if (p!=i) 交换i、p两行；
    for (j=3..m, j≠i) {
        t = a[j][i] * inv(a[i][i]);
        把第i行乘以 t 从第j行消去；
    }
}
// assert(p) —— 确保每列都有主元，否则断言失败
做消元（不是回代到最简阶梯，而是逐列把其他行的该列清零），得到每行对角元 a[i][i]
特判：若 k 在两端（位置 1 或 n），直接输出 n。（猜测：这时答案就是总数 n）
预填充 v（比例）和 g 的初始值，作为递推的起点。
核心双重递推填充 g。这里 now 由三项线性组合（减法）构成，再乘一个比例系数。这本质是在解一个线性递推/边界值问题的通解
把 g[m+1] 相关的多项式组装成线性方程组（系数矩阵 + 常数），再用 gauss 求解——典型的 "先求通解，再用边界条件定系数" 手法。
最后用一个"代入"公式，把高斯消元解出的系数 a[i][m+1] * inv(a[i][i]) 加权组合到 g[n][k] 上，得到最终答案 g[n][k]（在给定 k 位置、n 个元素时的结果）。

对列 i=3..m 逐列消元。
找主元行 p：从下往上找第一个 a[j][i] ≠ 0，assert(p) 保证主元存在（这是算法的正确性前提——要求每个待消列都有主元）。
swap 把主元行换到第 i 行。
然后对每行 j（j≠i）‍，用 t = a[j][i]/a[i][i] 把第 j 行的第 i 列消成 0。
结果是：对角线下方/上方的 i 列都被消掉，a[i][i] 成为每行的对角元

g[i][1][m+1]=i：把多项式 g[i][1] 的常数组件（下标 m+1）‍设为 i。
对 i=2：g[2][2][m+1]=2；对 i>2：g[i][2][i]=1。
这里 m+1 下标被当作常数项（同高斯消元中 a[..][m+1] 是常数列的习惯）

外层 for j=2..m-1：处理"第二维"的每个值。
g[j+1][j+1][m+1]=j+1: 每次先给对角线元素设常数初值。
poly cur{}: 每次外层循环记录一个空多项式累加器。
内层 for i=j+1..m：
cur += g[i-1][j]：累积 i-1 项的贡献。
sum[i-j] += g[i-1][j-1]：累积带偏移的贡献（下标 i-j）。
构造 now（这是递推的核心公式）：
now = g[i][j]
    - g[i+1][j] * v[m][m-i] * v[i+1][i-j+1]      // 项1：g[i+1][j] × 两组比例
    - (cur + sum[i-j]) * v[m][i] * v[i-1][1]       // 项2：前缀和 × 两组比例
这是线性递推的"分离出 g[i][j]"：把未来项 g[i+1][j] 和前缀和移到等式另一边。
g[i+1][j+1] = now * inv(v[m][m-i] * v[i+1][j])：把 now 除以一个比例系数，得到下一格的递归值。i==m 时候跳过除法（i!=m?…:now），因为分母站位问题

把 g[m+1][j]（第 m+1 行的多项式）拆成方程组：
它的第 i 项（i=3..m）作系数矩阵 a[j][i]；
它的常数项（m+1）换算成 -常数 存入 a[j][m+1]（移项取负）。
gauss() 解出这组待定系数（即寻找使所有边界条件成立的一组常数）
先取常数项：res = g[n][k][m+1]。
对每个 i，把 高斯解出的系数（a[i][m+1] * inv(a[i][i])）加权乘以 g[n][k][i] 累加进 res。
最后 (res+mod)%mod 保证非负输出
*/
#include<bits/stdc++.h>
#define poly array<int,maxn>
using namespace std;
const int maxn=255,mod=1e9+7;
int k,m,n;
int a[maxn][maxn],v[maxn][maxn];
poly sum[maxn],g[maxn][maxn];
inline int qpow(int a,int k) {
    int res=1;
    for(;k;a=1ll*a*a%mod,k>>=1) if(k&1) res=1ll*res*a%mod;
    return res;
}
inline void add(int &x,int y) { if((x+=y)>=mod) x-=mod; }
inline void dec(int &x,int y) { if((x-=y)<0) x+=mod; }
inline poly operator+(poly a,poly b) {
    for(int i=3;i<=m+1;i++) add(a[i],b[i]);
    return a;
}
inline poly operator-(poly a,poly b) {
    for(int i=3;i<=m+1;i++) dec(a[i],b[i]);
    return a;
}
inline poly operator*(poly a,int b) {
    for(int i=3;i<=m+1;i++) a[i]=1ll*a[i]*b%mod;
    return a;
}
inline void operator+=(poly &a,poly b) { a=a+b; }
void gauss() {
    for(int i=3;i<=m;i++) {
        int p=0;
        for(int j=m;j>=i;j--) if(a[j][i]) p=j;//找第i列非零主元，从第m行往下
        assert(p);//确保每列都找到主元
        if(p!=i) for(int k=i;k<=m+1;k++) swap(a[i][k],a[p][k]);
        for(int j=3,inv=qpow(a[i][i],mod-2);j<=m;j++) {
            if(j==i) continue;
            int t=1ll*a[j][i]*inv%mod;//主元行的缩放系数
            for(int k=i;k<=m+1;k++) a[j][k]=(a[j][k]-1ll*a[i][k]*t)%mod;//消去第j行第i列
        }
    }
}
int main() {
    scanf("%d%d%d",&n,&k,&m);
    if(k==1||k==n) printf("%d\n",n),exit(0);
    for(int i=1;i<=m;i++) for(int j=1,inv=qpow(i,mod-2);j<=i;j++) v[i][j]=1ll*j*inv%mod;
    for(int i=1;i<=m;i++) g[i][1][m+1]=i;
    for(int i=2;i<=m;i++) i==2?g[2][2][m+1]=2:g[i][2][i]=1;
    for(int j=2;j<m;j++) {
        g[j+1][j+1][m+1]=j+1;
        poly cur{};
        for(int i=j+1;i<=m;i++) {
            cur+=g[i-1][j],sum[i-j]+=g[i-1][j-1];
            poly now=g[i][j]-g[i+1][j]*v[m][m-i]*v[i+1][i-j+1]-(cur+sum[i-j])*v[m][i]*v[i-1][1];
            g[i+1][j+1]=i!=m?now*qpow(1ll*v[m][m-i]*v[i+1][j]%mod,mod-2):now;
        }
    }
    for(int j=3;j<=m;j++) {
        for(int i=3;i<=m;i++) a[j][i]=g[m+1][j][i];//组装系数
        a[j][m+1]=mod-g[m+1][j][m+1];//常数项取负
    }
    gauss();//高斯消元解方程组
    int res=g[n][k][m+1];
    for(int i=3;i<=m;i++) res=(res+1ll*a[i][m+1]*qpow(a[i][i],mod-2)%mod*g[n][k][i])%mod;
    printf("%d\n",(res+mod)%mod);
    return 0;
}