#ifndef CPP_STUDY_CHAPTERS_09_OBJECT_LIFETIME_TESTS_TRACKER_H_
#define CPP_STUDY_CHAPTERS_09_OBJECT_LIFETIME_TESTS_TRACKER_H_

// 살아 있는 Tracker의 수를 alive에 유지한다.
class Tracker {
 public:
  explicit Tracker(int& alive);
  Tracker(const Tracker& other);
  Tracker& operator=(const Tracker& other) = delete;
  ~Tracker();

 private:
  int* alive_;
};

#endif  // CPP_STUDY_CHAPTERS_09_OBJECT_LIFETIME_TESTS_TRACKER_H_
