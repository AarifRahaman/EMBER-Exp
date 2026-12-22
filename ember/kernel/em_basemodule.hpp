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
        return m_name;
    }

    const std::vector<std::shared_ptr<BaseModule>>& getChildren() {     //A getter which gives 'read only' list of child module
        return m_submodules;
    }

    void lock() {
        m_locked = true;
    }

    void unlock() {
        m_locked = false;
    }
    
    template <FaultClass FM>
    std::vector<std::weak_ptr<ISaboteur<FM>>> getSaboteurs() const {          //Returns vector of weak pointer to saboteurs 

        auto matches = filterLocalSaboteurs<FM>();

        for (std::shared_ptr<BaseModule> child : m_submodules) {
            auto child_matches = child->getSaboteurs<FM>();
            matches.insert(matches.end(), child_matches.begin(), child_matches.end());      //Appending whole matching container as weak pointer
        }

        return matches;                                                     // We can use .lock() to check whether object still alive and that will return shared_ptr 
    }

protected:
    
    std::string m_name;
    std::vector<std::weak_ptr<IObject>> m_local_saboteurs;
    std::vector<std::shared_ptr<BaseModule>> m_submodules;
    bool m_locked = false;    

    template <FaultClass FM>
    void registerSaboteur(std::shared_ptr<ISaboteur<FM>>& saboteur) {                        //Saboteur registration (parameter argument is a shared ptr after instantiation)
        m_local_saboteurs.insert(m_local_saboteurs.end(), saboteur);                        // conversion of shared_ptr to weak_ptr happens 
    }

    bool registerSubmodule(std::shared_ptr<BaseModule>& submodule) {        //Child module registration only in unlocked condition
        if (m_locked) {
            return false;
        }
        m_submodules.insert(m_submodules.end(), submodule);
        return true;
    }

    template <FaultClass FM>
    std::vector<std::weak_ptr<ISaboteur<FM>>> filterLocalSaboteurs() const {          //Filtering routine on saboteur for particular fault 
    
    std::vector<std::weak_ptr<ISaboteur<FM>>> filtered;
    
    for (std::weak_ptr<IObject> list : m_local_saboteurs) {
        std::shared_ptr<IObject> object = list.lock();                                                  //Using lock() to return shared ptr
        std::shared_ptr<ISaboteur<FM>> saboteur = std::dynamic_pointer_cast<ISaboteur<FM>>(object);

        if (saboteur != nullptr) {
            filtered.insert(filtered.end(), saboteur);
        }
    }
    return filtered;
    }

    explicit BaseModule(std::string name) : m_name(std::move(name)) {           //Just move the name to member variable(m_name) for avoiding extra copy
    }
     
};

} // namespace ember
