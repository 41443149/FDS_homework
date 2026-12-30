# 41443149
### 題目 稀疏矩陣
## 解題說明

1.問題描述:

將稀疏矩陣改以含標頭節點的雙向（列與行）環狀鏈結串列來表示，只儲存非零元素以節省空間。實作上最大的挑戰在於每個非零節點同時屬於某一列的 `right` 環狀串列與某一行的 `down` 環狀串列，只要有一個指標漏接、標頭的 `next` 未初始化，或是迴圈邊界寫錯，走訪時就會斷裂或陷入無窮迴圈。此外還必須處理深拷貝、指定運算子的舊節點清理、解構子將節點歸還至可用空間串列 `av`、加減乘運算中數值抵銷為零時不建立節點、維度不合的檢查、轉置後的列行順序維持，以及主程式透過 `switch` 選單互動與完整二維矩陣格式的輸入輸出。

2.解題策略:

以一個總標頭 `headnode` 紀錄矩陣的總列數、總行數與非零項數，並配置 `p = max(row, col)` 個共用標頭節點同時作為各列與各行的環狀串列起點，初始皆指向自身以統一空列、空行與一般情況的終止條件。建表時利用 `last` 追蹤目前列的尾端，並暫時借用標頭節點的 `next` 紀錄各行尾端，讓節點能在一次走訪內同時完成列與行的尾插，最後再將所有環狀指標封閉並把標頭串回 `headnode`。記憶體管理上，解構子直接將每列環狀串列整條併入可用空間串列 `av`，`operator=` 則結合拷貝建構子與 `swap` 自動完成深拷貝與舊節點回收；加法採逐列雙指標合併並跳過總和為零的項，減法將右矩陣複製變號後重用加法，乘法利用左矩陣的列（`right`）搭配右矩陣的行（`down`）做雙指標內積，轉置則沿著原矩陣的 `down` 行串列依序走訪並交換行列座標，不需額外排序即可維持新矩陣的列優先順序。
 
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

設矩陣維度為 `r × c`、非零項數為 `t`、標頭數 `p = max(r, c)`（二元運算中設 `A` 為 `m × n` 且含 `tA` 個非零項，`B` 為同維度或 `n × q` 且含 `tB` 個非零項，結果含 `tC` 個非零項）：

| 函式 | 時間複雜度 | 空間複雜度 | 說明 |
|----------|--------------|----------|----------|
| `MatrixNode()` | O(1) | O(1) | 建立單一標頭或資料節點並初始化 `right`、`down`、`next` 或 `triple` |
| `Matrix()` | O(1) | O(1) | 預設建構子，僅將 `headnode` 初始化為 `nullptr` |
| `operator>>` | O(r * c) | O(p + t) | 依序讀入 `r × c` 個矩陣元素，過濾 `0` 後直接尾插建立 `p` 個標頭與 `t` 個非零節點 |
| `operator<<` | O(r * c) | O(1) | 逐列搭配 `right` 指標走訪 `r × c` 個座標，有節點輸出值、缺項補 `0` |
| `Matrix(const Matrix&)` | O(p + t) | O(p + t) | 建立 `p` 個新標頭並逐列走訪原矩陣一次，深拷貝 `t` 個非零節點 |
| `operator=` | O(p_a + t_a + p_old) | O(p_a + t_a) | 呼叫拷貝建構子建立副本後與 `headnode` 交換，舊節點隨暫存物件解構以 O(p_old) 併回 `av` |
| `~Matrix()` | O(p) | O(1) | 走訪 `p` 個標頭節點，每列環狀串列皆以 O(1) 斷開並整條串入可用空間串列 `av` |
| `operator+` | O(p + tA + tB) | O(p + tC) | 逐列以雙指標同步合併兩矩陣的 `right` 列串列，相加為 `0` 的項直接略過 |
| `operator-` | O(p + tA + tB) | O(p + tB + tC) | 先深拷貝 `b` 並走訪將 `tB` 個非零項變號，再呼叫 `operator+` 完成合併 |
| `operator*` | O(q * tA + m * tB + m * q) | O(max(m, q) + q + tC) | 外層略過 `A` 的空列，對非空列 `i` 與 `B` 的第 `j` 行（`down`）做雙指標內積，最壞情況為 O(m * n * q) |
| `Transpose()` | O(p + t) | O(p + t) | 沿原矩陣各行的 `down` 串列依序走訪 `t` 個節點並交換 `(row, col)`，直接依新列遞增建表 |

## 測試與驗證

| 測試案例 | 輸入矩陣 A | 輸入矩陣 B | 相加 (A + B) | 相減 (A - B) | 相乘 (A * B) | 轉置 (A^T / B^T) |
|----------|--------------|----------|----------|----------|----------|----------|
| 測試一（課堂不同維度範例） | `2 3`<br>`0 3 0`<br>`0 4 0` | `3 3`<br>`1 0 0`<br>`0 4 3`<br>`0 0 0` | `Error: Dimension mismatch.` | `Error: Dimension mismatch.` | `0 12 9`<br>`0 16 12` | `A^T`:<br>`0 0`<br>`3 4`<br>`0 0`<br>`B^T`:<br>`1 0 0`<br>`0 4 0`<br>`0 3 0` |
| 測試二（同維度含正負抵銷） | `3 3`<br>`5 0 -3`<br>`0 4 0`<br>`7 0 0` | `3 3`<br>`-5 2 0`<br>`0 6 0`<br>`0 0 -1` | `0 2 -3`<br>`0 10 0`<br>`7 0 -1` | `10 -2 -3`<br>`0 -2 0`<br>`7 0 1` | `-25 10 3`<br>`0 24 0`<br>`-35 14 0` | `A^T`:<br>`5 0 7`<br>`0 4 0`<br>`-3 0 0`<br>`B^T`:<br>`-5 0 0`<br>`2 6 0`<br>`0 0 -1` |
| 測試三（相同矩陣相減為全零） | `2 2`<br>`1 1`<br>`2 -2` | `2 2`<br>`1 1`<br>`2 -2` | `2 2`<br>`4 -4` | `0 0`<br>`0 0` | `3 -1`<br>`-2 6` | `A^T` / `B^T`:<br>`1 2`<br>`1 -2` |

## 申論及開發報告

完成這次稀疏矩陣鏈結串列作業後，明顯感受到它比單一方向的環狀串列複雜許多。以前用二維陣列存矩陣時只要用兩個索引就能直接存取元素，改成十字交叉的環狀鏈結串列後，每個非零節點同時要顧好往右的 `right` 跟往下的 `down` 兩條線，而且標頭節點還利用 `union` 在建表時暫存每行的尾端指標、建完後才改串下一個標頭。一開始如果標頭的 `next` 忘了先指向自己，或是串接標頭陣列時迴圈多跑一格越界，程式馬上就會當機。另外像解構子把整列環狀串列一次接回可用空間串列 `av`、加減乘把抵銷成零的項跳過不建節點，以及轉置時改沿著 `down` 走訪就能自然排好新列順序，這些設計都很巧妙。透過把輸入輸出、拷貝、加減乘與轉置一個個拆開配合 `switch` 選單測試，對多指標結構與記憶體回收的操作又更熟練了。

