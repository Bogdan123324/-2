#include <iostream>
#include <cmath>
#include <string>
#include <cstdlib>

class Fraction {
public:
    Fraction(int numerator = 0, int denominator = 1) : numerator_(numerator), denominator_(denominator) {
        if (denominator == 0) throw std::invalid_argument("Denominator cannot be zero");
        reduce();
        ++count_;
    }
    ~Fraction() { --count_; }
    Fraction operator+(const Fraction& other) const {
        int num = numerator_ * other.denominator_ + other.numerator_ * denominator_;
        int den = denominator_ * other.denominator_;
        return Fraction(num, den);
    }
    Fraction operator-(const Fraction& other) const {
        int num = numerator_ * other.denominator_ - other.numerator_ * denominator_;
        int den = denominator_ * other.denominator_;
        return Fraction(num, den);
    }
    Fraction operator*(const Fraction& other) const {
        int num = numerator_ * other.numerator_;
        int den = denominator_ * other.denominator_;
        return Fraction(num, den);
    }
    Fraction operator/(const Fraction& other) const {
        if (other.numerator_ == 0) throw std::invalid_argument("Division by zero");
        int num = numerator_ * other.denominator_;
        int den = denominator_ * other.numerator_;
        return Fraction(num, den);
    }
    void reduce() {
        int div = gcd(std::abs(numerator_), std::abs(denominator_));
        numerator_ /= div;
        denominator_ /= div;
        if (denominator_ < 0) {
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }
    }
    void print() const {
        std::cout << numerator_ << "/" << denominator_;
    }
    static int gcd(int n, int m) {
        while (m) {
            n %= m;
            std::swap(n, m);
        }
        return n;
    }
    static void printAsFraction(double decimal_fraction) {
        const int PRECISION = 1000000; // Фиксированная точность
        long long integer_part = static_cast<long long>(decimal_fraction);
        double fractional_part = decimal_fraction - integer_part;
        long long num = static_cast<long long>(fractional_part * PRECISION + 0.5); // Округление
        long long den = PRECISION;

        // Добавляем целую часть
        if (integer_part != 0) {
            num += integer_part * den;
        }

        // Сокращение дроби
        long long g = gcd(std::abs(num), den);
        num /= g;
        den /= g;

        // Проверка на погрешность
        if (std::abs(decimal_fraction) < 1e-10 && num != 0) num = 0;

        std::cout << num << "/" << den << std::endl;
    }
    static void printAsFraction(const char* decimal_fraction) {
        double value = std::atof(decimal_fraction);
        printAsFraction(value);
    }
    static int getCount() { return count_; }
private:
    int numerator_;
    int denominator_;
    static int count_;
};

int Fraction::count_ = 0;

int main() {
    std::setlocale(LC_ALL, "Russian");
    Fraction f1(3, 4), f2(1, 2), f3(5, 6);
    std::cout << "Создано дробей: " << Fraction::getCount() << std::endl;
    std::cout << "f1 = "; f1.print(); std::cout << std::endl;
    std::cout << "f2 = "; f2.print(); std::cout << std::endl;
    std::cout << "f3 = "; f3.print(); std::cout << std::endl;
    std::cout << "f1 + f2 = "; (f1 + f2).print(); std::cout << std::endl;
    std::cout << "f1 - f2 = "; (f1 - f2).print(); std::cout << std::endl;
    std::cout << "f2 * f3 = "; (f2 * f3).print(); std::cout << std::endl;
    std::cout << "f3 / f2 = "; (f3 / f2).print(); std::cout << std::endl;
    std::cout << "0.43 как дробь: "; Fraction::printAsFraction(0.43);
    std::cout << "0.25 как дробь: "; Fraction::printAsFraction("0.25");
    return 0;
}