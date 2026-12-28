#ifndef CPP_STUDY_CHAPTERS_23_MULTIPLE_FILES_SOLUTIONS_RECTANGLE_RECTANGLE_H_
#define CPP_STUDY_CHAPTERS_23_MULTIPLE_FILES_SOLUTIONS_RECTANGLE_RECTANGLE_H_

class Rectangle {
 public:
  Rectangle(int width, int height);

  int Area() const;
  int Perimeter() const;
  bool IsSquare() const;

 private:
  int width_;
  int height_;
};

#endif  // CPP_STUDY_CHAPTERS_23_MULTIPLE_FILES_SOLUTIONS_RECTANGLE_RECTANGLE_H_
