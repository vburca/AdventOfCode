#include "../../util/BasicIncludes.h"

#include <queue>
#include <utility>
#include <set>
#include <unordered_map>

using namespace std;

typedef pair<size_t, size_t> itemid_count_t;

struct itemid_count_t_compare
{
    bool operator()(const itemid_count_t& id_count1, const itemid_count_t& id_count2) const
    {
        if (id_count1.second != id_count2.second) {
            return id_count1.second < id_count2.second;
        }

        return id_count1.first < id_count2.first;
    }
};

void part1(istream& inputFile) {
    unordered_map<size_t, size_t> itemIdToCount;
    set<itemid_count_t, itemid_count_t_compare> itemIdsWithCounts;
    while (!inputFile.eof()) {
        string line;
        getline(inputFile, line);

        istringstream iss(line);
        size_t itemId;
        iss >> itemId;

        size_t& count = itemIdToCount[itemId];
        if (count > 0) {
            itemIdsWithCounts.erase({itemId, count});
        }
        count += 1;
        itemIdsWithCounts.insert({itemId, count});
    }

    uint64_t result = 1;
    size_t itemsUsed = 0;
    for (auto it = itemIdsWithCounts.rbegin(); it != itemIdsWithCounts.rend() && itemsUsed < 3; ++it, ++itemsUsed) {
        const auto& [itemId, count] = *it;
        result *= itemId;
    }

    cout << result << endl;
}

void part2(istream& inputFile) {
    unordered_map<size_t, size_t> itemIdToCount;
    set<itemid_count_t, itemid_count_t_compare> itemIdsWithCounts;
    while (!inputFile.eof()) {
        string line;
        getline(inputFile, line);

        istringstream iss(line);
        size_t itemId;
        iss >> itemId;

        size_t& count = itemIdToCount[itemId];
        if (count > 0) {
            itemIdsWithCounts.erase({itemId, count});
        }
        count += 1;
        itemIdsWithCounts.insert({itemId, count});
    }

    uint64_t result = 1;
    size_t itemsUsed = 0;
    for (auto it = itemIdsWithCounts.begin(); it != itemIdsWithCounts.end() && itemsUsed < 3; ++it, ++itemsUsed) {
        const auto& [itemId, count] = *it;
        result *= itemId;
    }

    cout << result << endl;
}

int main(int argc, char **argv) {
    if (argc <= 1)
    {
        std::cout << "Must specify input file!" << endl;
        return 0;
    }

    std::cout << "Input file name: " << argv[1] << endl;
    ifstream inputFile(argv[1]);

    std::cout << "Part 1: " << endl;
    part1(inputFile);

    inputFile.clear();
    inputFile.seekg(0, ios::beg);

    std::cout << "Part 2: " << endl;
    part2(inputFile);

    inputFile.close();

    return 0;
}
