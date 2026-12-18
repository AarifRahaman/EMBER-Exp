#pragma once

#include <string_view>

namespace ember {

class IObject {
  public:
    virtual std::string_view id() = 0;
};

} // namespace ember
