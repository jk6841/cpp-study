#ifndef CPP_STUDY_CHAPTERS_12_POLYMORPHISM_TESTS_DISCOUNT_H_
#define CPP_STUDY_CHAPTERS_12_POLYMORPHISM_TESTS_DISCOUNT_H_

#include <memory>
#include <vector>

class PriceRule {
 public:
  virtual ~PriceRule() = default;
  virtual int Apply(int price) const = 0;
};

// amount를 뺀다. 0보다 작아지지 않는다.
class FixedDiscount : public PriceRule {
 public:
  explicit FixedDiscount(int amount) : amount_{amount} {}
  int Apply(int price) const override;

 private:
  int amount_;
};

// price * percent / 100을 뺀다.
class PercentDiscount : public PriceRule {
 public:
  explicit PercentDiscount(int percent) : percent_{percent} {}
  int Apply(int price) const override;

 private:
  int percent_;
};

// rules를 순서대로 적용한다.
int ApplyAll(int price, const std::vector<std::unique_ptr<PriceRule>>& rules);

#endif  // CPP_STUDY_CHAPTERS_12_POLYMORPHISM_TESTS_DISCOUNT_H_
