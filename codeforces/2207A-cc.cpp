#include <iostream>
#include <string>

using namespace std;

void solve(){
    int N; cin >> N;

    string s; cin >> s;

    for (int i=1; i+1<N; ++i){
        if (s[i-1] == '1' && s[i+1] == '1'){
            s[i] = '1';
        }
    }

    int resMax=0;
    for (char c : s){
        if (c == '1'){
            resMax++;
        }
    }

    int resMin=0;
    int ix=0, actual=0;
    while (ix <= N){
        if (ix == N || s[ix] == '0'){
            resMin += actual - max(0, (actual-1)/2);
            actual = 0;
        } else {
            ++actual;
        }
        ++ix;
    }

    cout << resMin << ' ' << resMax << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}