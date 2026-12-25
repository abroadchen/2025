//
// Created by Psy.C on 2026/12/25.
//

/**
真正学会的起点..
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
    for(int i = 1; i <= n; i++) scanf("%d", &a[i]);
    scanf("%d", &m);
    for(int i = 1; i <= m; i++) {
        int x, y, c; scanf("%d%d%d", &x, &y, &c);
        V[x].emplace_back(y, c);
    }
    for(int i = 1; i <= n; i++) ranges::sort(V[i]);
    for(int i = 1; i <= n; i++) V[i].emplace_back(a[i] + 1, 1);
    for(int i = 1; i <= 3; i++) {
        for(int j = 1; j <= 3; j++) {
            scanf("%d", &f[i][j]);
        }
    }

    for(int mask = 0; mask < MN; mask++) {
        for(int i = 0; i < 3; i++) {
            v[i] = mask >> (i * 2) & 3;
        }
        for(int color = 1; color <= 3; color++) {
            memset(vis, 0, sizeof(vis));
            if(f[color][1]) vis[v[0]] = true;
            if(f[color][2]) vis[v[1]] = true;
            if(f[color][3]) vis[v[2]] = true;
            int sg = -1;
            for(int i = 0; i < 4; i++)
                if(!vis[i]) { sg = i; break; }
            int nmask = sg + (v[0] << 2) + (v[1] << 4);
            add(M[0].a[nmask][mask], 1);
            add(M2[color].a[nmask][mask], 1);
        }
    }

    for(int i = 1; i < 30; i++) {
        M[i] = M[i - 1] * M[i - 1];
    }

    for(int i = 1; i <= n; i++) {
        Vec tmp; tmp.a[63] = 1;
        int last = 0;
        for(auto &[fst, snd] : V[i]) {
            int cnt = fst - last - 1;
            for(int j = 0; j < 30; j++) {
                if(cnt >> j & 1) {
                    tmp = M[j] * tmp;
                }
            }
            if(fst != a[i] + 1) {
                tmp = M2[snd] * tmp;
            }
            last = fst;
        }
        for(int j = 0; j < MN; j++) {
            add(ret[i][j & 3], tmp.a[j]);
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