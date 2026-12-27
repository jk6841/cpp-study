#include "prime.h"

#include <climits>

#include "run_cases.h"

namespace {

constexpr Case<int, bool> kCases[] = {
    {2, true},       {3, true},   {5, true},   {7, true},    {11, true},
    {13, true},      {29, true},  {97, true},  {101, true},  {7919, true},
    {1000003, true}, {4, false},  {6, false},  {8, false},   {9, false},
    {25, false},     {49, false}, {91, false}, {100, false}, {7917, false},
    {999999, false}, {1, false},  {0, false},  {-1, false},  {-7, false},
    {INT_MIN, false}};

}  // namespace

int main() { return RunCases("IsPrime", kCases, IsPrime); }
