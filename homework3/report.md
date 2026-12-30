# 41443149
### 題目 多項式
## 解題說明

1.問題描述:

將多項式從陣列改為含表頭節點的環狀鏈結串列，問題是環狀指標接錯或走訪終止條件沒設好，讓串列斷裂或陷入無窮迴圈，在複製多項式和透過可用空間串列回收、重用節點時，如果舊的連結沒清乾淨或沒有複製好，容易造成資料互相干擾或記憶體管理出錯。加減乘運算時同次方項抵消為零的清理、次方遞減順序的維持，以及輸入輸出必須符合題目規定的項數與係數、次方格式。
  
2.解題策略

先用表頭節點把環狀鏈結串列的空與非空情況統一，只要繞回起點就代表結束，並把複製、賦值與可用空間串列的節點回收先理順避免記憶體出錯。在加減法時同時比較兩邊次方、抵消為零的項次直接跳過不建節點，乘法則透過逐項相乘再搭配加法合併同類項並維持順序。
 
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
|----------|--------------|----------|----------|----------|----------|
| 測試一   |  3 2 3 -4 1 5 0       | 3 3 2 4 1 -5 0    |   2x^3 + 3x^2 |    2x^3 - 3x^2 - 8x + 10  |6x^5 + 8x^4 - 22x^3 - x^2 + 40x - 25|
| 測試二   |   2 3 2 -5 0   | 2 3 2 -5 0 |    6x^2 - 10   | 0        |  9x^4 - 30x^2 + 25     |
| 測試三   |   0      | 1 -2 3  |     -2x^3        | 2x^3        |0|

## 申論及開發報告

完成多項式鏈接串列作業後，以前寫陣列只要顧好格子號碼跟大小就好，換成環狀鏈結串列之後，每個節點都靠指標連在一起，少接一條線或鏈接程式寫錯，程式就會卡住或少算東西。還有複製多項式、把用不到的節點收進可用空間串列、加減乘時把係數變零的項次拿掉，很多小細節都要很小心。不過一步一步把每個功能拆開寫、寫完就測試之後，其實也沒有想像的難，更懂指標一點了。
