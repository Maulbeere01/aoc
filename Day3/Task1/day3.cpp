#include <iostream>
#include <fstream>
#include <string>
#include <vector>

std::vector<std::string> readRows(const std::string& file) {
    std::vector<std::string> rows;

    std::ifstream inputFile(file);

    std::string row;
    
    while (std::getline(inputFile, row)) {
        rows.push_back(row);
    }

    return rows;
}

int main() {
    std::vector<std::string> allRows = readRows("../input.txt");
    int res = 0;

    for (auto& row : allRows) {
        std::cout << row << std::endl;
        int first = -1;
        int second = -1;

        int a;
        int b;
        for(int i = 0; i < row.length()-1; i++){
            a = row[i] - '0';
            b = row[i+1] - '0';
            
            if(a > first){
                first = a;
                second = b;
            } else if (b > second){
                second = b;
            }
        std::cout <<"a: " << a << " ,b: " << b << std::endl;
        std::cout <<"first: " << first << " ,second: " << second << std::endl;
        }
        res += first * 10 + second;
    }
    std::cout << res << std::endl;
}