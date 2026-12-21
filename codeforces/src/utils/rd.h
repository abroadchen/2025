//
// Created by Psy.C on 2026/2/9.
//

#ifndef CODEFORCES_RD_H
#define CODEFORCES_RD_H
#include "../bits/stdc++.h"
// inline char gc() {
//     static char now[1<<16], *s, *t;
//     if (t == s) {
//         t = (s = now) + fread(now, 1, 1<<16, stdin);
//         if (t == s) return EOF;
//     }
//     return *s++;
// }

constexpr int SIZE = 1<<22;
char buf[SIZE], *S = buf, *T = buf;
#define gc \
(S == T ? T = ((S = buf) + fread(buf, 1, SIZE, stdin)), \
(S == T ? EOF : *S++) : *S++)

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}





inline ll read() {
    ll x=0;char c=getchar();bool f=0;
    while(!isdigit(c)){if(c=='-')f=1;c=getchar();}
    while(isdigit(c)){x=(x<<1)+(x<<3)+(c^48);c=getchar();}
    return f?-x:x;
}


template<class T>
void read(T& x) {
    int f = 0, ch = 0; x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
}
//double (x*=10) += ch&15;

template<typename T,typename... Args>
void read(T& t,Args&... args) {
    read(t); read(args...);
}

inline void readd(int& x) {
    char c = getchar();
    for (; !isdigit(c); c = getchar()) {}
    x = c^48;
}

template<class T>
void write(T x) {
    if (x < 0) { putchar('-'); x = -x; }
    T y = 1;
    int len = 1;
    for (; y <= x/10; y *= 10) ++len;
    for (; len; --len, x %= y, y /= 10) putchar(x/y+48);
}

inline void writel(int x) { write(x); putchar(' '); }
inline void writeln(int x) { write(x); putchar('\n'); }

template<typename T,typename...Args>
void write(const T x,const Args...y) {
    write(x),putchar(' '),write(y...),sizeof...(y)==1?putchar('\n'):0;
}


inline void read(char&c){c=getchar();while(isspace(c)) c=getchar();}
inline void write(char c){putchar(c);}
inline void read(string&s){s.clear();char c;read(c);while(!isspace(c)&&~c) s+=c,c=getchar();}
inline void write(string s){for(int i=0,len=s.size();i<len;i++) putchar(s[i]);}
template<typename T>inline void write(T*x){while(*x) putchar(*(x++));}
template<typename T,typename...T2> inline void read(T&x,T2&...y){read(x),read(y...);}

constexpr int N = 1e5+1, mod = 1e9+7;

inline int ksm(int x, int p) {
    int res = 1;
    for (; p; p>>=1, x = 1ll*x*x%mod)
        if (p&1) res = 1ll*res*x%mod;
    return res;
}

ll dfs(ll a, ll n) {
    return n ? dfs(a*a%mod, n>>1)*(n&1 ? a : 1)%mod : 1;
}


int fac[N], inv[N];
inline void init() {
    fac[0] = 1;
    for (int i = 1; i <= N-1; ++i) fac[i] = 1ll*fac[i-1]*i%mod;
    inv[N-1] = ksm(fac[N-1], mod-2);
    for (int i = N-2; ~i; --i) inv[i] = 1ll*inv[i+1]*(i+1)%mod;
}

inline int c(const int n, const int m) {
    if (n < 0 || m < 0 || n < m) return 0;
    return 1ll*fac[n]*inv[m]%mod*inv[n-m]%mod;
}



#define G if(++ip==ie)if(fread(ip=buf,1,SZ,stdin))
using namespace std;
typedef double DB;
const int SZ=1<<19,N=1e5+9;
const DB EPS=1e-8;
char buf[SZ],*ie=buf+SZ,*ip=ie-1;
inline int in(){
    G;while(*ip<'-')G;
    R x=*ip&15;G;
    while(*ip>'-'){x*=10;x+=*ip&15;G;}
    return x;
}
inline bool is0(DB x){return fabs(x)<EPS;}


#endif //CODEFORCES_RD_H