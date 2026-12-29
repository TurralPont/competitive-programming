#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

#define int long long
#define pi pair<int,int>

bool solveTwoVals(int p, vector<pi> & a, int K, int N){
    int r=N-1;
    for (int l=0; l<r; ++l){
        if (l == p) continue;

        while(l < r-1 && a[l].first + a[r].first > K){
            --r;
        }

        if (l != p && r != p && a[l].first + a[r].first == K){
            int ix1 = a[l].second+1, ix2 = a[r].second+1, ix3 = a[p].second+1;

            cout << ix1 << ' ' << ix2 << ' ' << ix3 << '\n';
            return true;
        }
    }

    return false;
}

void solve(){
    int N, K; cin >> N >> K;

    vector<pi> a(N);
    for (int i=0; i<N; ++i){
        int x; cin >> x;  
        a[i] = pi(x,i);
    }
    sort(a.begin(), a.end());

    int ix=0;
    while (ix < N && !solveTwoVals(ix, a, K-a[ix].first, N)) ++ix;

    if (ix == N) cout << "IMPOSSIBLE\n";
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}