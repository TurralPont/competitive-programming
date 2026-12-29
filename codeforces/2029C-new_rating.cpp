#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

const int INF = 1e9;

int f(int a, int x){
    return x + (a > x) - (a < x);
}

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> dpPrev(N+1), dpIn(N+1), dpAft(N+1); 
    dpPrev[0] = 0;
    dpAft[0] = dpIn[0] = -INF;
    for (int i=1; i<=N; ++i){
        dpPrev[i] = f(a[i-1], dpPrev[i-1]);
        dpIn[i] = max(dpIn[i-1], dpPrev[i-1]);
        dpAft[i] = max(f(a[i-1], dpIn[i-1]), f(a[i-1], dpAft[i-1]));
    }

    cout << max(dpIn[N], dpAft[N]) << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}