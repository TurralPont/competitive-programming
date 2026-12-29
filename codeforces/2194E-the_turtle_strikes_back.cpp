#include <iostream>
#include <vector>

using namespace std;

#define int long long
#define vi vector<int>
#define vii vector<vi>

const int INF = 3e18;

void prnt(vii ve){
    for (vi v : ve){
        for (int x : v){
            cout << x << ' ';
        }
        cout << '\n';
    }
    cout << "---\n";
}

void solve(){
    int N, M; cin >> N >> M;

    vii grid(N, vi(M));

    vii a = grid;
    for (int i=0; i<N; ++i){
        for (int j=0; j<M; ++j){
            cin >> a[i][j];
        }
    }

    vii dpN=grid, dpR=grid; // normal, reversed

    for (int i=N-1; i>=0; --i){
        for (int j=M-1; j>=0; --j){
            dpN[i][j] = a[i][j];
            if (i==N-1 && j==M-1) continue;

            int r = (j+1 < M ? dpN[i][j+1] : -INF);
            int d = (i+1 < N ? dpN[i+1][j] : -INF);
            dpN[i][j] += max(r,d);
        }
    }

    for (int i=0; i<N; ++i){
        for (int j=0; j<M; ++j){
            dpR[i][j] = a[i][j];
            if (i==0 && j==0) continue;

            int l = (j-1 >= 0 ? dpR[i][j-1] : -INF);
            int u = (i-1 >= 0 ? dpR[i-1][j] : -INF);
            dpR[i][j] += max(l,u);
        }
    }

    vii dist = grid;
    for (int i=0; i<N; ++i){
        for (int j=0; j<M; ++j){
            dist[i][j] = dpN[i][j] + dpR[i][j] - a[i][j];
        }
    }

    vii prefRow = grid;
    for (int i=0; i<N; ++i){
        prefRow[i][0] = dist[i][0];
        for (int j=1; j<M; ++j){
            prefRow[i][j] = max(prefRow[i][j-1], dist[i][j]);
        }
    }
    vii prefColumn = grid;
    for (int j=0; j<M; ++j){
        prefColumn[0][j] = dist[0][j];
        for (int i=1; i<N; ++i){
            prefColumn[i][j] = max(prefColumn[i-1][j], dist[i][j]);
        }
    }

    int x=0, y=0;
    int res=INF;
    while (x < N && y < M){
        int op1 = dist[x][y] - max(0LL, 2LL*a[x][y]);
        int op2 = (x+1 < N && y-1 >=0 ? prefRow[x+1][y-1] : -INF);
        int op3 = (x-1 >= 0 && y+1 < M ? prefColumn[x-1][y+1] : -INF);

        int ans = max(op1, max(op2, op3));
        res = min(res, ans);

        if (x+1 < N && dist[x][y] == dist[x+1][y]){
            ++x;
        } else {
            ++y;
        }
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}