#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
    int N, W; cin >> N >> W;

    vector<int> p(N+2);
    p[1] = -1; p[N+1] = 1;
    for (int i=2; i<=N; ++i) cin >> p[i];

    vector<int> numFree(N+2, 0); numFree[N] = -1; // num of paths with no defined t_i
    vector<vector<int> > affects(N+2); // path (i, p_i) affects to paths \forall j \in affects_i : [j, j+1]
    for (int i=1; i<=N; ++i){
        int x = i, y = p[i+1];
        affects[i+1].push_back(i);
        numFree[i]++;

        while (x != y){
            affects[x].push_back(i);
            numFree[i]++;

            x = p[x];
        }
    }

    int totalFree=N, sumT=0;
    for (int i=0; i<N-1; ++i){
        int x, y; cin >> x >> y; // t_x = y
        W -= y;

        for (int v : affects[x]){
            numFree[v]--;
            sumT += y;

            if (numFree[v] == 0){
                --totalFree;
            }
        }

        cout << sumT + totalFree * W << ' ';
    }
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}