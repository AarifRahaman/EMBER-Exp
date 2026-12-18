#pragma once

#include "em_iobject.hpp"
#include "em_concepts.hpp"
#include "em_isaboteur.hpp"

#include <vector>
#include <string_view>
#include <memory>

namespace ember {

// Primitive Unit Interface
class IModule : public virtual IObject {
  protected:
    IModule() {}

  public:
    // Core Routines
    virtual void update () = 0;
    virtual void eval () = 0;

    template<FaultClass FM>
    std::vector<ISaboteur<FM>*> getSaboteurs() {}

    virtual void reset () = 0;
    virtual std::vector<std::string_view> faultModelNames() const = 0;
    
};



} // namespace ember
