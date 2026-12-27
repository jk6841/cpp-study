#ifndef CPP_STUDY_CHAPTERS_12_POLYMORPHISM_TESTS_ANIMAL_H_
#define CPP_STUDY_CHAPTERS_12_POLYMORPHISM_TESTS_ANIMAL_H_

#include <string>

class Animal {
 public:
  explicit Animal(const std::string& name) : name_{name} {}
  virtual ~Animal() = default;

  virtual std::string Sound() const = 0;

  // "이름 says 소리" 모양이다.
  std::string Introduce() const;

 private:
  std::string name_;
};

// Sound()는 "woof".
class Dog : public Animal {
 public:
  using Animal::Animal;
  std::string Sound() const override;
};

// Sound()는 "meow".
class Cat : public Animal {
 public:
  using Animal::Animal;
  std::string Sound() const override;
};

#endif  // CPP_STUDY_CHAPTERS_12_POLYMORPHISM_TESTS_ANIMAL_H_
