#pragma once

#include "em_iobject.hpp"
#include "emf_baseline_dtypes.hpp"
#include "FM_contracts.hpp"

#include <cstddef>
#include <type_traits>


namespace ember {

// Component Interface

template<FaultClass FM>
class ISaboteur : public virtual IObject {
  protected:
    ISaboteur() {}

  public:
    
    virtual void clearAllMasks() = 0;

    virtual void applyAllFaults() = 0;
  
    virtual std::size_t locations(const std::type_identity<FM>) const = 0;

    virtual void genFaultMask(const std::type_identity<FM>) = 0;

    virtual void clearFaultMask(const std::type_identity<FM>) = 0;

    virtual void applyFault(const std::type_identity<FM>) = 0;

};

} // namespace ember
