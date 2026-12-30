#include <algorithm>
#include <iostream>

using namespace std;

// 儲存非零項 (列, 行, 值)；在 headnode 中存 (總列數, 總行數, 非零項數)
struct Triple { int row, col, value; };
class Matrix;

class MatrixNode {
	friend class Matrix;
	friend istream& operator>>(istream&, Matrix&);
	friend ostream& operator<<(ostream&, const Matrix&);
private:
	MatrixNode* down, * right;
	bool head;
	union {
		MatrixNode* next; // 標頭節點用：串接下一個標頭（建置時暫存該行尾端）
		Triple triple;    // 資料節點／headnode 用：存放三元組
	};
	MatrixNode(bool, Triple*);
};

MatrixNode::MatrixNode(bool b, Triple* t) {
	head = b;
	if (b) right = down = next = this; // 標頭節點初始指向自己形成環狀
	else {
		right = down = nullptr;
		triple = t ? *t : Triple{ 0, 0, 0 };
	}
}

class Matrix {
	friend istream& operator>>(istream&, Matrix&);       // (a) 輸入
	friend ostream& operator<<(ostream&, const Matrix&); // (b) 輸出
public:
	Matrix() : headnode(nullptr) {}
	Matrix(const Matrix& a);                             // (c) 拷貝建構子
	const Matrix& operator=(const Matrix& a);            // (d) 指定運算子
	~Matrix();                                           // (e) 解構子
	Matrix operator+(const Matrix& b) const;             // (f) 加法
	Matrix operator-(const Matrix& b) const;             // (g) 減法
	Matrix operator*(const Matrix& b) const;             // (h) 乘法
	Matrix Transpose() const;                            // (i) 轉置
private:
	MatrixNode* headnode;
	static MatrixNode* av; // 可用空間串列 (Available-Space List)
};

MatrixNode* Matrix::av = nullptr;

// (c) 拷貝建構子：逐列深拷貝 a 的所有節點
Matrix::Matrix(const Matrix& a) : headnode(nullptr) {
	if (!a.headnode) return;
	Triple s = a.headnode->triple;
	int p = (s.row > 0 && s.col > 0) ? max(s.row, s.col) : 0;
	headnode = new MatrixNode(false, &s);
	if (p == 0) { headnode->right = headnode; return; }

	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; i++) head[i] = new MatrixNode(true, 0);

	int currentRow = 0;
	MatrixNode* last = head[0], * rowH = a.headnode->right;
	for (int r = 0; r < s.row; r++, rowH = rowH->next) {
		for (MatrixNode* cur = rowH->right; cur != rowH; cur = cur->right) {
			Triple t = cur->triple;
			if (t.row > currentRow) {
				last->right = head[currentRow];
				currentRow = t.row;
				last = head[currentRow];
			}
			last = last->right = new MatrixNode(false, &t);
			head[t.col]->next = head[t.col]->next->down = last;
		}
	}
	last->right = head[currentRow];
	for (int i = 0; i < s.col; i++) head[i]->next->down = head[i];
	for (int i = 0; i < p - 1; i++) head[i]->next = head[i + 1];
	head[p - 1]->next = headnode;
	headnode->right = head[0];
	delete[] head;
}

// (d) 指定運算子：建立副本並交換指標，舊節點由 tmp 解構自動歸還至 av
const Matrix& Matrix::operator=(const Matrix& a) {
	if (this != &a) {
		Matrix tmp(a);
		swap(headnode, tmp.headnode);
	}
	return *this;
}

// (e) 解構子：將所有節點以 O(max(row, col)) 整條併回可用空間串列 av
Matrix::~Matrix() {
	if (!headnode) return;
	MatrixNode* x = headnode->right;
	headnode->right = av;
	av = headnode;
	while (x != headnode) {
		MatrixNode* nx = x->next, * y = x->right;
		x->right = av;
		av = y;
		x = nx;
	}
	headnode = nullptr;
}

// (f) 加法：逐列雙指標合併 A 與 B 的非零項
Matrix Matrix::operator+(const Matrix& b) const {
	Matrix res;
	if (!headnode || !b.headnode ||
		headnode->triple.row != b.headnode->triple.row ||
		headnode->triple.col != b.headnode->triple.col) {
		cout << "Error: Dimension mismatch.\n";
		return res;
	}
	Triple s = { headnode->triple.row, headnode->triple.col, 0 };
	int p = (s.row > 0 && s.col > 0) ? max(s.row, s.col) : 0;
	res.headnode = new MatrixNode(false, &s);
	if (p == 0) { res.headnode->right = res.headnode; return res; }

	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; i++) head[i] = new MatrixNode(true, 0);

	int currentRow = 0, terms = 0;
	MatrixNode* last = head[0], * aH = headnode->right, * bH = b.headnode->right;
	for (int r = 0; r < s.row; r++, aH = aH->next, bH = bH->next) {
		MatrixNode* pA = aH->right, * pB = bH->right;
		while (pA != aH || pB != bH) {
			Triple t = { r, 0, 0 };
			if (pB == bH || (pA != aH && pA->triple.col < pB->triple.col)) {
				t = pA->triple; pA = pA->right;
			}
			else if (pA == aH || pB->triple.col < pA->triple.col) {
				t = pB->triple; pB = pB->right;
			}
			else {
				t = { r, pA->triple.col, pA->triple.value + pB->triple.value };
				pA = pA->right; pB = pB->right;
			}
			if (t.value != 0) { // 相加抵銷為 0 則不建立節點
				if (t.row > currentRow) {
					last->right = head[currentRow];
					currentRow = t.row;
					last = head[currentRow];
				}
				last = last->right = new MatrixNode(false, &t);
				head[t.col]->next = head[t.col]->next->down = last;
				terms++;
			}
		}
	}
	res.headnode->triple.value = terms;
	last->right = head[currentRow];
	for (int i = 0; i < s.col; i++) head[i]->next->down = head[i];
	for (int i = 0; i < p - 1; i++) head[i]->next = head[i + 1];
	head[p - 1]->next = res.headnode;
	res.headnode->right = head[0];
	delete[] head;
	return res;
}

// (g) 減法：複製 b 並將非零項變號，直接透過 operator+ 計算 *this + (-b)
Matrix Matrix::operator-(const Matrix& b) const {
	if (!headnode || !b.headnode ||
		headnode->triple.row != b.headnode->triple.row ||
		headnode->triple.col != b.headnode->triple.col) {
		cout << "Error: Dimension mismatch.\n";
		return Matrix();
	}
	Matrix negB(b);
	MatrixNode* rowH = negB.headnode->right;
	for (int r = 0; r < negB.headnode->triple.row; r++, rowH = rowH->next)
		for (MatrixNode* cur = rowH->right; cur != rowH; cur = cur->right)
			cur->triple.value = -cur->triple.value;
	return *this + negB;
}

// (h) 乘法：以 A 的第 i 列(right) 與 B 的第 j 行(down) 做雙指標內積
Matrix Matrix::operator*(const Matrix& b) const {
	Matrix res;
	if (!headnode || !b.headnode || headnode->triple.col != b.headnode->triple.row) {
		cout << "Error: Dimension mismatch.\n";
		return res;
	}
	int m = headnode->triple.row, n = headnode->triple.col, q = b.headnode->triple.col;
	int p = (m > 0 && n > 0 && q > 0) ? max(m, q) : 0;
	Triple s = { p ? m : 0, p ? q : 0, 0 };
	res.headnode = new MatrixNode(false, &s);
	if (p == 0) { res.headnode->right = res.headnode; return res; }

	MatrixNode** bCol = new MatrixNode * [q];
	MatrixNode* curB = b.headnode->right;
	for (int j = 0; j < q; j++, curB = curB->next) bCol[j] = curB;

	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; i++) head[i] = new MatrixNode(true, 0);

	int currentRow = 0, terms = 0;
	MatrixNode* last = head[0], * aH = headnode->right;
	for (int i = 0; i < m; i++, aH = aH->next) {
		if (aH->right == aH) continue;
		for (int j = 0; j < q; j++) {
			MatrixNode* pA = aH->right, * pB = bCol[j]->down;
			int sum = 0;
			while (pA != aH && pB != bCol[j]) {
				if (pA->triple.col == pB->triple.row) { sum += pA->triple.value * pB->triple.value; pA = pA->right; pB = pB->down; }
				else if (pA->triple.col < pB->triple.row) pA = pA->right;
				else pB = pB->down;
			}
			if (sum != 0) {
				Triple t = { i, j, sum };
				if (t.row > currentRow) {
					last->right = head[currentRow];
					currentRow = t.row;
					last = head[currentRow];
				}
				last = last->right = new MatrixNode(false, &t);
				head[t.col]->next = head[t.col]->next->down = last;
				terms++;
			}
		}
	}
	delete[] bCol;
	res.headnode->triple.value = terms;
	last->right = head[currentRow];
	for (int i = 0; i < q; i++) head[i]->next->down = head[i];
	for (int i = 0; i < p - 1; i++) head[i]->next = head[i + 1];
	head[p - 1]->next = res.headnode;
	res.headnode->right = head[0];
	delete[] head;
	return res;
}

// (i) 轉置：沿原矩陣的行(down)逐行走訪並交換 (row, col)，結果自動依新列遞增
Matrix Matrix::Transpose() const {
	Matrix res;
	if (!headnode) return res;
	int r = headnode->triple.row, c = headnode->triple.col;
	int p = (r > 0 && c > 0) ? max(c, r) : 0;
	Triple s = { c, r, headnode->triple.value };
	res.headnode = new MatrixNode(false, &s);
	if (p == 0) { res.headnode->right = res.headnode; return res; }

	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; i++) head[i] = new MatrixNode(true, 0);

	int currentRow = 0;
	MatrixNode* last = head[0], * colH = headnode->right;
	for (int j = 0; j < c; j++, colH = colH->next) {
		for (MatrixNode* cur = colH->down; cur != colH; cur = cur->down) {
			Triple t = { cur->triple.col, cur->triple.row, cur->triple.value };
			if (t.row > currentRow) {
				last->right = head[currentRow];
				currentRow = t.row;
				last = head[currentRow];
			}
			last = last->right = new MatrixNode(false, &t);
			head[t.col]->next = head[t.col]->next->down = last;
		}
	}
	last->right = head[currentRow];
	for (int i = 0; i < r; i++) head[i]->next->down = head[i];
	for (int i = 0; i < p - 1; i++) head[i]->next = head[i + 1];
	head[p - 1]->next = res.headnode;
	res.headnode->right = head[0];
	delete[] head;
	return res;
}

// (a) 輸入運算子：先輸入矩陣維度 (row col)，再輸入 row × col 個元素並將非 0 項轉為環狀鏈結節點
istream& operator>>(istream& is, Matrix& matrix) {
	{ Matrix tmp; swap(matrix.headnode, tmp.headnode); } // 先透過解構回收舊節點
	Triple s = { 0, 0, 0 };
	if (!(is >> s.row >> s.col)) return is;
	int p = (s.row > 0 && s.col > 0) ? max(s.row, s.col) : 0;
	matrix.headnode = new MatrixNode(false, &s);
	if (p == 0) {
		matrix.headnode->triple = { 0, 0, 0 };
		matrix.headnode->right = matrix.headnode;
		return is;
	}
	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; i++) head[i] = new MatrixNode(true, 0);

	int currentRow = 0, terms = 0;
	MatrixNode* last = head[0];
	for (int r = 0; r < s.row; r++) {
		for (int c = 0; c < s.col; c++) {
			int val;
			if (!(is >> val)) break;
			if (val == 0) continue; // 0 不建立節點
			Triple t = { r, c, val };
			if (t.row > currentRow) {
				last->right = head[currentRow];
				currentRow = t.row;
				last = head[currentRow];
			}
			last = last->right = new MatrixNode(false, &t);
			head[t.col]->next = head[t.col]->next->down = last;
			terms++;
		}
	}
	matrix.headnode->triple.value = terms;
	last->right = head[currentRow];
	for (int i = 0; i < s.col; i++) head[i]->next->down = head[i];
	for (int i = 0; i < p - 1; i++) head[i]->next = head[i + 1];
	head[p - 1]->next = matrix.headnode;
	matrix.headnode->right = head[0];
	delete[] head;
	return is;
}

// (b) 輸出運算子：依列優先、列內依行遞增印出完整矩陣（缺項補 0）
ostream& operator<<(ostream& os, const Matrix& m) {
	if (!m.headnode || m.headnode->triple.row <= 0 || m.headnode->triple.col <= 0) return os;
	int r = m.headnode->triple.row, c = m.headnode->triple.col;
	MatrixNode* rowH = m.headnode->right;
	for (int i = 0; i < r; i++, rowH = rowH->next) {
		MatrixNode* cur = rowH->right;
		for (int j = 0; j < c; j++) {
			if (cur != rowH && cur->triple.col == j) { os << cur->triple.value; cur = cur->right; }
			else os << 0;
			if (j + 1 < c) os << ' ';
		}
		os << '\n';
	}
	return os;
}

int main() {
	Matrix A, B;
	cout << "Enter Matrix A (row col, then elements):\n";
	cin >> A;
	cout << "Enter Matrix B (row col, then elements):\n";
	cin >> B;
	cout << '\n' << A << '\n' << B << '\n';

	int choice = -1;
	while (choice != 0) {
		cout << "1. (A + B)\n2. (A - B)\n3. (A * B)\n4. Transpose\n5. Show A and B\n0. Exit\nChoose: ";
		if (!(cin >> choice)) break;
		cout << '\n';
		switch (choice) {
		case 1: cout << (A + B) << '\n'; break;
		case 2: cout << (A - B) << '\n'; break;
		case 3: cout << (A * B) << '\n'; break;
		case 4: cout << "A^T:\n" << A.Transpose() << "\nB^T:\n" << B.Transpose() << '\n'; break;
		case 5: cout << A << '\n' << B << '\n'; break;
		case 0: break;
		default: cout << "Invalid choice.\n\n"; break;
		}
	}
	return 0;
}
