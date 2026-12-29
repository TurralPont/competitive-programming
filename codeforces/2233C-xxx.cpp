#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

#define int long long

string getRes(string & s, int N, int K){
    string r(N, '0');

    int sum=0, mn=0, pos=0;
    for (int i=0; i<N; ++i){
        if (s[i] == '('){
            ++sum;
        } else {
            --sum;
        }

        if (sum < mn){
            mn = sum;
            pos = i+1;
        }
    }

    int tr=K;
    for (int i=0; i<pos && tr > 0; ++i){
        if (s[i] == '('){
            r[i] = '1';
            --tr;
        }
    }

    for (int i=pos; i<N && tr > 0; ++i){
        if (s[i] == ')'){
            r[i] = '1';
            --tr;
        }
    }

    return r;
}

void solve(){
    int N, K; cin >> N >> K;
    string s; cin >> s;

    cout << getRes(s, N, K) << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}