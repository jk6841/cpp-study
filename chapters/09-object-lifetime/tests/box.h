#ifndef CPP_STUDY_CHAPTERS_09_OBJECT_LIFETIME_TESTS_BOX_H_
#define CPP_STUDY_CHAPTERS_09_OBJECT_LIFETIME_TESTS_BOX_H_

// int 하나를 소유한다. 복사할 수 없고 이동만 된다.
class Box {
 public:
  explicit Box(int value);
  Box(const Box& other) = delete;
  Box& operator=(const Box& other) = delete;
  Box(Box&& other) noexcept;
  Box& operator=(Box&& other) noexcept;
  ~Box();

  bool has_value() const { return data_ != nullptr; }
  // 비어 있으면 0.
  int value() const { return data_ != nullptr ? *data_ : 0; }

 private:
  int* data_{nullptr};
};

#endif  // CPP_STUDY_CHAPTERS_09_OBJECT_LIFETIME_TESTS_BOX_H_
