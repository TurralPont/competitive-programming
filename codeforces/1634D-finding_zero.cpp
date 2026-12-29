#include <iostream>

using namespace std;

int ask(int i, int j, int k){
    cout << "? " << i << ' ' << j << ' ' << k << endl << flush;

    int x; cin >> x;
    if (x == -1) exit(0);
    return x;
}

void say(int i, int j){
    cout << "! " << i << ' ' << j << endl << flush;
}

void solve(){
    int N; cin >> N;

    int vals[4] = {ask(2,3,4), ask(1,3,4), ask(1,2,4), ask(1,2,3)};
    int l=-1, m, r;

    int mx=0, cnt=0;
    for (int i=0; i<4; ++i){
        if (vals[i] == mx){
            ++cnt;
        } else if (vals[i] > mx){
            cnt = 1;
            mx = vals[i];
        }
    }

    if (cnt == 1){
        for (int i=0; i<4; ++i){
            if (vals[i] == mx){
                l = i +1;
                r = (i+1)%4 +1;
                m = (i+2)%4 +1;
                break;
            }
        }
    } else if (cnt == 2){
        for (int i=0; i<4; ++i){
            if (vals[i] == mx){
                m = i +1;
            } else if (vals[i] != mx){
                if (l == -1){
                    l = i +1;
                } else {
                    r = i +1;
                }
            }
        }
    } else if (cnt == 3){
        for (int i=0; i<4; ++i){
            if (vals[i] != mx){
                l = i +1;
                r = (i+1)%4 +1;
                m = (i+2)%4 +1;
                break;
            } 
        }
    } else if (cnt == 4){
        l = 1;
        r = 2;
        m = 3;
    }

    for (int i=5; i<=N; ++i){
        int wr = ask(i, m, r);
        int wl = ask(i, m, l);

        if (wr <= mx && wl <= mx) continue;
        
        if (wr >= wl){
            mx = wr;
            l = i;
        } else {
            mx = wl;
            r = i;
        }
    }

    say(l, r);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}