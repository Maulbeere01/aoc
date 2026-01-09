#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

struct Range {
    long start;
    long end;
};

int main() {
    std::ifstream file("../input.txt");
    std::string line;
    std::vector<Range> raw_ranges;

    while (std::getline(file, line) && !line.empty()) {
        size_t pos = line.find('-');
        raw_ranges.push_back({
            std::stoll(line.substr(0, pos)),
            std::stoll(line.substr(pos + 1))
        });
    }

    std::sort(raw_ranges.begin(), raw_ranges.end(), [](const Range& a, const Range& b) {
        return a.start < b.start;
    });

    std::vector<Range> merged_ranges;
    merged_ranges.push_back(raw_ranges[0]);

    for (size_t i = 1; i < raw_ranges.size(); ++i) {
        Range& last = merged_ranges.back();
        if (raw_ranges[i].start <= last.end + 1) {
            last.end = std::max(last.end, raw_ranges[i].end);
        } else {
            merged_ranges.push_back(raw_ranges[i]);
        }
    }
    
    int64_t count_fresh = 0;
    
    for(auto range : merged_ranges){
        std::cout << range.start << '-' << range.end << '\n';
        count_fresh += range.end - range.start + 1;
    }

    std::cout << count_fresh << std::endl;
    return 0;
}