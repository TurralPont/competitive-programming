#include <iostream>

using namespace std;

bool solve(){
    int a, b, c, vc, va; cin >> a >> b >> c >> vc >> va;
    if (vc == 0) return false;

    int d1 = abs(a-b), d2 = abs(a-c), d3 = abs(c-b);

    int res=d1*vc;
    res = min(res, (d1+d2)*va);
    res = min(res, d2*vc + d3*va);

    cout << res << '\n';
    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while(solve());
    return 0;
}