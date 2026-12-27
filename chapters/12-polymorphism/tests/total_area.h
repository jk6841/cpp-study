#ifndef CPP_STUDY_CHAPTERS_12_POLYMORPHISM_TESTS_TOTAL_AREA_H_
#define CPP_STUDY_CHAPTERS_12_POLYMORPHISM_TESTS_TOTAL_AREA_H_

#include <memory>
#include <vector>

class Figure {
 public:
  virtual ~Figure() = default;
  virtual int Area() const = 0;
};

// 모든 도형의 넓이의 합. 비어 있으면 0.
int TotalArea(const std::vector<std::unique_ptr<Figure>>& figures);

#endif  // CPP_STUDY_CHAPTERS_12_POLYMORPHISM_TESTS_TOTAL_AREA_H_
