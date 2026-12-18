#ifndef ADDER_WREG_HPP
#define ADDER_WREG_HPP

#include "ember.hpp"
#include <string_view>
#include "ember_saboteurs.hpp"

#include "adder.hpp"

namespace debug
{

template <typename T> class adder_wreg : public ember::IModule
{
  private:
    const std::string name;
    const size_t inBwA;
    const size_t inBwB;
    const size_t outBw;

    // Internal saboteurs
    ember::saboteur::ff<T> outreg;

    // Internal saboteurs
    adder<T>* comb_add;

  public:
    ember::inPort<T> A, B;
    ember::outPort<T> C;

    void connect ();
    void connect (ember::port<T>* _A, ember::port<T>* _B);

    std::string_view id ();
    void reset ();
    void update ();
    void eval ();
    std::vector<ember::ISaboteur*> getSaboteurs ();

    adder_wreg (const char* _id, const size_t bitwidth_a, const size_t bitwidth_b);
    virtual ~adder_wreg ();
};

} // namespace debug

#include "adder_wreg.tpp"

#endif
