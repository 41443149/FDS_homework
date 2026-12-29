#include<istream>
using namespace std;

struct Triple { int row, col, value; };
class Matrix;
class MatrixNode {
	friend class Matrix;
	friend istream& operator>>(istream&, Matrix&);
private:
	MatrixNode* down, * right;
	bool head;
	union {
		MatrixNode* next;
		Triple triple;
	};
	MatrixNode(bool, Triple*);
};
MatrixNode::MatrixNode(bool b, Triple* t) {
	head = b;
	if (b) { right = down = this; }
	else triple = *t;
}
class Matrix {
	friend istream& operator>>(istream&, Matrix&);
public:
	~Matrix();
private:
	MatrixNode* headnode;
};

istream& operator>>(istream& is, Matrix& matrix) {
	Triple s;
	is >> s.row >> s.col >> s.value;
	int p = max(s.row, s.col);
	matrix.headnode = new MatrixNode(false, &s);
	if (p == 0) {
		matrix.headnode->right = matrix.headnode;
		return is;
	}
	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; i++) head[i] = new MatrixNode(true, 0);
	int currentRow = 0;
	int MatrixNode* last = head[0];
	for (i = 0; i < s.value; i++) {
		Triple t;
		is >> t.row >> t.col >> t.value;
		if(t.row>currentRow)
	}
}

int main() {
	
}
