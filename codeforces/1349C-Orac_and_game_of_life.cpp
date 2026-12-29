#include <iostream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

#define ll long long
#define pi pair<int,int>

const int modI[4] = {-1, 0, +1, 0};
const int modJ[4] = {0, +1, 0, -1};

bool valid(int i, int N){
    return (i >= 0 && i < N);
}

void solve(){
    int N, M, Q; cin >> N >> M >> Q;

    vector<string> Matrix(N);
    for (int i=0; i<N; ++i){
        cin >> Matrix[i];
    }

    vector<vector<int> > dist(N, vector<int>(M, -1));
    queue<pi> ady;

    for (int i=0; i<N; ++i){
        for (int j=0; j<M; ++j){
            for (int k=0; k<4; ++k){
                int ni = i + modI[k];
                int nj = j + modJ[k];

                if (valid(ni, N) && valid(nj, M) && Matrix[i][j] == Matrix[ni][nj]){
                    dist[i][j] = 0;
                    ady.push(pi(i,j));
                    break;
                }
            }
        }
    }

    while (!ady.empty()){
        auto [i, j] = ady.front(); ady.pop();

        for (int k=0; k<4; ++k){
            int ni = i + modI[k];
            int nj = j + modJ[k];

            if (!valid(ni, N) || !valid(nj, M) || dist[ni][nj] != -1) continue;

            dist[ni][nj] = dist[i][j]+1;
            ady.push(pi(ni, nj));
        }
    }

    while (Q--){
        int i, j; cin >> i >> j;
        --i; --j;
        ll p; cin >> p;

        int m = Matrix[i][j] - '0';
        
        if (p <= (ll)dist[i][j] || dist[i][j] == -1){
            cout << m << '\n';
        } else {
            int dp = (p - (ll)dist[i][j]) % 2LL; // distance parity

            cout << (m ^ dp) << '\n';
        }
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}