#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 1e18;

int f(int a, int b){
    return abs(a-b);
}

int f(int a, int b, int c){
    int m = min(a, min(b,c)), M = max(a, max(b,c));
    int s = a+b+c-m-M;
    return abs(a-s) + abs(b-s) + abs(c-s);
}

int min(vector<int> vec){
    int r=INF;
    for (int x : vec) r = min(r, x);
    return r;
}

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<vector<int>> dp(3, vector<int>(N+1, INF)); // f -> how many at the end we ignore
    dp[0][N] = dp[1][N-1] = dp[2][N-2] = 0;
    //dp[0][N-1] = dp[1][N-2] = dp[2][N-3] = INF;
    dp[0][N-2] = f(a[N-2], a[N-1]);

    for (int i=N-3; i>=0; --i){
        for (int k=0; k<3; ++k){
            if (i==N-3 && k==2) break;

            int op1 = f(a[i], a[i+1]) + dp[k][i+2];
            int op2 = f(a[i], a[i+1], a[i+2]) + dp[k][i+3];

            dp[k][i] = min(op1, op2);
        }
    }

    int res = min({dp[0][0], dp[1][1] + f(a[0], a[N-1]), dp[2][1] + f(a[0], a[N-1], a[N-2]), dp[1][2] + f(a[N-1], a[0], a[1])});
    cout << res << '\n';
} // probably should have easily shifted the array for each of 4 types

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}