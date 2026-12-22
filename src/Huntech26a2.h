#ifndef HUNTECH26A2_H_
#define HUNTECH26A2_H_
#include "wet2util.h"
#include "SearchTree.h"
#include "hash_map.h"
#include "Hunter.h"
#include "Squad.h"
#include <memory>


class Huntech {
private:
    AVLTree<int, std::shared_ptr<Squad>>* squads_by_id;
    AVLTree<SquadKey, std::shared_ptr<Squad>>* squads_by_rank;
    Hash_Map<std::shared_ptr<Hunter>>* hunters;


public:
    Huntech();
    virtual ~Huntech();

    StatusType add_squad(int squadId);
    
    StatusType remove_squad(int squadId);
    
    StatusType add_hunter(int hunterId,
                          int squadId,
                          const NenAbility &nenType,
                          int aura,
                          int fightsHad);

    output_t<int> squad_duel(int squadId1, int squadId2);

    output_t<int> get_hunter_fights_number(int hunterId);

    output_t<int> get_squad_experience(int squadId);

    output_t<int> get_ith_collective_aura_squad(int i);

    output_t<NenAbility> get_partial_nen_ability(int hunterId);

    StatusType force_join(int forcingSquadId, int forcedSquadId);
};

#endif // HUNTECH26A2_H_
