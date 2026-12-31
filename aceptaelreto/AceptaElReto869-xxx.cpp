#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long

const int MAX_N = 3e5+1;
const int MAX_K = 1e3+1;

bool isPossible(int M, vector<int> & a, int N, int D, int K){
    priority_queue<int> pq;
    for (int i=0; i<N; ++i){
        pq.push(a[i]);

        M -= K;
        while (!pq.empty() && M <= 0 && D > 0){
            int t = pq.top(); pq.pop();
            M += t;
            --D;
        }

        if (M <= 0 || D < 0){
            return false;
        }
    }

    return true;
}
 
bool solve(){
    int N, D, K; 
    if (!(cin >> N >> D >> K)) return false;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    int l=0, r=MAX_N*MAX_K;
    while (l+1<r){
        int mid = (r+l)/2;

        if (isPossible(mid, a, N, D, K)){
            r = mid;
        } else {
            l = mid;
        }
    }

    cout << r << '\n';
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while(solve());
    return 0;
}