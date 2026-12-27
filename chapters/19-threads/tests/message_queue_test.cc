#include "message_queue.h"

#include <format>
#include <thread>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> messages;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{1}},
                                {{5}},
                                {{1, 2}},
                                {{2, 1}},
                                {{1, 2, 3}},
                                {{3, 2, 1}},
                                {{0, 0}},
                                {{-1, 1}},
                                {{7, 7, 7}},
                                {{10, 20, 30, 40}},
                                {{9, 8, 7, 6, 5}},
                                {{1, 3, 5, 7, 9}},
                                {{100}},
                                {{-5, -4, -3}},
                                {{4, 4, 5, 5}},
                                {{1, 0, 1, 0, 1}},
                                {{11, 22, 33}},
                                {{6, 5, 4, 3, 2, 1}},
                                {{42, 43}},
                                {{1, 2, 3, 4, 5, 6, 7, 8}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    MessageQueue queue;
    std::vector<int> received;
    {
      const std::jthread consumer{[&queue, &received, &test] {
        for (std::size_t i{}; i < test.messages.size(); ++i) {
          received.push_back(queue.Pop());
        }
      }};
      const std::jthread producer{[&queue, &test] {
        for (const int message : test.messages) {
          queue.Push(message);
        }
      }};
    }
    if (received != test.messages) {
      std::cout << std::format("case {}: 보낸 값 {}, 받은 값 {}\n", number,
                               ToString(test.messages), ToString(received));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
