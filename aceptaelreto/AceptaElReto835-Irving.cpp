#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

int getX(char c){
    if (c == 'e'){
        return 1;
    } else if (c == 'o'){
        return -1;
    } else {
        return 0;
    }
}

int getY(char c){
    if (c == 'n'){
        return 1;
    } else if (c == 's'){
        return -1;
    } else {
        return 0;
    }
}

int readInt(int & i, string & s){
    int res=0;
    while (i < s.size() && s[i] != ' '){
        res = (res * 10) + s[i]-'0';
        ++i;
    }
    return res;
}

bool solve(){
    string in;
    getline(cin, in);
    if (!cin) return false;
    int N = in.size();

    vector<int> x(1,0), y(1,0);
    int posX=0, posY=0;
    for (int i=0; i<N; i++){
        char c = in[i];
        if (c == ' ') continue;

        int d;
        if (c < 'a'){
            i+=2;
            d = readInt(i, in);
            c += 'a'-'A';
        } else {
            d = 1;
        }

        posX += getX(c)*d;
        posY += getY(c)*d;

        x.push_back(posX);
        y.push_back(posY);
    }

    int M = x.size();
    int res=0;
    for (int i=0; i+1<M; ++i){
        res += x[i] * y[i+1];
        res -= y[i] * x[i+1];
    }
    res = abs(res);

    cout << res/2 << (res % 2 == 0 ? "\n" : ".5\n");
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while (solve());
    return 0;
}