#include "digits.h"

#include <climits>

#include "run_cases.h"

namespace {

constexpr Case<int, int> kCases[] = {
    {0, 1},     {1, 1},      {7, 1},         {9, 1},           {10, 2},
    {11, 2},    {99, 2},     {100, 3},       {999, 3},         {1000, 4},
    {12345, 5}, {100000, 6}, {999999999, 9}, {1000000000, 10}, {INT_MAX, 10},
    {-1, 1},    {-9, 1},     {-10, 2},       {-12345, 5},      {INT_MIN, 10}};

}  // namespace

int main() { return RunCases("CountDigits", kCases, CountDigits); }
