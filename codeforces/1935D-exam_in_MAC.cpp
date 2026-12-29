#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
    int N, C; cin >> N >> C;

    vector<int> s(N);
    for (int & x : s) cin >> x;

    int res=(C+1)*C/2 + (C+1); // all (now I know)

    for (int x : s){
        res -= C-x+1; // substract y-x
        res -= x/2+1; // substract y+x
    }

    int odd=0, even=0; // add (y+x) AND (y-x)
    for (int x : s) {
        if (x & 1) ++odd;
        else even++;
    }

    res += even*(even-1)/2 + even;
    res += odd*(odd-1)/2 + odd;

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}