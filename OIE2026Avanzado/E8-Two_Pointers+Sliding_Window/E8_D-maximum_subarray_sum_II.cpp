#include <iostream>
#include <vector>
#include <deque>

using namespace std;

#define int long long

const int INF = 3e18;

void solve(){
    int N, A, B; cin >> N >> A >> B; // sz - mn - mx

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> prefixSum(N+1);
    prefixSum[0] = 0;
    for (int i=1; i<=N; ++i){
        prefixSum[i] = prefixSum[i-1] + a[i-1];
    }

    deque<int> possibleMins;
    int res = -INF;
    for (int i=1; i<=N; ++i){
        int ix = i - A;
        if (ix >= 0){
            int num = prefixSum[ix];

            while (!possibleMins.empty() && prefixSum[possibleMins.back()] > num) possibleMins.pop_back();
            possibleMins.push_back(ix);
        }

        while (!possibleMins.empty() && possibleMins.front() < i - B) possibleMins.pop_front();

        if (!possibleMins.empty()){
            int mnIx = possibleMins.front();
            res = max(res, prefixSum[i] - prefixSum[mnIx]);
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
