#include "relay.h"

#include <utility>

// TODO: README의 설명대로 완성한다.
template <typename T>
void Relay([[maybe_unused]] Shelf& shelf, [[maybe_unused]] T&& item) {}

// 아래 세 줄은 고치지 않는다. test가 쓰는 type으로 template을 만들어 둔다.
template void Relay<Item&>(Shelf&, Item&);
template void Relay<const Item&>(Shelf&, const Item&);
template void Relay<Item>(Shelf&, Item&&);
