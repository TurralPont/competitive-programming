#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

#define int long long

int getOuter(string & s, int & N){
    int ix=0;
    while (s[ix] == '('){
        ++ix;
    };

    int bal = ix;// balance
    int mnBal = bal;
    
    for (int i=ix; i<N; ++i){
        if (N-i == mnBal) {
            return mnBal;
        }

        if (s[i] == '('){
            ++bal;
        } else {
            --bal;
        }

        mnBal = min(mnBal, bal);
    }

    return 0;
}

int getLeaves(string & s, int & N){
    int res=0;
    for (int i=0; i+1<N; ++i){
        if (s[i] == '(' && s[i+1] == ')'){
            res++;
        }
    }

    return res;
}

void solve(){
    int N; cin >> N;
    string s, t; cin >> s >> t;

    if (getOuter(s, N) != getOuter(t, N) || getLeaves(s, N) != getLeaves(t, N)){
        cout << "NO\n";
    } else {
        cout << "YES\n";
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}