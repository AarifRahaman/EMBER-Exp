#pragma once

#include "em_imodule.hpp"
#include "FM_contracts.hpp"
#include "em_iobject.hpp"
#include "em_isaboteur.hpp"

#include <string>
#include <string_view>
#include <vector>
#include <utility>
#include <memory>

namespace ember {

class BaseModule : public IModule {
public:
    std::string_view id() override {
        return m_name.c_str();
    }

    const std::vector<std::shared_ptr<BaseModule>>& getChildren() {     //Return vector of shared pointer to Child Modules
        return m_submodules;
    }

    void lock() {
        m_locked = true;
    }

    void unlock() {
        m_locked = false;
    }
    
    template <FaultClass FM>
    std::vector<ISaboteur<FM>*> getSaboteurs() const {          //Return vector of raw pointer to saboteurs 

        auto matches = filterLocalSaboteurs<FM>();

        for (std::shared_ptr<BaseModule> child : m_submodules) {
            auto child_matches = child->getSaboteurs<FM>();
            matches.insert(matches.end(), child_matches.begin(), child_matches.end());      //Appending whole matching container
        }

        return matches;
    }

protected:
    explicit BaseModule(std::string name) : m_name(std::move(name)) {
    }

    template <FaultClass FM>
    void registerSaboteur(ISaboteur<FM>& saboteur) {                        //Saboteur registration
        m_local_saboteurs.insert(m_local_saboteurs.end(), &saboteur);
    }

    bool registerSubmodule(std::shared_ptr<BaseModule>& submodule) {        //Child module registration only in unlocked condition
        if (m_locked) {
            return false;
        }
        m_submodules.insert(m_submodules.end(), submodule);
        return true;
    }

private:
    std::string m_name;
    std::vector<IObject*> m_local_saboteurs;
    std::vector<std::shared_ptr<BaseModule>> m_submodules;
    bool m_locked = false;

    template <FaultClass FM>
    std::vector<ISaboteur<FM>*> filterLocalSaboteurs() const {          //Filtering routine on saboteur for particular fault 
    
    std::vector<ISaboteur<FM>*> filtered;
    
    for (IObject* object : m_local_saboteurs) {
        if (auto saboteur = dynamic_cast<ISaboteur<FM>*>(object)) {
            filtered.insert(filtered.end(), saboteur);
        }
    }
    return filtered;
    }
};

} // namespace ember
