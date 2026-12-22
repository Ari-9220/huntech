//
// Created by gil7s on 17/01/2026.
//

#ifndef HUNTER_H
#define HUNTER_H

#include <memory>

#include "Squad.h"
#include "wet2util.h"


class Hunter {
    int id;
    Squad* squad;
    NenAbility nen;              // Cumulative nen
    NenAbility nen_correction{};   // Correction to add (from force_join)
    Hunter* parent;
    int aura;
    int fights_had;

public:
    Hunter(int id, const NenAbility& nen, int aura, int fights_had);
    Hunter() = delete;
    ~Hunter() = default;

    int get_hunter_fights_number();
    int get_aura();
    NenAbility get_partial_nen();
    Hunter* get_parent();
    Hunter* find_root();
    void set_parent(Hunter* n_parent);
    void set_squad(Squad* squad);
    void apply_corrections(Hunter* root);
    void set_cumulative_nen(const NenAbility& cumulative);
    void add_nen_correction(const NenAbility& correction);
    NenAbility get_nen() const;
    void increment_fights();
    bool is_dead();
};


#endif //HUNTER_H
