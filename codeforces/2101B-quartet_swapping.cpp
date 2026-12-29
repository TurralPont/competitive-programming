#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// fenwick tree and some more (NOT FINISHED)

void solve(){
    int N; cin >> N;

    vector<int> even, odd;
    for (int i=0; i<N; ++i){
    int x; cin >> x;

    if (i % 2 == 0){
        even.push_back(x);
    } else  {
        odd.push_back(x);
    }
    }
    sort(even.begin(), even.end());
    sort(odd.begin(), odd.end());

    for (int i=0; i<N/2; ++i){
    cout << even[i] << ' ' << odd[i] << ' ';
    }

    if (N % 2 != 0){
    cout << even.back();
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}