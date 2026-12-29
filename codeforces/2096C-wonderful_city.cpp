#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 3e18;

int getHorizontal(vector<vector<int> > & A, vector<int> & a, int N){
    vector<vector<int> > dp(N, vector<int>(2, INF));
    dp[0][0] = 0; dp[0][1] = a[0];
    for (int i=1; i<N; ++i){
        bool d1=false, d0=false, dm1=false;
        for (int j=0; j<N; ++j){
            int d = A[i-1][j] - A[i][j];

            if (d == 0){
                d0 = true;
            } else if (d == 1){
                d1 = true;
            } else if (d == -1){
                dm1 = true;
            }
        }

        // comprando
        if (!d1) dp[i][1] = min(dp[i][1], dp[i-1][0]+a[i]);
        if (!d0) dp[i][1] = min(dp[i][1], dp[i-1][1]+a[i]);

        // sin comprar
        if (!d0) dp[i][0] = min(dp[i][0], dp[i-1][0]);
        if (!dm1) dp[i][0] = min(dp[i][0], dp[i-1][1]);
    }

    return min(dp[N-1][0], dp[N-1][1]);
}

void solve(){
    int N; cin >> N;

    vector<vector<int> > A(N, vector<int>(N)), B(N, vector<int>(N));
    vector<int> a(N), b(N);
    for (int i=0; i<N; ++i){
        for (int j=0; j<N; ++j){
            int x; cin >> x;
            A[i][j] = x;
            B[j][N-i-1] = x;
        }
    }

    for (int & x : a) cin >> x;
    for (int & x : b) cin >> x;

    int res = getHorizontal(A, a, N) + getHorizontal(B, b, N);
    cout << (res >= INF ? -1 : res) << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}