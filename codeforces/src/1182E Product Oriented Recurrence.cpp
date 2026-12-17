//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
mod	1e9+7	最终结果取模
Mod	1e9+6 (=mod-1)	指数在模 mod-1 下计算（费马小定理）
初始状态 [p0, p1, p2, p3, 常数项相关]，前四个变量初始为 0，最后一项是常数 1（用于递推式中的常数项）
每列代表了递推系数。结合后面的 3 维 BB 可推断原递推形如：
p3  ← (某种 f(n-1), f(n-2), 常数 的组合)
具体原题里， 满足一个线性递推，通常是：
 取对数后变成线性递推，用矩阵加速指数。转移矩阵 B 的 4 行对应 [f(n-2), f(n-1), f(n), 1] 的平移，第 5 行补充常数。
qpow(B, n-1, 5) 得到 B 的 n-1 次幂，A * B^(n-1) 得到第 n 项的指数 。
对 a,b,c 各自单独算指数 p1,p2,p3，用的是更简单的 3×3 递推矩阵：
每步转移：(f(n-1), f(n), 1) → (f(n), f(n+1), 1)
BB.a[1][3]=1：新 f(n-1) ← 旧 f(n)
BB.a[2][1]=1、BB.a[2][3]=1：新 f(n) ← 旧 f(n-1)+旧 f(n)
即满足  的斐波那契式递推（带常数项）。这对 a、b、c 三个底数分别用初始状态只有一项为 1 的向量去算指数
用普通快速幂 Qpow（模 mod=1e9+7），分别对四个底数取"上一步矩阵算出的指数"次幂，相乘取模得最终答案。
mod=1e9+7	最终答案模数（质数）
Mod=1e9+6	指数模数（费马小定理 ）
矩阵 A(1×5)、B(5×5)	算 （m 的指数）
矩阵 AA(1×3)、BB(3×3)	算 （a/b/c 的指数）
qpow(矩阵)	快速幂求转移矩阵的 n-1 次方
Qpow(标量)	普通快速幂算最终
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod=1e9+7,Mod=1e9+6;
int n,a,b,c,m;
int p[5];
struct matrix{
    int n,m;
    int a[10][10]{};
    matrix():n(0),m(0){ memset(a,0,sizeof(a)); }
    matrix(int x,int y):n(x),m(y){ memset(a,0,sizeof(a)); }
    matrix operator*(const matrix&b) const {
        matrix c(n,b.m);
        for(int i=1;i<=n;i++){
            for(int j=1;j<=b.m;j++){
                for(int k=1;k<=m;k++)
                    c.a[i][j]=(c.a[i][j]+a[i][k]*b.a[k][j])%Mod;
            }
        }
        return c;
    }
};
matrix qpow(matrix a,int p,int m){
    matrix ans(m,m);
    for(int i=1;i<=m;i++) ans.a[i][i]=1;
    while(p){
        if(p&1) ans=ans*a;
        a=a*a; p>>=1;
    }
    return ans;
}
int Qpow(int a,int p){
    int ans=1;
    while(p){
        if(p&1) ans=ans*a%mod;
        a=a*a%mod; p>>=1;
    }
    return ans;
}
signed main(){
    cin>>n>>a>>b>>c>>m;
    matrix A(1,5);
    A.a[1][1]=0,A.a[1][2]=0,A.a[1][3]=0,A.a[1][4]=8,A.a[1][5]=1;
    matrix B(5,5);
    B.a[1][3]=1;
    B.a[2][1]=B.a[2][3]=1; B.a[3][2]=B.a[3][3]=1; B.a[4][3]=B.a[4][4]=1;
    B.a[5][3]=-6,B.a[5][4]=2,B.a[5][5]=1;
    matrix C=qpow(B,n-1,5);
    A=A*C; p[0]=A.a[1][1];
    for(int i=1;i<=3;i++){
        matrix AA(1,3); AA.a[1][i]=1;
        matrix BB(3,3);
        BB.a[1][3]=1;
        BB.a[2][1]=BB.a[2][3]=1;
        BB.a[3][2]=BB.a[3][3]=1;
        matrix CC=qpow(BB,n-1,3); AA=AA*CC; p[i]=AA.a[1][1];
    }
    int ans=Qpow(m,p[0])*Qpow(a,p[1])%mod*Qpow(b,p[2])%mod*Qpow(c,p[3])%mod;
    cout<<ans;
    return 0;
}