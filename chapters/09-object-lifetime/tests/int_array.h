#ifndef CPP_STUDY_CHAPTERS_09_OBJECT_LIFETIME_TESTS_INT_ARRAY_H_
#define CPP_STUDY_CHAPTERS_09_OBJECT_LIFETIME_TESTS_INT_ARRAY_H_

// int를 size개 담는 배열. 처음 값은 모두 0이다.
class IntArray {
 public:
  explicit IntArray(int size);
  IntArray(const IntArray& other);
  IntArray& operator=(const IntArray& other);
  ~IntArray();

  int size() const { return size_; }

  // 범위 밖이면 Get은 0, Set은 아무것도 하지 않는다.
  int Get(int index) const {
    return index >= 0 && index < size_ ? data_[index] : 0;
  }
  void Set(int index, int value) {
    if (index >= 0 && index < size_) {
      data_[index] = value;
    }
  }

 private:
  int* data_{nullptr};
  int size_{};
};

#endif  // CPP_STUDY_CHAPTERS_09_OBJECT_LIFETIME_TESTS_INT_ARRAY_H_
