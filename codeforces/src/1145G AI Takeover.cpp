//
// Created by Psy.C on 2026/12/3.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<n; i++)
using namespace std;

string str, ans;
string s = "RRRRPSSPRR";
int main() {
    fast;
    cin >> str;
    for (int i = 1; i <= 10; i++) {
        cout << s[i-1] << endl;
        while (getline(cin, ans))
            if (!ans.empty()) break;
        if (ans == "ai") str += '0'; else str += '1';
    }
    if (str == "1111000011") s = "RRRRRRRRRR";
    if (str == "0000100100") s = "PPPPPPPPPP";
    if (str == "0000011000") s = "SSSSSSSSSS";
    if (str == "0010000010") s = "SRPSRPSRPS";
    if (str == "0000110000") s = "PSRPSRPSRP";
    if (str == "0000000110") s = "SPRSPRSPRS";
    rep(i,10) {
        cout << s[i] << endl;
        while (getline(cin, ans))
            if (!ans.empty()) break;
    }
    return 0;
}