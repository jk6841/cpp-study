#include "count_primes.h"

#include <climits>

#include "run_cases.h"

namespace {

constexpr Case<int, int> kCases[] = {
    {2, 1},   {3, 2},    {4, 2},      {5, 3},        {10, 4},        {11, 5},
    {12, 5},  {13, 6},   {29, 10},    {30, 10},      {31, 11},       {96, 24},
    {97, 25}, {100, 25}, {1000, 168}, {10000, 1229}, {100000, 9592}, {1, 0},
    {0, 0},   {-10, 0},  {INT_MIN, 0}};

}  // namespace

int main() { return RunCases("CountPrimes", kCases, CountPrimes); }
