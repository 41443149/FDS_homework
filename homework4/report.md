# 41443149
### 題目 多項式
## 解題說明

1.問題描述:

將多項式從陣列改為含表頭節點的環狀鏈結串列，問題是環狀指標接錯或走訪終止條件沒設好，讓串列斷裂或陷入無窮迴圈，在複製多項式和透過可用空間串列回收、重用節點時，如果舊的連結沒清乾淨或沒有複製好，容易造成資料互相干擾或記憶體管理出錯。加減乘運算時同次方項抵消為零的清理、次方遞減順序的維持，以及輸入輸出必須符合題目規定的項數與係數、次方格式。
  
2.解題策略

先用表頭節點把環狀鏈結串列的空與非空情況統一，只要繞回起點就代表結束，並把複製、賦值與可用空間串列的節點回收先理順避免記憶體出錯。在加減法時同時比較兩邊次方、抵消為零的項次直接跳過不建節點，乘法則透過逐項相乘再搭配加法合併同類項並維持順序。
 
## 程式實作

```cpp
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

```

## 效能分析
| 函式 | 時間複雜度 | 空間複雜度 | 說明 |
|----------|--------------|----------|----------|
| GetNode           | O(1) 				| O(1)                  | 僅有可用節點 av 時直接抽用，否則 new 一個節點，皆為常數時間|
| Chain()           | O(1) 				| O(1)                  | O(1) 僅配置 header 或建立迭代器指標，不需走訪串列|
| Chain  / operator=| O(k^2)        | O(k)              | 複製 k 個節點，每次呼叫 InsertBack 又要走訪目前已插入的節點|
| Polynomial  / operator=  | O(k^2) 			| O(k             |內部直接呼叫 Chain 的 operator=                     |
| operator>>   | O(n^2)     		| O(n)           | 讀入 n 項並呼叫 InsertBack n 次，每次尾插都要走訪串列| 
| operator<<   | O(k)      			| O(1)         |O(1)走訪環狀串列一圈輸出各項，並視 exp 決定輸出格式| 
| operator+ / operator- | O((m+n)^2) 			| O(m+n)  | 雙指標合併需走訪兩串列共約 m+n 次，但每新增一項呼叫 InsertBack 會再往回走訪結果串列| 
| operator*    | O(m^2 n^2)| O(mn)                 | 外層走訪m項、內層走訪 n 項產生 tempPoly，每次又做 c = c + tempPoly，項數多時成長快| 

## 測試與驗證
| 測試案例 | 輸入多項式p1 | 輸入多項式p2 | 相加輸出 | 相減輸出 | 相乘輸出 |
|----------|--------------|----------|----------|----------|
| 測試一   |  3 2 3 -4 1 5 0       | 3 3 2 4 1 -5 0    |   2x^3 + 3x^2 |    2x^3 - 3x^2 - 8x + 10  |6x^5 + 8x^4 - 22x^3 - x^2 + 40x - 25|
| 測試二   |   2 3 2 -5 0   | 2 3 2 -5 0 |    6x^2 - 10   | 0        |  9x^4 - 30x^2 + 25     |
| 測試三   |   0      | 1 -2 3  |     -2x^3        | 2x^3        |0|

## 申論及開發報告

完成多項式鏈接串列作業後，以前寫陣列只要顧好格子號碼跟大小就好，換成環狀鏈結串列之後，每個節點都靠指標連在一起，少接一條線或鏈接程式寫錯，程式就會卡住或少算東西。還有複製多項式、把用不到的節點收進可用空間串列、加減乘時把係數變零的項次拿掉，很多小細節都要很小心。不過一步一步把每個功能拆開寫、寫完就測試之後，其實也沒有想像的難，更懂指標一點了。

