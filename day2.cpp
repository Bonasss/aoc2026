#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>

int char_to_dist(char c)
{
    std::vector<char> colors = {'r', 'o', 'y', 'g', 'b', 'v'};
    auto it = std::find(colors.begin(), colors.end(), c);
    int pos = std::distance(colors.begin(), it);
    return pos;
}

int main()
{
    int distances[6][6] = {
        {6, 1, 2, 3, 4, 5},
        {5, 6, 1, 2, 3, 4},
        {4, 5, 6, 1, 2, 3},
        {3, 4, 5, 6, 1, 2},
        {2, 3, 4, 5, 6, 1},
        {1, 2, 3, 4, 5, 6}};
    int result1 = 0;
    int result2 = 0;
    std::map<char, int> instructions;
    for (char c : "roygbv")
    {
        instructions[c] = 0;
    }
    int curr_pos = 0;
    char next_color;
    std::fstream infile("inputs/day2.txt");
    while (infile >> next_color)
    {
        instructions[next_color] += 1;
        int next_pos = char_to_dist(next_color);
        result1 += distances[curr_pos][next_pos];
        curr_pos = next_pos;
    }
    // Step through colors based on max distance
    for (char c : "rvbgoy")
    {
        result2 += instructions[c] * 6;
    }
    // subtract 1 for each color transition
    result2 -= 5;
    
    std::cout << result1 << "\n";
    std::cout << result2 << "\n";

    return 0;
}