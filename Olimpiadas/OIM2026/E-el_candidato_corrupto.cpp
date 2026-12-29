#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

const int INF = 3e18;

int getX(int K, int num, int i){
    // K + x > prev - floor(x/i)

    int l=0, r=INF;
    while (l+1 < r){
        int mid = (l+r)/2;
        if (K + mid > num - mid/i){
            r = mid;
        } else {
            l = mid;
        }
    }

    return r;
}

bool solve(){
    int N; cin >> N;
    if (N == 0) return false;

    int K; cin >> K;
    int ogK = K;
    vector<int> a(N-1);
    for (int & x : a) cin >> x;
    sort(a.rbegin(), a.rend());
    a.push_back(0);

    if (K > a[0]){
        cout << "0\n";
        return true;
    }

    int prev=a[0];
    for (int i=0; i<N; ++i){
        int diff = prev - a[i];

        if (K + diff*i > a[i]){
            int x = getX(K, prev, i);
            
            K += x;
            break;
        } 

        K += diff*i;
        prev = a[i];
    }

    cout << K - ogK << '\n';
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while (solve());
    return 0;
}