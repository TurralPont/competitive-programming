#include <iostream>
#include <vector>

using namespace std;

inline int IZDA(int n) { return 2 * n; };
inline int DCHA(int n) { return 2 * n + 1; };

// Sacado de la clase Formacion Medio OIE 2024 de Marco Antonio Gómez Martínez (Universidad Complutense de Madrid)
// Mas tarde realizare uno propio de memoria siguiendo este como ejemplo

struct segment_tree {

	vector<int> st; // OP
	int numElems; // En vector percibido (0..numElems-1)

	segment_tree(int n) : numElems(n), st(4 * n, 0) {} // OP
	segment_tree(const vector<int> &v) : numElems(v.size()), st(4 * v.size(), 0) {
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

	void update(int pos, int val) {
		update(1, 0, numElems - 1, pos, val);
	}

	void update(int node, int l, int r, int pos, int val) {

		// Sanity-check: la posición cae dentro del rango del nodo
		assert((l <= pos) && (pos <= r));

		if (l == r) {
			// Caso base: representamos esa posición
			st[node] = val; // OP
			return;
		}

		// Actualizamos el hijo afectado
		int m = (l + r) / 2;

		if (pos <= m)
			// Posición en el hijo izquierdo
			update(IZDA(node), l, m, pos, val);
		else
			// Posición en el hijo derecho
			update(DCHA(node), m + 1, r, pos, val);

		// Actualizamos nuestra información
		st[node] = st[IZDA(node)] + st[DCHA(node)]; // OP
	}

};
