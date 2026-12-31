#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 1e9;

bool solve(){
    int N; cin >> N;
    if (N == 0) return false;

    vector<int> a(N);
    for (int i=0; i<N; ++i){
        int x; cin >> x;
        a[i] = x-i;
    }
    sort(a.begin(), a.end());
    
    int d=1, mxBlock=0;
    for (int i=1; i<N; ++i){
        if (a[i-1] == a[i]){
            ++d;
        } else {
            mxBlock = max(d, mxBlock);
            d=1;
        }
    }
    mxBlock = max(mxBlock, d);
    int res = N - mxBlock;

    cout << res << '\n';
    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while (solve());
    return 0;
}