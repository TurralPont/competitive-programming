#include <iostream>
#include <vector>
#include <stack>

using namespace std;

#define int long long
#define pi pair<int,int>

const int MOD = 1e9+7;

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> dpMin(N);
    stack<pi> preMins;
    dpMin[0] = a[0]; preMins.push(pi(a[0], 0));

    for (int i=1; i<N; ++i){
        while (!preMins.empty() && preMins.top().first >= a[i]){
            preMins.pop();
        }
        
        if (preMins.empty()){
            dpMin[i] = a[i]*(i+1);
            preMins.push(pi(a[i],i));
            continue;
        }
        
        int ix = preMins.top().second; preMins.push(pi(a[i],i));
        int ans = (dpMin[ix] + a[i]*(i-ix)%MOD)%MOD;
        dpMin[i] = ans; 
    }

    vector<int> dpMax(N);
    stack<pi> preMaxs;
    dpMax[N-1] = a[N-1]; preMaxs.push(pi(a[N-1], N-1));

    for (int i=N-2; i>=0; --i){
        while (!preMaxs.empty() && preMaxs.top().first <= a[i]){
            preMaxs.pop();
        }
        
        if (preMaxs.empty()){
            dpMax[i] = a[i]*(N-i);
            preMaxs.push(pi(a[i],i));
            continue;
        }
        
        int ix = preMaxs.top().second; preMaxs.push(pi(a[i],i));
        int ans = (dpMax[ix] + a[i]*(ix-i)%MOD) % MOD;
        dpMax[i] = ans; 
    }
     
    for (int i=N-2; i>=0; --i) dpMax[i] = (dpMax[i] + dpMax[i+1]) % MOD;

    int res=0;
    for (int i=0; i+1<N; ++i){
        res += dpMin[i]*dpMax[i+1]%MOD;
        res %= MOD;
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