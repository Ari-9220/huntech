//
// Created by gil7s on 17/01/2026.
//

#include "Hunter.h"

Hunter::Hunter(int id, const NenAbility &nen, int aura, int fights_had) :
id(id), squad(nullptr), nen(nen) ,parent(nullptr), aura(aura), fights_had(fights_had) {}

Hunter *Hunter::get_parent() {
    return parent;
}
void Hunter::set_parent(Hunter* n_parent) {
    this->parent = n_parent;
}

void Hunter::set_squad(Squad* squad) {
    this->squad = squad;
}

void Hunter::apply_corrections(Hunter *root) {
    fights_had -= root->fights_had;
    nen_correction -= root->nen_correction;
}


Hunter *Hunter::find_root() {
    if(this->parent == nullptr) {
        return this;
    }
    Hunter* old_parent = this->parent;
    Hunter* root = this->parent->find_root();
    if(old_parent != root) {
        this->fights_had += this->parent->fights_had;
        this->nen_correction += this->parent->nen_correction;
        this->parent = root;
    }
    return root;
}

void Hunter::increment_fights() {
    fights_had++;
}

bool Hunter::is_dead() {
    Hunter* root = find_root();
    if(root->squad == nullptr) {
        return true;
    }
    return false;
}

int Hunter::get_hunter_fights_number() {
    this->find_root();
    if(parent == nullptr) {
        return fights_had;
    }
    return fights_had + parent->fights_had;
}

NenAbility Hunter::get_partial_nen() {
    this->find_root();
    if(parent == nullptr) {
        return nen + nen_correction;
    }
    return nen + nen_correction + parent->nen_correction;
}

void Hunter::set_cumulative_nen(const NenAbility& cumulative) {
    nen = cumulative;
}

void Hunter::add_nen_correction(const NenAbility& correction) {
    nen_correction += correction;
}

NenAbility Hunter::get_nen() const {
    return nen;
}

int Hunter::get_aura() {
    return aura;
}
