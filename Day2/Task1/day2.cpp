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
    std::string data = allRows[0];
    int64_t res = 0;
    int i = 0;
    while(i < data.length()){
        std::string start = "";
        std::string end = "";

        while(data[i] != '-'){
            start.push_back(data[i++]);
        }
        i++;
        while(data[i] != ','){
            end.push_back(data[i++]);
        }
        i++;
        // std::cout << start << "-" << end << std::endl;

        int64_t st = stoll(start);
        int64_t ed = stoll(end);
        for(st; st <= ed; st++){
            std::string num = std::to_string(st);
            size_t len = num.length();

            if(len % 2 != 0) continue;

            size_t mid = len/2;
            int j = 0;

            bool is_same = true;
            while(mid < len){
                if(num[j++] != num[mid++]){
                    is_same = false;
                    break;
                } 
            }
            if(is_same) res += stoll(num);
            // int64_t temp = st;
            // int digits = 0;
            // while(temp){
            //     temp /= 10;
            //     digits++;
            // }

            // if(digits % 2 != 0) continue;

            // digits /= 2;
            // int64_t right = st;
            // int64_t left = 0;
            // int k = 1;
            // while(digits > 0){ // 11
            //     left += (right % 10) * k; // left = 1
            //     right /= 10; // right = 1
            //     digits--;
            //     k *= 10;
            // }
            // if(right == left){
            //     res += st;
            //     std::cout << st << std::endl;
            // } 
            // }
        }
    }
    std::cout << res << std::endl;
    return 0;
}