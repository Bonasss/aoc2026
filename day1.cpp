#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>

void insert_and_shift_sorted(std::vector<int> *keys, std::vector<int> *vals, int key, int value, bool(compare_function(int a, int b)))
{
    size_t arrSize;
    if (keys->size() == vals->size())
    {
        arrSize = keys->size();
    }
    else
    {
        throw;
    }
    // Source - https://stackoverflow.com/a/1910767
    // Posted by sergtk, modified by community. See post 'Timeline' for change history
    // Retrieved 2026-12-25, License - CC BY-SA 3.0

    std::vector<int> &keysRef = *keys; // vector is not copied here;
    std::vector<int> &valsRef = *vals;

    for (std::size_t i = 0; i < arrSize; i++)
    {
        if (compare_function(value, valsRef[i]))
        {
            for (std::size_t j = arrSize - 1; j > i; j--)
            {
                keysRef[j] = keysRef[j - 1];
                valsRef[j] = valsRef[j - 1];
            }
            keysRef[i] = key;
            valsRef[i] = value;
            return;
        }
    }
}

bool larger_than(int a, int b)
{
    return a > b;
}

bool lower_than(int a, int b)
{
    return a < b;
}

int main()
{
    int result_part_1 = 1;
    int result_part_2 = 1;
    int x = 0;
    std::vector<int> top_three_ids = {0, 0, 0};
    std::vector<int> top_three_vals = {0, 0, 0};
    std::vector<int> bottom_three_ids = {-1, -1, -1};
    std::vector<int> bottom_three_vals = {INT_MAX, INT_MAX, INT_MAX};
    std::unordered_map<int, int> ids;
    // Hash map ID:count
    std::ifstream infile("inputs/day1.txt");
    // Parse input and store into hash map
    while (infile >> x)
    {
        if (ids.find(x) == ids.end())
        {
            ids[x] = 1;
        }
        else
        {
            ids[x] += 1;
        }
    }
    // Find the top three IDs
    for (auto id : ids)
    {
        // Find top threes
        insert_and_shift_sorted(&top_three_ids, &top_three_vals, id.first, id.second, larger_than);
        // Find bottom threes
        insert_and_shift_sorted(&bottom_three_ids, &bottom_three_vals, id.first, id.second, lower_than);
    }
    int c = 0;
    for (auto i : top_three_ids)
    {
        result_part_1 *= i;
    }
    c = 0;
    for (auto i : bottom_three_ids)
    {
        result_part_2 *= i;
    }
    std::cout << result_part_1 << "\n";
    std::cout << result_part_2 << "\n";
    return 0;
}
