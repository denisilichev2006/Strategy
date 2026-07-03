Вот компактная реализация паттерна Strategy :
cpp#include <iostream>
#include <memory>
#include <algorithm>
#include <string>

class Strategy {
public:
    virtual ~Strategy() = default;
    virtual std::string Execute(const std::string& data) const = 0;
};

class ConcreteStrategyA : public Strategy {
public:
    std::string Execute(const std::string& data) const override {
        std::string result = data;
        std::sort(result.begin(), result.end());
        return result;
    }
};

class ConcreteStrategyB : public Strategy {
public:
    std::string Execute(const std::string& data) const override {
        std::string result = data;
        std::sort(result.begin(), result.end(), std::greater<char>());
        return result;
    }
};

class Context {
private:
    std::unique_ptr<Strategy> strategy_;

public:
    explicit Context(std::unique_ptr<Strategy>&& strategy = nullptr)
        : strategy_(std::move(strategy)) {}

    void SetStrategy(std::unique_ptr<Strategy>&& strategy) {
        strategy_ = std::move(strategy);
    }

    void Execute(const std::string& data) {
        if (strategy_) {
            std::string result = strategy_->Execute(data);
            std::cout << "Result: " << result << "\n";
        }
        else {
            std::cout << "No strategy set\n";
        }
    }
};

int main() {
    Context context(std::make_unique<ConcreteStrategyA>());

    std::cout << "Strategy A (ascending):\n";
    context.Execute("aecbd");

    std::cout << "\nStrategy B (descending):\n";
    context.SetStrategy(std::make_unique<ConcreteStrategyB>());
    context.Execute("aecbd");

    return 0;
}