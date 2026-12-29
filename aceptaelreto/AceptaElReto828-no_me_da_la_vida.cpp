#include <iostream>

using namespace std;

#define int long long

bool solve(){
    int N; cin >> N;
    if (N==0) return false;

    int sum=0;
    for (int i=0; i<N; ++i) {
        int x; cin >> x;
        sum += x;
    }

    int h = sum / 3600;
    sum %= 3600;
    int m = sum / 60;
    sum %= 60;
    int s = sum;

    if (h < 10) cout << 0;
    cout << h << ':';
    if (m < 10) cout << 0;
    cout << m << ':';
    if (s < 10) cout << 0;
    cout << s << '\n';
   
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while(solve());
    return 0;
}