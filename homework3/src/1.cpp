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
