//
// Created by Psy.C on 2026/12/25.
//

/**
真正学会的起点..
MN=64 = 2⁶，说明每个状态是 3×2bit = 6 个 bit，即 3 个 2-bit 值。常与 SG 值（0-3）‍ 的集合相关
a[i]：第 i 堆的长度/结束位置。
V[i]：第 i 堆上的"特殊位置（带颜色 c）"列表，按位置排序，末尾加哨兵 (a[i]+1, 1)。
f[color][其他颜色]：一个 3×3 的允许矩阵，表示当出现某颜色时，允许哪些 SG 值出现（用于构造转移）
状态 mask 由 3 个 2-bit 的 SG 值组成（窗口滚动：v[0],v[1],v[2]）。
对每种"当前颜色"，根据 f[color][i] 决定该位置的 SG 值是否被"占据"（vis 标记）。
求出 mex（未出现的最小 SG 值）‍ 作为新状态，并把 nmask（去掉最后一个旧值、滚动）作为转移结果。
M[0]：不考虑颜色的基本转移矩阵；M2[color]：特定颜色下的转移矩阵。
这是一套"滚动 3 窗口 + mex"的 SG 状态机，矩阵的第 k 列到第 r 行表示一次转移。矩阵幂用于"连续若干步"的复合转移
对第 i 堆：把它的整条位置线分成若干段（两个特殊点之间为"普通段"，用通用转移矩阵 M 的幂；特殊点处用该颜色的 M2）。
用倍增矩阵幂按当前向量 tmp 逐步转移，最终得到该堆的终态向量。
ret[i][j&3]：把最终 SG 值的低 2 bit（即 j&3）汇总，得到本堆最终 SG 值 = k 的方案数
多堆博弈的总 SG（Nim 和）= 各堆 SG 的异或。
卷积式合并所有堆：dp[i+1][xor] += dp[i][j]*ret[i+1][k]（j^k）。
最终答案 = dp[n][0]：总异或和为 0（后手必胜态）的方案数。
*/
#include <bits/stdc++.h>
#define ii pair<int,int>
using namespace std;

constexpr int N = 1005, MN = 64, mod = 998244353;
template<typename T, typename S>
void add(T &a, S b) {
    a += b;
    if (a >= mod) a -= mod;
}
struct Vec {
    int a[MN];
    Vec() { for(int &i : a) i = 0; }
};

struct Matrix {
    int a[MN][MN];
    Matrix(int v = 0) {
        for(int i = 0; i < MN; i++) {
            for(int j = 0; j < MN; j++) {
                a[i][j] = (i == j) ? v : 0;
            }
        }
    }
    Matrix operator * (const Matrix &B) const {
        Matrix C(0);
        for(int i = 0; i < MN; i++) {
            for(int k = 0; k < MN; k++) {
                if(!a[i][k]) continue;
                for(int j = 0; j < MN; j++) {
                    C.a[i][j] += 1LL * a[i][k] * B.a[k][j] % mod;
                    if(C.a[i][j] >= mod) C.a[i][j] -= mod;
                }
            }
        }
        return C;
    }
    Vec operator * (const Vec &B) const {
        Vec C;
        for(int i = 0; i < MN; i++) {
            for(int j = 0; j < MN; j++) {
                add(C.a[i], 1LL *  a[i][j] * B.a[j] % mod);
            }
        }
        return C;
    }
} M[30], M2[4];



int n, m, a[N];
int ret[N][4];
vector<ii> V[N];

int f[4][4];
int dp[N][4];
bool vis[4];
int v[3];

int main() {
    scanf("%d", &n);
    for(int i = 1; i <= n; i++) scanf("%d", &a[i]);//每堆的"结束"位置 a[i]
    scanf("%d", &m);
    for(int i = 1; i <= m; i++) {
        int x, y, c; scanf("%d%d%d", &x, &y, &c);
        V[x].emplace_back(y, c);//特殊转移点(位置y,颜色c)
    }
    for(int i = 1; i <= n; i++) ranges::sort(V[i]);
    for(int i = 1; i <= n; i++) V[i].emplace_back(a[i] + 1, 1);//末尾哨兵
    for(int i = 1; i <= 3; i++) {
        for(int j = 1; j <= 3; j++) {
            scanf("%d", &f[i][j]);//3×3 的转移允许表 f
        }
    }

    for(int mask = 0; mask < MN; mask++) {
        for(int i = 0; i < 3; i++) {
            v[i] = mask >> (i * 2) & 3;//拆分 3 个 2bit 的 SG 值
        }
        for(int color = 1; color <= 3; color++) {
            memset(vis, 0, sizeof(vis));
            if(f[color][1]) vis[v[0]] = true;//若允许则标记出现
            if(f[color][2]) vis[v[1]] = true;
            if(f[color][3]) vis[v[2]] = true;
            int sg = -1;
            for(int i = 0; i < 4; i++)
                if(!vis[i]) { sg = i; break; }//mex → 新 SG
            int nmask = sg + (v[0] << 2) + (v[1] << 4);//高位 sg，低位两个旧值 = 滚动窗口
            add(M[0].a[nmask][mask], 1);
            add(M2[color].a[nmask][mask], 1);
        }
    }
    //用二进制拆分/倍增预计算 2 的幂次矩阵，用于快速做"跳很多步"的转移。
    for(int i = 1; i < 30; i++) {
        M[i] = M[i - 1] * M[i - 1];
    }

    for(int i = 1; i <= n; i++) {
        Vec tmp; tmp.a[63] = 1;
        int last = 0;
        for(auto &[fst, snd] : V[i]) {
            int cnt = fst - last - 1;//两个特殊点之间的"普通步数"
            for(int j = 0; j < 30; j++) {
                if(cnt >> j & 1) {
                    tmp = M[j] * tmp;//普通步用 M 幂
                }
            }
            if(fst != a[i] + 1) {
                tmp = M2[snd] * tmp;//特殊点用对应颜色的 M2
            }
            last = fst;
        }
        for(int j = 0; j < MN; j++) {
            add(ret[i][j & 3], tmp.a[j]);//按 SG 值末 2bit 汇总
        }
    }
    dp[0][0] = 1;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < 4; j++) {
            for(int k = 0; k < 4; k++) {
                add(dp[i + 1][j ^ k], 1LL * dp[i][j] * ret[i + 1][k] % mod);
            }
        }
    }
    printf("%d\n", dp[n][0]);
    return 0;
}