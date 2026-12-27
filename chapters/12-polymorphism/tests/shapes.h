#ifndef CPP_STUDY_CHAPTERS_12_POLYMORPHISM_TESTS_SHAPES_H_
#define CPP_STUDY_CHAPTERS_12_POLYMORPHISM_TESTS_SHAPES_H_

class Shape {
 public:
  virtual ~Shape() = default;
  virtual int Area() const = 0;
};

class Rectangle : public Shape {
 public:
  Rectangle(int width, int height);
  int Area() const override;

 private:
  int width_;
  int height_;
};

// 직각삼각형. 넓이는 정수 나눗셈으로 구한다.
class Triangle : public Shape {
 public:
  Triangle(int base, int height);
  int Area() const override;

 private:
  int base_;
  int height_;
};

#endif  // CPP_STUDY_CHAPTERS_12_POLYMORPHISM_TESTS_SHAPES_H_
