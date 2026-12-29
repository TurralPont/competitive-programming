#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

const int MAX = 1e9;

bool isPossible(int S, int N, int K, vector<int> a, vector<pi> & b){ // is possible to obtain S or more
    int mn, ix=0;

    while (ix < N){
        mn = b[ix].first;

        if (2*mn >= S) break;

        int j = b[ix].second;
        a[j] = MAX;

        ++ix;
        --K;
    }

    if (K < 0) return false;

    int needs=2;
    for (int i=0; i+1<N; ++i){
        if (a[i] >= S && a[i+1] >= S){
            needs = 0;
            break;
        } else if (a[i] >= S || a[i+1] >= S){
            needs = 1;
        }
    }
    K -= needs;

    return (K >= 0);
}

void solve(){
    int N, K; cin >> N >> K;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<pi> b(N);
    for (int i=0; i<N; ++i){
        b[i] = {a[i], i};
    }
    sort(b.begin(), b.end());

    int l=1, r=MAX+1; // yes no
    while (l+1 < r){
        int mid = (r+l)/2;

        if (isPossible(mid, N, K, a, b)){
            l = mid;
        } else {
            r = mid;
        }
    }

    cout << l << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}