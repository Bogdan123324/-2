#include <iostream>
#include <iomanip>

class Vector {
public:
    Vector(int size) : size_(size) {
        data_ = new long long[size];
        for (int i = 0; i < size; ++i) {
            data_[i] = 0;
        }
    }
    ~Vector() { delete[] data_; }
    Vector(const Vector& other) : size_(other.size_) {
        data_ = new long long[size_];
        for (int i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            delete[] data_;
            size_ = other.size_;
            data_ = new long long[size_];
            for (int i = 0; i < size_; ++i) {
                data_[i] = other.data_[i];
            }
        }
        return *this;
    }
    long long& operator[](int index) {
        if (index < 0 || index >= size_) throw std::out_of_range("Index out of range");
        return data_[index];
    }
    const long long& operator[](int index) const {
        if (index < 0 || index >= size_) throw std::out_of_range("Index out of range");
        return data_[index];
    }
    Vector& operator++() {
        for (int i = 0; i < size_; ++i) ++data_[i];
        return *this;
    }
    Vector operator++(int) {
        Vector temp(*this);
        ++(*this);
        return temp;
    }
    Vector& operator--() {
        for (int i = 0; i < size_; ++i) --data_[i];
        return *this;
    }
    Vector operator--(int) {
        Vector temp(*this);
        --(*this);
        return temp;
    }
    int getSize() const { return size_; }
    void print() const {
        for (int i = 0; i < size_; ++i) {
            std::cout << std::setw(8) << data_[i];
        }
        std::cout << std::endl;
    }
private:
    long long* data_;
    int size_;
};

class Matrix {
public:
    Matrix(int size) : size_(size) {
        data_ = new long long* [size];
        for (int i = 0; i < size; ++i) {
            data_[i] = new long long[size];
            for (int j = 0; j < size; ++j) {
                data_[i][j] = factorial(i + j);
            }
        }
    }
    ~Matrix() {
        for (int i = 0; i < size_; ++i) delete[] data_[i];
        delete[] data_;
    }
    Matrix(const Matrix& other) : size_(other.size_) {
        data_ = new long long* [size_];
        for (int i = 0; i < size_; ++i) {
            data_[i] = new long long[size_];
            for (int j = 0; j < size_; ++j) {
                data_[i][j] = other.data_[i][j];
            }
        }
    }
    Matrix& operator=(const Matrix& other) {
        if (this != &other) {
            for (int i = 0; i < size_; ++i) delete[] data_[i];
            delete[] data_;
            size_ = other.size_;
            data_ = new long long* [size_];
            for (int i = 0; i < size_; ++i) {
                data_[i] = new long long[size_];
                for (int j = 0; j < size_; ++j) {
                    data_[i][j] = other.data_[i][j];
                }
            }
        }
        return *this;
    }
    long long at(int i, int j) const {
        if (i < 0 || i >= size_ || j < 0 || j >= size_) throw std::out_of_range("Index out of range");
        return data_[i][j];
    }
    void setAt(int i, int j, long long val) {
        if (i < 0 || i >= size_ || j < 0 || j >= size_) throw std::out_of_range("Index out of range");
        data_[i][j] = val;
    }
    Matrix& operator++() {
        for (int i = 0; i < size_; ++i) {
            for (int j = 0; j < size_; ++j) ++data_[i][j];
        }
        return *this;
    }
    Matrix operator++(int) {
        Matrix temp(*this);
        ++(*this);
        return temp;
    }
    Matrix& operator--() {
        for (int i = 0; i < size_; ++i) {
            for (int j = 0; j < size_; ++j) --data_[i][j];
        }
        return *this;
    }
    Matrix operator--(int) {
        Matrix temp(*this);
        --(*this);
        return temp;
    }
    int getSize() const { return size_; }
    void print() const {
        for (int i = 0; i < size_; ++i) {
            for (int j = 0; j < size_; ++j) {
                std::cout << std::setw(8) << data_[i][j];
            }
            std::cout << std::endl;
        }
    }
    Vector transform() const {
        int out_size = size_ * size_;
        Vector result(out_size);
        int k = 0;
        for (int i = 0; i < size_; ++i) {
            for (int j = 0; j < size_; ++j) {
                result[k] = data_[i][j];
                ++k;
            }
        }
        return result;
    }
private:
    long long** data_;
    int size_;
    static long long factorial(int n) {
        if (n == 0) return 1;
        long long res = 1;
        for (int i = 1; i <= n; ++i) res *= i;
        return res;
    }
};

int main() {
    std::setlocale(LC_ALL, "Russian");
    int size = 5;
    Matrix matrix(size);
    std::cout << "2D массив:" << std::endl;
    matrix.print();
    Vector oneD = matrix.transform();
    std::cout << "1D массив:" << std::endl;
    oneD.print();
    std::cout << "\nПосле префиксного инкремента матрицы:" << std::endl;
    ++matrix;
    matrix.print();
    std::cout << "\nПосле постфиксного декремента матрицы:" << std::endl;
    matrix--;
    matrix.print();
    std::cout << "\nПосле префиксного инкремента вектора:" << std::endl;
    ++oneD;
    oneD.print();
    std::cout << "\nПосле постфиксного декремента вектора:" << std::endl;
    oneD--;
    oneD.print();
    return 0;
}