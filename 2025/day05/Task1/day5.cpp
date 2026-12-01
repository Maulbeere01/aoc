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

    int count_fresh = 0;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        long cur = std::stoll(line);

        auto it = std::lower_bound(merged_ranges.begin(), merged_ranges.end(), cur, 
            [](const Range& r, long val) {
                return r.end < val;
            });

        if (it != merged_ranges.end() && cur >= it->start) {
            count_fresh++;
        }
    }

    std::cout << count_fresh << std::endl;
    return 0;
}