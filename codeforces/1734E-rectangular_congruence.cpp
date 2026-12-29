#include <iostream>
#include <vector>

using namespace std;

/*
a_{r1,c1} + a_{r2,c2} =/= a_{r1,c2} + a_{r2,c1} (mod n)
(a_{r1,c1}+k) + a_{r2,c2} =/= a_{r1,c2} + (a_{r2,c1} + k) (mod n) (sumamos a una columna k, o row)

tomamos a_{i,j} = i*j (triple historico)
r1c1 + r2c2 =/= r1c2 + r2c1 (mod n)
c1(r1 - r2) =/= c2(r1 - r2) (mod n)

Para ver que (r1-r2) tiene inverso modular módulo n, 
es equivalente a que (r1-r2) y n son coprimos.
Como n es primo, lo único que rompería esto sería
si (r1-r2) fuese múltiplo de n, pero como 0 <= r1, r2 < n ==>
-(n-1) < (r1-r2) < n-1 y r1 =/= r2 ==> (r1-r2) =/= 0

c1 =/= c2 (mod n)
Esto ya se da por hecho
*/

void solve(){
    int N; cin >> N;

    vector<int> a(N); 
    for (int & x : a) cin >> x;

    for (int i=0; i<N; ++i){
        int plus = a[i] - i*i;
        for (int j=0; j<N; ++j){
            cout << ((i*j + plus) % N + N)%N << ' ';
        }
        cout << '\n';
    }
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	solve();
	return 0;
}