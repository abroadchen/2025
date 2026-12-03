//
// Created by Psy.C on 2026/12/3.
//

/**
真正学会的起点..
当 n < 20：只有 n ∈ {2,3,4,5,6,8,12} 输出 YES，其余输出 NO。
当 n ≥ 20：取十位 a=n/10、个位 b=n%10，若十位 ∈{2,7,9} 或个位 ∈{1,7,9} 则输出 NO，否则 YES
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int n;
int main() {
    fast;
    cin >> n;
    if (n < 20) {
        if (n==2||n==3||n==4||n==5||n==6||n==8||n==12) cout << "YES\n";
        else cout << "NO\n";
    } else {
        int a = n/10, b = n%10;
        if (a==2||a==7||a==9||b==1||b==7||b==9) cout << "NO\n";
        else cout << "YES\n";
    }
    return 0;
}