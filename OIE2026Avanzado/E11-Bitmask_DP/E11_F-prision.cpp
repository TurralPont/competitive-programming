#include <iostream>

using namespace std;

int ask(int n){
    cout << "? " << n << endl;
    int x; cin >> x;

    if (x == -1) exit(0);
    return x;
}

void res(int n){
    cout << "! " << n << endl;
    char x; cin >> x;

    if (x == '-') exit(0);
}

int log2_floor(int n){
  return 31  - __builtin_clz(n);
}

void solve(){
    int N; cin >> N;
    int pt2 = (1 << log2_floor(N));

    // 0 --y1-- pt2-1 --y2-- N-1
    // pt2-1 - y1 + y1 = pt2-1
    // N-1 - y2 + y2 - x = pt2-1 ===> x = N-pt2

    int ans = ask(pt2 - 1) | ask(0) | ask(N-1) | ask(N-pt2); // (y1) - (y2)
    res(ans);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}