#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

int MOD;

vector<int> findSums(vector<int> & arr){
    int N = arr.size();
    vector<int> res;

    for (int i=0; i < (1 << N); ++i){
        int sum = 0;
        for (int j=0; j<N; ++j){
            if ((1 << j) & i){
                sum += arr[j];
                sum %= MOD;
            }
        }
        res.push_back(sum);
    }

    return res;
}

void solve(){
    int N; cin >> N >> MOD;
    vector<int> a, b;
    for (int i=0; i<N/2; ++i){
        int x; cin >> x;
        a.push_back(x % MOD);
    }
    for (int i=N/2; i<N; ++i){
        int x; cin >> x;
        b.push_back(x % MOD);
    }

    vector<int> sumA = findSums(a), sumB = findSums(b);
    sort(sumA.begin(), sumA.end());
    sort(sumB.begin(), sumB.end());

    int res = 0;
    for (int left : sumA){
        int obj = (MOD - 1) - left;
        if (sumB.front() > obj) continue;

        int right = *prev(upper_bound(sumB.begin(), sumB.end(), obj));
        res = max(res, left+right);
    }
    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}