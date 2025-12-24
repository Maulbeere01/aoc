#include <iostream>
#include <fstream>
#include <string>
#include <vector>

std::vector<std::string> read_lines(const std::string& filepath) {
    std::vector<std::string> lines;
    std::ifstream file(filepath);
    std::string line;
    
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

int main() {
    std::vector<std::string> rows = read_lines("../input.txt");
    int total_result = 0;

    for (const auto& row : rows) {
        if (row.length() < 2) continue;

        int max_tens = -1;
        int max_ones = -1;

        for (size_t i = 0; i < row.length() - 1; ++i) {
            int current_digit = row[i] - '0';
            int next_digit = row[i + 1] - '0';
            
            if (current_digit > max_tens) {
                max_tens = current_digit;
                max_ones = next_digit;
            } else if (next_digit > max_ones) {
                max_ones = next_digit;
            }
        }
        total_result += max_tens * 10 + max_ones;
    }
    std::cout << total_result << std::endl;
    return 0;
}