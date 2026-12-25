#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

int minimum_instrunction_lenght(vector<char> barcode)
{
    bool isValid = false;
    int instructionLen = 0;
    while (not isValid)
    {
        instructionLen++;
        isValid = true;
        vector<char> pattern(barcode.begin(), barcode.begin() + instructionLen);
        // Slide the pattern across
        for (int i = instructionLen; i < barcode.size(); i += instructionLen)
        {
            if (isValid == false)
            {
                break;
            }
            for (int j = 0; j < instructionLen; j++)
            {
                if (i + j >= barcode.size())
                {
                    break;
                }
                if ((barcode[i + j] != pattern[j]) && (pattern[j] == '?'))
                {
                    pattern[j] = barcode[i + j];
                }
                else if ((barcode[i + j] != pattern[j]) && (barcode[i + j] != '?'))
                {
                    isValid = false;
                    break;
                }
            }
        }
    }
    return instructionLen;
}

int part1(string filepath)
{
    int result = 0;
    fstream infile(filepath);
    string barcode;
    while (getline(infile, barcode))
    {
        vector<char> full_barcode(barcode.begin(), barcode.end());
        result += minimum_instrunction_lenght(full_barcode);
    }
    return result;
}

int part2(string filepath)
{
    char c;
    fstream infile(filepath);
    vector<char> barcode;
    while (infile >> c)
    {
        barcode.push_back(c);
    }

    return minimum_instrunction_lenght(barcode);
}

int main()
{
    int result1 = part1("inputs/day4.txt");
    std::cout << result1 << "\n";

    int result2 = part2("inputs/day4.txt");
    std::cout << result2 << "\n";

    return 0;
}