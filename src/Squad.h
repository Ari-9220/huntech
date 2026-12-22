//
// Created by gil7s on 17/01/2026.
//

#ifndef SQUAD_H
#define SQUAD_H
#include "wet2util.h"

class Hunter; //forward declaration
class Squad {
    int id;
    int hunter_count{};//amount of hunters in the squad
    int squad_xp{};
    int total_aura{};
    NenAbility total_nen;
    Hunter* hunter_head;

public:
    explicit Squad(int id);
    ~Squad()=default;

    int get_hunter_count() const {
        return hunter_count;
    }
    Hunter* get_hunter_head() {
        return hunter_head;
    }
    int get_aura() const;
    void add_hunter_count(int new_hunter_count) {
        hunter_count += new_hunter_count;
    }
    void add_aura(int aura) {
        total_aura += aura;
    }
    void set_hunter_head(Hunter* hunter) {
        hunter_head = hunter;
    }
    int fight(Squad& squad);
    void update_fights();
    int get_xp() {
        return squad_xp;
    }
    int get_id() {
        return id;
    }
    int forcing_ability();
    void update_total_nen(const NenAbility& nen_ability) {
        total_nen += nen_ability;
    }
    NenAbility get_nen() const {
        return total_nen;
    }
    void add_xp(int xp) {
        squad_xp += xp;
    }
};

struct SquadKey {
    int aura;
    int id;

    SquadKey(int aura, int id) : aura(aura), id(id) {}

    bool operator <(const SquadKey& other) const {
        if (aura != other.aura) {
            return aura < other.aura;
        }
        return id < other.id;
    }
    bool operator==(const SquadKey& other) const {
        return id == other.id;
    }
    bool operator >(const SquadKey& other) const {
        return other < *this;
    }
};

#endif //SQUAD_H
