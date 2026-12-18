#pragma once

#include "emf_baseline_dtypes.hpp"
#include "FM_contracts.hpp"
#include "em_isaboteur.hpp"

#include <vector>

namespace ember {

namespace fault {

// Weighted Uniform Distribution over components size
template<FaultClass FM>
ISaboteur<FM>* uniform(const std::vector<ISaboteur<FM>*>& vec);

} // namespace fault

} // namespace ember

#include "tpp/emf_random.tpp"
