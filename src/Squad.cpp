//
// Created by gil7s on 17/01/2026.
//

#include "Squad.h"

#include "Hunter.h"
Squad::Squad(int id): id(id), hunter_head(nullptr){}

int Squad::get_aura() const {
    return total_aura;
}

void Squad::update_fights() {
    if (hunter_head != nullptr) {
        hunter_head->increment_fights();
    }
}


int Squad::fight(Squad& other) {
    update_fights();
    other.update_fights();
    if(total_aura + squad_xp == other.total_aura + other.squad_xp) {
        if(total_nen == other.total_nen) {
            squad_xp ++;
            other.squad_xp++;
            return 0;
        }
        if(total_nen > other.total_nen) {
            squad_xp += 3;
            return 2;
        }
        other.squad_xp += 3;
        return 4;
    }
    if(total_aura + squad_xp > other.total_aura + other.squad_xp) {
        squad_xp += 3;
        return 1;
    }
    other.squad_xp += 3;
    return 3;
}

int Squad::forcing_ability(){
    return total_nen.getEffectiveNenAbility() + total_aura + squad_xp;
}