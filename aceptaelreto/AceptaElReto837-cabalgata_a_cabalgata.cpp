#include <iostream>
#include <queue>
#include <deque>

using namespace std;

#define int long long

bool isPossible(int total, int K, int L, vector<int> & lights, vector<int> & leds, int & N){
    int sum=0;

    vector<int> changes(N, 0);
    for (int i=0; i<N && K >= 0; ++i){
        sum -= changes[i];
        int act = lights[i]+sum;
        int dif = total - act;

        if (dif <= 0) continue;

        sum += dif;
        K -= dif;
        if (i+L < N) changes[i+L] += dif;
    }

    return K >= 0;
}
 
bool solve(){
    int N, L, K; cin >> N >> L >> K;
    if (!cin) return false;

    vector<int> leds(N);
    for (int & x : leds) cin >> x;

    vector<int> light(N);
    int sum = 0;
    for (int i=0; i<N; ++i){
        sum += leds[i];
        if (i - L-1 >= 0) sum -= leds[i-L-1];
        light[i] = sum;
    }
    sum = 0;
    for (int i=N-1; i>=0; --i){
        if (i + L+1 < N) sum -= leds[i+L+1];
        light[i] += sum;
        sum += leds[i];
    }

    int mn=light.front();
    for (int n : light) mn = min(mn, n);

    for (int i=0; i<N; ++i) light[i] -= mn;

    int l=0, r=K+1, mid;
    while (l+1 < r){
        mid = (l+r)/2;

        if (isPossible(mid, K, 2*L+1, light, leds, N)){
            l = mid;
        } else {
            r = mid;
        }
    }

    cout << l + mn << '\n';
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while(solve());
    return 0;
}