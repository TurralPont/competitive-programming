#include <iostream>

using namespace std;

int getD(int p, int q, int x, int y){
    return abs(p-x)+abs(q-y);
}

void up(int np, int nq, int &p, int& q, int x, int y){
    if ((np&nq)==0 && getD(np,nq,x,y) < getD(p,q,x,y)){
        p=np;
        q=nq;
    }
}

void solve(){
    int x, y; cin >> x >> y;

    if ((x&y) == 0){
        cout << x << ' ' << y << '\n';
        return;
    }

    int p0=0, q0=0;
    int bit=0;
    for (int j=30; j>=0; --j){
        bit = (1<<j);
        int bx = x&bit, by = y&bit;
        if ((bx&by) > 0){
            break;
        }
        p0 += bx; q0 += by;
    }
    int p=0, q=0;
    up(p0+bit, q0+bit-1,p,q,x,y);
    up(p0+bit-1, q0+bit, p,q,x,y);
    up(p0+2*bit, y, p,q,x,y);
    up(x, q0+2*bit, p,q,x,y);

    cout << p << ' ' << q << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}