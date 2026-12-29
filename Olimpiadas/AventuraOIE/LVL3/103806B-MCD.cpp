#include <iostream>

using namespace std;

#define int long long

int ask(int a, int b){
    cout << "? " << a << ' ' << b << endl;

    int x; cin >> x;
    if (x == -1 || x == 0) exit(0);

    return x;
}

int getPt2(int x){
    if (x == 0) return 0;

    int res=0;
    while(x % 2 == 0){
        ++res;
        x /= 2;
    }
    return res;
}

void solve(){
    int x=0, y=0;

    while (true){
        int g = ask(x,y);
        int p = getPt2(g);
        int bit = (1LL << p);
        
        int op1 = ask(x ^ bit, y ^ bit);
        if (getPt2(op1) != p){
            x |= bit;
            y |= bit;
            continue;
        }

        int op2 = ask(x ^ bit, y);
        if (getPt2(op2) == p){
            y |= bit;
        } else {
            x |= bit;
        }
    }
}

signed main(){
    solve();
    return 0;
}

// 3 4
// 11 100