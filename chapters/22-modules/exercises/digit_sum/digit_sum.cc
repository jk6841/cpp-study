// TODO: README의 설명대로 완성한다.
export module digit_sum;

// 마지막 자리. export하지 않으므로 module 안에서만 쓴다.
int LastDigit(int number) { return number % 10; }

// number(0 이상)의 모든 자리의 합. LastDigit을 써 본다.
export int DigitSum(int number) { return LastDigit(number); }
