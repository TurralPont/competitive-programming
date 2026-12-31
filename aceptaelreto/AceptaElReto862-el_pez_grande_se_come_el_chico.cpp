#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool solve(){
    int N; cin >> N;
    if (N == 0) return false;

    vector<int> a(N);
    for (int & x : a) cin >> x;
    sort(a.begin(), a.end());

    int res = 0, sum = 0;
    for (int x : a){
        res = max(res, x - sum);
        sum += x;
    }

    cout << res << '\n';
    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while (solve());
    return 0;
}