#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;
bool DEBUG = false;

struct Point
{
    int x, y;
    bool operator==(const Point &other) const { return x == other.x && y == other.y; };
};

int main()
{
    int result1 = 0;
    int result2 = 0;
    vector<Point> trees;
    fstream infile("inputs/day3.txt");
    char c;
    Point currPoint{0, 0};
    string line;
    while (getline(infile, line))
    {
        currPoint.x = 0;
        for (char c : line)
        {
            if (c == '#')
            {
                trees.push_back(currPoint);
            }
            currPoint.x += 1;
        }
        currPoint.y += 1;
    }

    if (DEBUG)
    {
        for (auto point : trees)
        {
            std::cout << point.x << ',' << point.y << "\n";
        }
    }

    // Part 1: Compare all trees to each other
    Point topLeft, topRight;
    for (int i = 0; i < trees.size() - 1; i++)
    {
        topLeft = trees[i];
        for (int j = i + 1; j < trees.size(); j++)
        {
            topRight = trees[j];
            // Only check trees on same row
            if (topRight.y != topLeft.y)
            {
                break;
            }
            // Init expected position of two other corners
            int edgeLen = topRight.x - topLeft.x;
            Point bottomLeft{topLeft.x, topLeft.y + edgeLen};
            Point bottomRight{topRight.x, topRight.y + edgeLen};
            auto bottomLeftPos = find(trees.begin() + j + 1, trees.end(), bottomLeft);
            // Check existence
            if (bottomLeftPos != trees.end())
            {
                if (find(bottomLeftPos, trees.end(), bottomRight) != trees.end())
                {
                    result1 += 1;
                }
            }
        }
    }

    // Part 2: Compare all trees to each other
    for (int i = 0; i < trees.size() - 1; i++)
    {
        topLeft = trees[i];
        for (int j = i + 1; j < trees.size(); j++)
        {
            topRight = trees[j];
            // Only consider clockwise points
            if ((topRight.x <= topLeft.x) || (topRight.y < topLeft.y))
            {
                continue;
            }
            // Init expected position of two other corners
            int a = topRight.x - topLeft.x;
            int b = topRight.y - topLeft.y;
            if (b > topLeft.x)
            {
                continue;
            }
            Point bottomRight{topRight.x - b, topRight.y + a};
            Point bottomLeft{topLeft.x - b, topLeft.y + a};
            auto bottomLeftPos = find(trees.begin(), trees.end(), bottomLeft);
            // Check existence
            if (bottomLeftPos != trees.end())
            {
                if (find(trees.begin(), trees.end(), bottomRight) != trees.end())
                {
                    result2 += 1;
                }
            }
        }
    }

    std::cout << result1 << "\n";
    std::cout << result2 << "\n";

    return 0;
}