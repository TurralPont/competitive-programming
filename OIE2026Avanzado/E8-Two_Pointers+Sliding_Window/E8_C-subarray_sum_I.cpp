#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
    int N, K; cin >> N >> K;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> prefixSum(N+1);
    prefixSum[0] = 0;
    for (int i=1; i<=N; ++i){
        prefixSum[i] = prefixSum[i-1] + a[i-1];
    }

    int res=0;
    int r=0;
    for (int l=0; l<=N && r<=N; ++l){
        while(r+1 <= N && prefixSum[r] - prefixSum[l] < K){
            ++r;
        }

        if (prefixSum[r] - prefixSum[l] == K){
            ++res;
        }
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}