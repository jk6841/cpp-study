#ifndef CPP_STUDY_CHAPTERS_23_MULTIPLE_FILES_EXERCISES_ORDER_ORDER_H_
#define CPP_STUDY_CHAPTERS_23_MULTIPLE_FILES_EXERCISES_ORDER_ORDER_H_

#include <vector>

// 상품 합계가 이 값 이상이면 배송비가 없다.
inline constexpr int kFreeShippingLimit{50000};
inline constexpr int kShippingFee{3000};

// 상품 합계에 배송비를 더한 값. 상품이 없으면 0.
int Total(const std::vector<int>& prices);

#endif  // CPP_STUDY_CHAPTERS_23_MULTIPLE_FILES_EXERCISES_ORDER_ORDER_H_
