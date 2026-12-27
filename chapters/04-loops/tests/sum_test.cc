#include "sum.h"

#include <climits>

#include "run_cases.h"

namespace {

constexpr Case<int, int> kCases[] = {
    {1, 1},      {2, 3},      {3, 6},         {4, 10},           {5, 15},
    {6, 21},     {10, 55},    {11, 66},       {50, 1275},        {99, 4950},
    {100, 5050}, {101, 5151}, {1000, 500500}, {10000, 50005000}, {0, 0},
    {-1, 0},     {-10, 0},    {-1000, 0},     {INT_MIN, 0}};

}  // namespace

int main() { return RunCases("SumTo", kCases, SumTo); }
