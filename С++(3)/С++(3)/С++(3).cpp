#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>

class Shop {
public:
    Shop() : name_("Unknown"), address_("Unknown"), year_(0), number_(0) {}
    Shop(const std::string& name, const std::string& address, int year, int number, double profit)
        : name_(name), address_(address), year_(year), number_(number) {
        monthlyProfits_.push_back(profit);
    }
    void setName(const std::string& name) { name_ = name; }
    void setAddress(const std::string& address) { address_ = address; }
    void setYear(int year) { year_ = year; }
    void setNumber(int number) { number_ = number; }
    void addMonthlyProfit(double profit) { monthlyProfits_.push_back(profit); }
    std::string getName() const { return name_; }
    std::string getAddress() const { return address_; }
    int getYear() const { return year_; }
    int getNumber() const { return number_; }
    double getTotalProfit() const {
        double total = 0.0;
        for (double profit : monthlyProfits_) total += profit;
        return total;
    }
    double getAverageProfitGrowth() const {
        if (monthlyProfits_.size() < 2) return 0.0;
        double growth = 0.0;
        for (size_t i = 1; i < monthlyProfits_.size(); ++i) {
            growth += monthlyProfits_[i] - monthlyProfits_[i - 1];
        }
        return growth / (monthlyProfits_.size() - 1);
    }
    void serialize() const { serialize("shop_data.txt"); }
    void serialize(const std::string& filename) const {
        std::ofstream outFile(filename);
        if (outFile.is_open()) {
            outFile << name_ << "\n" << address_ << "\n" << year_ << "\n" << number_ << "\n";
            outFile << monthlyProfits_.size() << "\n";
            for (double profit : monthlyProfits_) outFile << profit << "\n";
            outFile.close();
        }
        else {
            std::cerr << "Error: Could not open file " << filename << "\n";
        }
    }
    void deserialize() { deserialize("shop_data.txt"); }
    void deserialize(const std::string& filename) {
        std::ifstream inFile(filename);
        if (inFile.is_open()) {
            std::getline(inFile, name_);
            std::getline(inFile, address_);
            inFile >> year_ >> number_;
            monthlyProfits_.clear();
            size_t profitCount;
            inFile >> profitCount;
            inFile.ignore();
            for (size_t i = 0; i < profitCount; ++i) {
                double profit;
                inFile >> profit;
                monthlyProfits_.push_back(profit);
            }
            inFile.close();
        }
        else {
            std::cerr << "Error: Could not open file " << filename << "\n";
        }
    }
    void printInfo() const {
        std::cout << "Shop: " << name_ << "\n";
        std::cout << "Address: " << address_ << "\n";
        std::cout << "Year: " << year_ << ", Number: " << number_ << "\n";
        std::cout << "Total Profit: " << getTotalProfit() << "\n";
        std::cout << "Average Profit Growth: " << getAverageProfitGrowth() << "\n\n";
    }
private:
    std::string name_;
    std::string address_;
    int year_;
    int number_;
    std::vector<double> monthlyProfits_;
};

int main() {
    std::setlocale(LC_ALL, "Russian");
    Shop* shop1 = new Shop();
    Shop* shop2 = new Shop();
    Shop shop3("SuperMart", "456 Market St", 2015, 3, 20000.0);

    shop1->setName("TechStore");
    shop1->setAddress("123 Tech Rd");
    shop1->setYear(2010);
    shop1->setNumber(1);
    shop1->addMonthlyProfit(20000.0); // Сентябрь
    shop1->addMonthlyProfit(25000.0); // Октябрь
    shop1->addMonthlyProfit(30000.0); // Ноябрь

    shop2->setName("GroceryHaven");
    shop2->setAddress("789 Food Ave");
    shop2->setYear(2018);
    shop2->setNumber(2);
    shop2->addMonthlyProfit(18000.0); // Сентябрь
    shop2->addMonthlyProfit(20000.0); // Октябрь
    shop2->addMonthlyProfit(22000.0); // Ноябрь

    shop3.addMonthlyProfit(24000.0); // Сентябрь (изменено для 2000 роста)
    shop3.addMonthlyProfit(26000.0); // Октябрь
    shop3.addMonthlyProfit(22000.0); // Ноябрь (изменено для 72000)

    std::cout << "Информация о магазинах:\n\n";
    shop1->printInfo();
    shop2->printInfo();
    shop3.printInfo();

    std::vector<Shop*> shops = { shop1, shop2, &shop3 };

    // Рейтинг по общей прибыли (убывание)
    std::cout << "\nРейтинг по общей прибыли (убывание):\n";
    std::sort(shops.begin(), shops.end(), [](const Shop* a, const Shop* b) {
        return a->getTotalProfit() > b->getTotalProfit();
        });
    for (const auto* shop : shops) shop->printInfo();

    // Рейтинг по среднему приросту прибыли (убывание)
    std::cout << "\nРейтинг по среднему приросту прибыли (убывание):\n";
    std::sort(shops.begin(), shops.end(), [](const Shop* a, const Shop* b) {
        return a->getAverageProfitGrowth() > b->getAverageProfitGrowth();
        });
    for (const auto* shop : shops) shop->printInfo();

    shop1->serialize("shop1.txt");
    shop2->serialize("shop2.txt");
    shop3.serialize("shop3.txt");

    delete shop1;
    delete shop2;
    return 0;
}