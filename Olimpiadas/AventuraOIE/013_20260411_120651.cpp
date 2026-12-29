#include <bits/stdc++.h>

using namespace std;

#define int long long

void say(int i, int j, int k, vector<int> & biy){
    cout << "! ";
    cout << biy[i] << ' ' << biy[j] << ' ' << biy[k] << endl << flush;
    
    int x; cin >> x;
    if(x == -1) exit(0);
}

int ask(int l, int r, vector<int> & biy){
    cout << "? " << r-l+1 << ' ';
    for (int i=l; i<=r; ++i) cout << biy[i] << ' ';
    cout << endl << flush;

    int x; cin >> x;
    if(x == -1) exit(0);
    return x;
}

int ask(int i, int j, int k, vector<int> & biy){
    cout << "? 3 ";
    cout << biy[i] << ' ' << biy[j] << ' ' << biy[k] << endl << flush;

    int x; cin >> x;
    if(x == -1) exit(0);
    return x;
}

int ask2(int l, int r, int b, vector<int> & biy){
    cout << "? " << r-l+2 << ' ' << biy[b] << ' ';
    for (int i=l; i<=r; ++i) cout << biy[i] << ' ';
    cout << endl << flush;

    int x; cin >> x;
    if(x == -1) exit(0);
    return x;
}

void solve(){
    int N; cin >> N;
    N = 2*N+1;

    mt19937 rng(time(nullptr));
    
    vector<int> biy(N);
    for (int i=0; i<N; ++i) biy[i]=i+1;
    shuffle(biy.begin(), biy.end(), rng);

    int l=1, r=N-1, mid; // l no r si
    while (l+1 < r){
        mid = (l+r)/2;

        int K = ask(0, mid, biy);
        int d = mid+1;

        if (K % 2 != d % 2){
            r = mid;
        } else {
            l = mid;
        }
    }

    int b=r;
    l = 0, r=b-1;
    while (l+1 < r){ // l si r no
        mid = (l+r)/2;


        int K = ask(mid, b, biy);
        int d = b-mid+1;

        if (K % 2 != d % 2){
            l = mid;
        } else {
            r = mid;
        }
    }


    int a=l;
    l=a, r=b-1;
    while (l+1 < r){ // l no r si
        mid = (l+r)/2;
    
        int K = ask2(a, mid, b, biy);
        int d = mid-a+2;

        if (K % 2 != d % 2){
            r = mid;
        } else {
            l = mid;
        }
    }
    int c = r;

    say(a,b,c, biy);
}

signed main(){
    int T; cin >> T;
    while(T--) solve();
    return 0;
}