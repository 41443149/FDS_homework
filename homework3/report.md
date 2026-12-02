# 41443149
### 題目 多項式
## 解題說明

1.問題描述:
 - 
  
2.解題策略
 - 
 
## 程式實作

```cpp
#include <iostream>
#include <cmath>
using namespace std;

template <class T> class Chain;
template <class T> class ChainIterator;
class Polynomial;

struct Term {
    int coef;
    int exp;

    Term() {
        coef = 0;
        exp = 0;
    }
    Term(int c, int e) {
        coef = c;
        exp = e;
    }
    Term Set(int c, int e) {
        coef = c;
        exp = e;
        return *this;
    }
};

template <class T>
class ChainNode {
    friend class Chain<T>;
    friend class ChainIterator<T>;
    friend class Polynomial;
    friend istream& operator>>(istream& is, Polynomial& x);
    friend ostream& operator<<(ostream& os, const Polynomial& x);
private:
    T data;
    ChainNode<T>* link;
public:
    ChainNode() {data = T();link = nullptr;}
    ChainNode(const T& d, ChainNode<T>* l = nullptr) {data = d;link = l;}
};

template <class T>
class ChainIterator {
private:
    ChainNode<T>* current;

public:
    ChainIterator(ChainNode<T>* startNode = nullptr) {current = startNode;}

    T& operator*() const {return current->data;}
    T* operator->() const {return &(current->data);}

    ChainIterator& operator++() {
        current = current->link;
        return *this;
    }
    ChainIterator operator++(int) {
        ChainIterator old = *this;
        current = current->link;
        return old;
    }

    bool operator!=(const ChainIterator right) const {return current != right.current;}
    bool operator==(const ChainIterator right) const {return current == right.current;}
};

template <class T>
class Chain {
    friend class Polynomial;
    friend istream& operator>>(istream& is, Polynomial& x);
    friend ostream& operator<<(ostream& os, const Polynomial& x);

public:
    typedef ChainIterator<T> iterator;

private:
    ChainNode<T>* header;
    static ChainNode<T>* av;
    static ChainNode<T>* GetNode(const T& d = T(), ChainNode<T>* l = nullptr) {
        ChainNode<T>* x;
        if (av != nullptr) {
            x = av;
            av = av->link;
            x->data = d;
            x->link = l;
        } 
        else {x = new ChainNode<T>(d, l);}
        return x;
    }

public:
    Chain() {
        header = GetNode();
        header->link = header;
    }
    Chain(const Chain<T>& other) {
        header = GetNode();
        header->link = header;
        for (iterator it = other.Begin(); it != other.End(); ++it) {
            InsertBack(*it);
        }
    }
    Chain<T>& operator=(const Chain<T>& other) {
        if (this != &other) {
            Clear();
            for (iterator it = other.Begin(); it != other.End(); ++it) {
                InsertBack(*it);
            }
        }
        return *this;
    }
    ~Chain() {
        if (header != nullptr) {
            ChainNode<T>* last = header;
            while (last->link != header) {
                last = last->link;
            }
            last->link = av;
            av = header;
            header = nullptr;
        }
    }
    void Clear() {
        if (header->link != header) {
            ChainNode<T>* first = header->link;
            ChainNode<T>* last = first;
            while (last->link != header) {
                last = last->link;
            }
            last->link = av;
            av = first;
            header->link = header;
        }
    }
    iterator Begin() const {
        return iterator(header->link);
    }
    iterator End() const {
        return iterator(header);
    }
    void InsertBack(const T& e) {
        ChainNode<T>* newNode = GetNode(e, header);
        ChainNode<T>* last = header;
        while (last->link != header) {
            last = last->link;
        }
        last->link = newNode;
    }
    int Size() const {
        int count = 0;
        for (iterator it = Begin(); it != End(); ++it) {
            count++;
        }
        return count;
    }
};

template <class T>
ChainNode<T>* Chain<T>::av = nullptr;
class Polynomial {
    friend istream& operator>>(istream& is, Polynomial& x);
    friend ostream& operator<<(ostream& os, const Polynomial& x);
private:
    Chain<Term> poly;
public:
    Polynomial() {}
    Polynomial(const Polynomial& a) {poly = a.poly;}
    const Polynomial& operator=(const Polynomial& a) {
        if (this != &a) {poly = a.poly;}
        return *this;
    }
    ~Polynomial() {}
    Polynomial operator+(const Polynomial& b) const;
    Polynomial operator-(const Polynomial& b) const;
    Polynomial operator*(const Polynomial& b) const;
    float Evaluate(float x) const;
};
Polynomial Polynomial::operator+(const Polynomial& b) const {
    Term temp;
    Chain<Term>::iterator ai = poly.Begin();
    Chain<Term>::iterator bi = b.poly.Begin();
    Polynomial c;

    while (ai != poly.End() && bi != b.poly.End()) {
        if (ai->exp == bi->exp) {
            int sum = ai->coef + bi->coef;
            if (sum != 0) {c.poly.InsertBack(temp.Set(sum, ai->exp));}
            ++ai;
            ++bi;
        } 
        else if (ai->exp < bi->exp) {
            c.poly.InsertBack(temp.Set(bi->coef, bi->exp));
            ++bi;
        }
         else {
            c.poly.InsertBack(temp.Set(ai->coef, ai->exp));
            ++ai;
        }
    }

    while (ai != poly.End()) {
        c.poly.InsertBack(temp.Set(ai->coef, ai->exp));
        ++ai;
    }

    while (bi != b.poly.End()) {
        c.poly.InsertBack(temp.Set(bi->coef, bi->exp));
        ++bi;
    }

    return c;
}

Polynomial Polynomial::operator-(const Polynomial& b) const {
    Term temp;
    Chain<Term>::iterator ai = poly.Begin();
    Chain<Term>::iterator bi = b.poly.Begin();
    Polynomial c;

    while (ai != poly.End() && bi != b.poly.End()) {
        if (ai->exp == bi->exp) {
            int diff = ai->coef - bi->coef;
            if (diff != 0) {c.poly.InsertBack(temp.Set(diff, ai->exp));}
            ++ai;
            ++bi;
        } else if (ai->exp < bi->exp) {
            c.poly.InsertBack(temp.Set(-(bi->coef), bi->exp));
            ++bi;
        } else {
            c.poly.InsertBack(temp.Set(ai->coef, ai->exp));
            ++ai;
        }
    }
    while (ai != poly.End()) {
        c.poly.InsertBack(temp.Set(ai->coef, ai->exp));
        ++ai;
    }
    while (bi != b.poly.End()) {
        c.poly.InsertBack(temp.Set(-(bi->coef), bi->exp));
        ++bi;
    }

    return c;
}
Polynomial Polynomial::operator*(const Polynomial& b) const {
    Term tempTerm;
    Chain<Term>::iterator ai = poly.Begin();
    Polynomial c;

    while (ai != poly.End()) {
        Polynomial tempPoly;
        Chain<Term>::iterator bi = b.poly.Begin();
        while (bi != b.poly.End()) {
            int newCoef = ai->coef * bi->coef;
            int newExp = ai->exp + bi->exp;
            if (newCoef != 0) {tempPoly.poly.InsertBack(tempTerm.Set(newCoef, newExp));}
            ++bi;
        }
        c = c + tempPoly;
        ++ai;
    }

    return c;
}
float Polynomial::Evaluate(float x) const {
    float result = 0.0f;
    Chain<Term>::iterator it = poly.Begin();
    while (it != poly.End()) {
        result += it->coef * pow(x, it->exp);
        ++it;
    }
    return result;
}
istream& operator>>(istream& is, Polynomial& x) {
    int n;
    if (!(is >> n)) return is;
    x.poly.Clear();
    Term temp;
    for (int i = 0; i < n; i++) {
        int c, e;
        is >> c >> e;
        if (c != 0) {x.poly.InsertBack(temp.Set(c, e));}
    }
    return is;
}

ostream& operator<<(ostream& os, const Polynomial& x) {
    int count = 0;
    for (Chain<Term>::iterator it = x.poly.Begin(); it != x.poly.End(); ++it) {
        int coef = it->coef;
        int exp = it->exp;

        if (count > 0) {
            if (coef > 0) {
                os << " + ";
            } else {
                os << " - ";
                coef = -coef;
            }
        } else {
            if (coef < 0) {
                os << "-";
                coef = -coef;
            }
        }

        if (exp == 0) {
            os << coef;
        } else {
            if (coef != 1) {
                os << coef;
            }
            os << "x";
            if (exp != 1) {
                os << "^" << exp;
            }
        }
        count++;
    }

    if (count == 0) {
        os << "0";
    }
    return os;
}

int main() {
    Polynomial p1, p2;
    cout << "輸入多項式 1 (格式：項數 係數1 次方1 係數2 次方2...，次方需遞減):" << endl;
    cin >> p1;
    cout << "輸入多項式 2:" << endl;
    cin >> p2;

    cout << "\np1 = " << p1 << endl;
    cout << "p2 = " << p2 << endl;

    Polynomial sum = p1 + p2;
    cout << "p1 + p2 = " << sum << endl;

    Polynomial diff = p1 - p2;
    cout << "p1 - p2 = " << diff << endl;

    Polynomial prod = p1 * p2;
    cout << "p1 * p2 = " << prod << endl;

    float x = 2.0f;
    cout << "p1 當 x = " << x << " 時的值為: " << p1.Evaluate(x) << endl;

    return 0;
}
```

## 效能分析
| 函式 | 時間複雜度 | 空間複雜度 | 說明 |
|----------|--------------|----------|----------|
| 建構子、解構子           | O(1) 				| O(1)                  | 僅配置大小為 2 的固定陣列並初始化變數。 執行 delete[] termArray 釋放動態記憶體。|
| 拷貝建構子、拷貝指派運算子| O(n)  				| O(n)                  | 需動態配置長度為 capacity 的陣列，並複製 n個項目。釋放舊記憶體後重新配置，並複製 n 個項目。|
| newTerm                 | 均攤 O(1) / 最差 O(m)| O(1) (擴容時暫時 O(m))| 陣列未滿時直接插入為 O(1)；滿時倍增擴容需複製 m 個元素，均攤（Amortized）為 O(1)。|
| Add                     | O(m + n) 			| O(m + n)             |採雙指針依序掃描兩多項式，最多走訪 m + n 次；回傳的新多項式最多含 m + n項。|
| Mult                    | O(m^2*n)     		| O(m + n)             | 逐項相乘並以加法累加合併。| 
| Eval                    | O(m)      			| O(1)                 | 單層迴圈走訪 m 個項目，各項進行一次常數時間的乘方與相乘。| 
| 輸入運算子 operator>>    | 均攤 O(k)  			| O(k)                 | 讀入 k個項目並呼叫 k 次 newTerm，均攤時間為 O(k)，新配置儲存 k項的空間。| 
| 輸出運算子 operator<<    | O(m)            	| O(1)                 | 單層迴圈走訪m個項目並依格式印出，無動態配置額外空間。| 

## 測試與驗證
| 測試案例 | 輸入多項式p1 | 輸入多項式p2 | 相加輸出 | 相乘輸出 |
|----------|--------------|----------|----------|----------|
| 測試一   |   2 3 2 5 0       | 1 1 1 0    |   3x^2 + x + 5 |    3x^3 + 5x      |
| 測試二   |   3 3 2 2 1 1 0   | 2 2 1 -1 0 |    3x^2 + 4x   | 6x^3 + x^2 - 1        |
| 測試三   |   2 4 3 -5 0      | 2 -4 3 5 0  |     0        | -16x^6 + 40x^3 - 25        |

## 申論及開發報告


