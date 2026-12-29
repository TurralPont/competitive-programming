#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

#define int long long
#define pi pair<int,int>

string XOR(string a, string b, int N){
    string res;
    for (int i=0; i<N; ++i){
        int c = (a[i]-'0') ^ (b[i]-'0');
        res.push_back((char)(c+'0'));
    }
    return res;
}

int getVal(string s){
    int n0=0,n1=0;
    for (char c : s){
        if (c == '0'){
            ++n0;
        } else {
            ++n1;
        }
    }

    return n0*n1;
}

void solve(){
    int N, K; cin >> N >> K;

    string a, b; cin >> a >> b;
    string c = XOR(a,b, N);
    
    int aV = getVal(a), bV = getVal(b), cV = getVal(c);

    // a - b --> 0 -> c
    // a - c --> 1 -> b
    // b - c --> 2 -> a

    vector<vector<int> > dp(K+1, vector<int>(3,0));
    for (int i=1; i<=K; ++i){
        dp[i][0] = dp[i-1][1] + dp[i-1][2] + cV;
        dp[i][1] = dp[i-1][0] + dp[i-1][2] + bV;
        dp[i][2] = dp[i-1][0] + dp[i-1][1] + aV;
    }

    cout << aV + bV + dp[K][0] << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}