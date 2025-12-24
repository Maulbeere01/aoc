#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <chrono> 

int main() {
    std::ifstream inputFile("../input.txt");
    std::string fileContent;

    std::getline(inputFile, fileContent);

    std::stringstream rangeStream(fileContent);
    std::string segment;
    int64_t totalSum = 0;

    while (std::getline(rangeStream, segment, ',')) {
        size_t dashPos = segment.find('-');
        if (dashPos == std::string::npos) continue;

        int64_t rangeStart = std::stoll(segment.substr(0, dashPos));
        int64_t rangeEnd = std::stoll(segment.substr(dashPos + 1));

        for (int64_t currentNum = rangeStart; currentNum <= rangeEnd; currentNum++) {
            std::string numStr = std::to_string(currentNum);
            size_t len = numStr.length();
            for(int i = 1; i <= len/2; i++){
                std::string range = numStr.substr(0, i);
                if(len % i != 0) continue;

                bool isInvalid = true;
                for(int j = i; j <= len - i; j += i){
                    if(range != numStr.substr(j, i)){
                        isInvalid = false;
                        break;
                    }
                }
                if(isInvalid){
                    totalSum += currentNum;
                    break;
                } 
            }
            
        }
    }

    std::cout << totalSum << std::endl;

    return 0;
}