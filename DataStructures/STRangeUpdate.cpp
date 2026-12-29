#include <iostream>
#include <vector>
#include <assert.h>

using namespace std;

// Sacado de la clase Formacion Medio OIE 2024 de Marco Antonio Gómez Martínez (Universidad Complutense de Madrid)
// Mas tarde realizare uno propio de memoria siguiendo este como ejemplo

inline int IZDA(int n) { return 2 * n; };
inline int DCHA(int n) { return 2 * n + 1; };

struct segment_tree { 
	vector<int> st; // OP
	vector<int> pending; // OP
	int numElems; // En vector percibido (0..numElems-1)

	segment_tree(int n) : numElems(n), st(4 * n, 0), pending(4*n, 0) {} // OP
	segment_tree(const vector<int>& v) : numElems(v.size()), st(4 * v.size(), 0), pending(4 * v.size(), 0) {
		init(v, 1, 0, numElems-1);
	} // OP


	void init(const vector<int>& v, int node, int l, int r) {
		if (l == r) {
			// Hoja
			st[node] = v[l]; // OP
			return;
		}

		int m = (l + r) / 2;
		init(v, IZDA(node), l, m);
		init(v, DCHA(node), m + 1, r);
		st[node] = st[IZDA(node)] + st[DCHA(node)]; // OP
	}

	int query(int a, int b) {
		return query(1, 0, numElems - 1, a, b);
	}

	int query(int node, int l, int r, int a, int b) {
		// Sanity-check: parte del rango a actualizar toca el nodo
		assert((l <= b) && (a <= r));

		// Resolvemos cualquier operación pendiente
		solvePendingUpdates(node, l, r);

		// Resto queda igual

		if ((a <= l) && (r <= b)) {
			// El nodo está dentro del rango consultado
			return st[node];
		}

		// Consultamos los hijos
		int m = (l + r) / 2;

		int izda, dcha;

		if (a <= m)
			// Rango toca hijo izquierdo
			izda = query(IZDA(node), l, m, a, b);
		if (m < b)
			// Rango toca hijo derecho
			dcha = query(DCHA(node), m + 1, r, a, b);

		// Combinamos
		if (b <= m)
			// Solo hijo izquierdo
			return izda;
		if (m < a)
			// Solo hijo derecho
			return dcha;

		return izda + dcha; // OP
	}

	void updateRange(int a, int b, int val) {
		updateRange(1, 0, numElems - 1, a, b, val);
	}

	// Al salir, el nodo no tendrá operaciones pendientes
	void updateRange(int node, int l, int r, int a, int b, int val) {

		solvePendingUpdates(node, l, r);

		if ((b < l) || (r < a))
			// La actualización no nos afecta
			return;

		if ((a <= l) && (r <= b)) {
			// Actualización afecta por completo
			addPendingUpdate(node, l, r, val);
			// Eliminamos operaciones pendientes
			solvePendingUpdates(node, l, r);
			return;
		}

		// Caso recursivo. Actualizamos ambos hijos
		// (garantizamos que no les quedan operaciones por resolver)
		int m = (l + r) / 2;
		updateRange(IZDA(node), l, m, a, b, val);
		updateRange(DCHA(node), m+1, r, a, b, val);

		// Actualizamos nuestra información
		st[node] = st[IZDA(node)] + st[DCHA(node)]; // OP
	}


	void addPendingUpdate(int node, int l, int r, int val) {
		pending[node] += val;
	}

	void solvePendingUpdates(int node, int l, int r) {
		if (pending[node] == 0)
			return;

		// Actualizamos el nodo
		st[node] += (r - l + 1) * pending[node]; // OP
		// Trasladamos a los hijos (si tenemos)
		if (l != r) {
			int m = (l + r) / 2;
			addPendingUpdate(IZDA(node), l, m, pending[node]);
			addPendingUpdate(DCHA(node), m + 1, r, pending[node]);
		}

		// Borramos operaciones pendientes
		pending[node] = 0; // OP
	}
};

int main(){
	cout << "help\n";
	return 0;
}