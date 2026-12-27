export module digit_sum;

int LastDigit(int number) { return number % 10; }

export int DigitSum(int number) {
  int sum{};
  while (number > 0) {
    sum += LastDigit(number);
    number /= 10;
  }
  return sum;
}
