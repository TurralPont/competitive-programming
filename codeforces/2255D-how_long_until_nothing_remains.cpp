#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int INF = 3e6+67;

bool isPossible(int t, vector<int> & a){
    priority_queue<int> pq;
    for (int x : a) pq.push(x);
  
    for (int i=t-1; !pq.empty() && i>=0; --i){
        int p = pq.top(); pq.pop();

        if (i >= 30) continue;
        p -= (1<<i);
        if (p > 0) pq.push(p);
    }

    return pq.empty();
}

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    int l=N-1, r=INF;
    while (l+1 < r){
        int m = (l+r)/2;

        if (isPossible(m, a)){
            r = m;
        } else {
            l = m;
        }
    }

    cout << r << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}