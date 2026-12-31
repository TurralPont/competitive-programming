#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

int pot(int a, int b){
    if (b==0) return 1;

    int x = pot(a, b/2);
    if (b%2 == 0){
        return x*x;
    } else {
        return x*x*a;
    }
}

const int LOG10 = 15;
int f[LOG10+1];

void init(){ // 10^n
    f[0] = 0;
    for (int i=1; i<=LOG10; ++i){
        f[i] = 8 * i * pot(10, i-1);
    }
}

bool solve(){
    string s; cin >> s;
    if (s=="0") return false;
    int N = s.size();

    int sum=0, res=0;
    for (int i=0; i<N; ++i){
        int d = s[i]-'0';
        int p = N-i-1;

        res += d*f[p]; // pot of 10
        res += max(0LL, d-2) * pot(10, p); // digit itself
        res += sum * d * pot(10, p); // prefix
        sum += (d > 1);
    }

    cout << res << '\n';
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    init();

    while (solve());
    return 0;
}