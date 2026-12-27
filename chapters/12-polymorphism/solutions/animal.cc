#include "animal.h"

std::string Animal::Introduce() const { return name_ + " says " + Sound(); }

std::string Dog::Sound() const { return "woof"; }

std::string Cat::Sound() const { return "meow"; }
