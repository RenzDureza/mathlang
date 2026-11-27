#pragma once

#include <string>
#include <unordered_map>
#include <vector>

namespace mathlang {

class Interpreter {
public:
    void execute(const std::vector<std::string>& statements);

private:
    std::unordered_map<std::string, double> variables_;
    double ans_ = 0;

    void executeStatement(const std::string& statement);
    void printResults(const std::vector<std::string>& statements) const;
};

} // namespace mathlang
