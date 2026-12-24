#include <iostream>
#include <vector>
#include <string>
using namespace std;

template <class T>
class TreeNode {
public:
	T data;
	TreeNode<T>* left;
	TreeNode<T>* right;
	TreeNode(const T& x) : data(x), left(nullptr), right(nullptr) {}
};

template <class T>
class BinarySearchTree {
private:
	TreeNode<T>* root;

	TreeNode<T>* DeleteNode(TreeNode<T>* node, const T& value) {
		if (!node) return nullptr;
		if (value < node->data)
			node->left = DeleteNode(node->left, value);
		else if (value > node->data)
			node->right = DeleteNode(node->right, value);
		else {
			if (node->left == nullptr) {
				TreeNode<T>* next = node->right;
				delete node;
				return next;
			}
			if (node->right == nullptr) {
				TreeNode<T>* next = node->left;
				delete node;
				return next;
			}
			TreeNode<T>* successor = node->right;
			while (successor->left != nullptr)
				successor = successor->left;
			node->data = successor->data;
			node->right = DeleteNode(node->right, successor->data);
		}
		return node;
	}

	int GetHeight(TreeNode<T>* node) const {
		if (!node) return 0;
		int lh = GetHeight(node->left);
		int rh = GetHeight(node->right);
		return 1 + (lh > rh ? lh : rh);
	}

	void FillTree(TreeNode<T>* node, int row, int left, int right, vector<string>& lines) const {
		if (!node) return;
		int mid = (left + right) / 2;
		string s = to_string(node->data);
		int start = mid - (int)s.size() / 2;
		for (int i = 0; i < (int)s.size(); i++)
			lines[row][start + i] = s[i];

		if (node->left) {
			lines[row + 1][(mid + (left + mid) / 2) / 2] = '/';
			FillTree(node->left, row + 2, left, mid, lines);
		}
		if (node->right) {
			lines[row + 1][(mid + (mid + right) / 2) / 2] = '\\';
			FillTree(node->right, row + 2, mid, right, lines);
		}
	}

public:
	BinarySearchTree() : root(nullptr) {}

	bool Search(const T& value) const {
		TreeNode<T>* current = root;
		while (current != nullptr) {
			if (value == current->data)
				return true;
			if (value < current->data)
				current = current->left;
			else
				current = current->right;
		}
		return false;
	}

	void Insert(const T& value) {
		if (root == nullptr) {
			root = new TreeNode<T>(value);
			return;
		}
		TreeNode<T>* parent = nullptr;
		TreeNode<T>* current = root;
		while (current != nullptr) {
			parent = current;
			if (value < current->data)
				current = current->left;
			else
				current = current->right;
		}
		if (value < parent->data)
			parent->left = new TreeNode<T>(value);
		else
			parent->right = new TreeNode<T>(value);
	}

	void Delete(const T& value) {
		root = DeleteNode(root, value);
	}

	void PrintTree() const {
		if (!root) {
			cout << "(空樹)" << endl;
			return;
		}
		int h = GetHeight(root);
		int width = 4 * (1 << (h - 1));
		vector<string> lines(h * 2 - 1, string(width, ' '));
		FillTree(root, 0, 0, width, lines);
		for (const string& line : lines)
			cout << line << endl;
	}
};

int main() {
	BinarySearchTree<int> bst;

	int n;
	cout << "請輸入要建立幾個數字：";
	cin >> n;

	for (int i = 0; i < n; i++) {
		int num;
		cout << "請輸入第 " << i + 1 << " 個數字：";
		cin >> num;
		bst.Insert(num);
	}

	int choice;
	while (true) {
		cout << "\n========== BST 功能選單 ==========" << endl;
		cout << "1. Search 搜尋節點" << endl;
		cout << "2. Insert 插入節點" << endl;
		cout << "3. Delete 刪除節點" << endl;
		cout << "4. 顯示 BST 樹狀結構" << endl;
		cout << "0. 結束" << endl;
		cout << "請選擇：";
		cin >> choice;

		if (choice == 0) break;

		int value;
		switch (choice) {
		case 1:
			cout << "請輸入要搜尋的數值：";
			cin >> value;
			if (bst.Search(value))
				cout << "Found" << endl;
			else
				cout << "Not Found" << endl;
			break;

		case 2:
			cout << "請輸入要插入的數值：";
			cin >> value;
			bst.Insert(value);
			cout << "插入完成！" << endl;
			break;

		case 3:
			cout << "請輸入要刪除的數值：";
			cin >> value;
			bst.Delete(value);
			cout << "刪除完成！" << endl;
			break;

		case 4:
			cout << "\n目前 BST 樹狀結構：" << endl;
			bst.PrintTree();
			break;

		default:
			cout << "無效的選項！" << endl;
			break;
		}
	}

	return 0;
}
