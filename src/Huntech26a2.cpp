#include "Huntech26a2.h"

Huntech::Huntech() {
    squads_by_id = new AVLTree<int, std::shared_ptr<Squad>>;
    squads_by_rank = new AVLTree<SquadKey, std::shared_ptr<Squad>>;
    hunters = new Hash_Map<std::shared_ptr<Hunter>>;
}

Huntech::~Huntech() {
    delete squads_by_id;
    delete squads_by_rank;
    delete hunters;
}

StatusType Huntech::add_squad(int squadId) {
    if(squadId <= 0) {
        return StatusType::INVALID_INPUT;
    }
    if(squads_by_id->find(squadId)) {
        return StatusType::FAILURE;
    }
    try {
        auto squad = std::make_shared<Squad>(squadId);
        SquadKey sk = SquadKey(0, squadId);
        squads_by_id->insert(squadId, squad);
        squads_by_rank->insert(sk, squad);
    } catch (const std::bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
    return StatusType::SUCCESS;
}

StatusType Huntech::remove_squad(int squadId) {
    if(squadId <= 0) {
        return StatusType::INVALID_INPUT;
    }
    auto wrapped_squad = squads_by_id->find(squadId);
    if(!wrapped_squad) {
        return StatusType::FAILURE;
    }
    try {
        std::shared_ptr<Squad> squad = *wrapped_squad; //now we can access squad
        Hunter* root = squad->get_hunter_head();
        if (root != nullptr) {
            root->set_squad(nullptr);
        }
        squad->set_hunter_head(nullptr);
        squads_by_rank->remove(SquadKey(squad->get_aura(), squadId));
        squads_by_id->remove(squadId);
    } catch (const std::bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
    return StatusType::SUCCESS;
}


StatusType Huntech::add_hunter(int hunterId,
                               int squadId,
                               const NenAbility &nenType,
                               int aura,
                               int fightsHad)
{
    if(hunterId <= 0 || squadId <= 0 || !nenType.isValid() || aura < 0 || fightsHad < 0) {
        return StatusType::INVALID_INPUT;
    }
    auto wrapped_squad = squads_by_id->find(squadId);
    auto hunter = hunters->search(hunterId);
    if(!wrapped_squad || hunter) {
        return StatusType::FAILURE;
    }
    try {
        std::shared_ptr<Squad> squad = *wrapped_squad; //now we can access squad
        Squad* squad_ptr = squad.get();
        auto new_hunter = std::make_shared<Hunter>(hunterId, nenType, aura, fightsHad);
        squads_by_rank->remove(SquadKey(squad->get_aura(), squadId));
        squad->add_aura(new_hunter->get_aura());
        NenAbility cumulative_nen = squad->get_nen();
        cumulative_nen += nenType;  // Add this hunter's nen
        squad->update_total_nen(nenType);
        squads_by_rank->insert(SquadKey(squad->get_aura(), squadId), squad);
        if(squad->get_hunter_count() == 0) {
            new_hunter->set_cumulative_nen(nenType);
            new_hunter->set_squad(squad_ptr);
            squad->set_hunter_head(new_hunter.get());
        } else {
            new_hunter->set_cumulative_nen(cumulative_nen);
            new_hunter->set_parent(squad->get_hunter_head());
            new_hunter->apply_corrections(squad->get_hunter_head()); //update nen and fights according to group's root
        }
        hunters->insert(hunterId, new_hunter);
        squad->add_hunter_count(1);
    } catch (const std::bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
    return StatusType::SUCCESS;
}

output_t<int> Huntech::squad_duel(int squadId1, int squadId2) {
    if(squadId1 <=0 || squadId2 <= 0 || squadId1 == squadId2) {
        return StatusType::INVALID_INPUT;
    }
    auto wrapped_squad1 = squads_by_id->find(squadId1);
    auto wrapped_squad2 = squads_by_id->find(squadId2);
    if(!wrapped_squad1 || !wrapped_squad2) {
        return StatusType::FAILURE;
    }
    auto squad1 = *wrapped_squad1;
    auto squad2 = *wrapped_squad2;
    if(!squad1->get_hunter_count() || !squad2->get_hunter_count()) {
        return StatusType::FAILURE;
    }
    try {
        int fight_result = squad1->fight(*squad2);
        return fight_result;
    } catch (const std::bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
}

output_t<int> Huntech::get_hunter_fights_number(int hunterId) {
    if(hunterId <= 0) {
        return StatusType::INVALID_INPUT;
    }
    auto wrapped_hunter = hunters->search(hunterId);
    if(!wrapped_hunter) {
        return StatusType::FAILURE;
    }
    try {
        auto hunter = *wrapped_hunter;
        int fight_number = hunter->get_hunter_fights_number();
        return fight_number;
    } catch (const std::bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
}

output_t<int> Huntech::get_squad_experience(int squadId) {
    if(squadId <= 0) {
        return StatusType::INVALID_INPUT;
    }
    auto wrapped_squad = squads_by_id->find(squadId);
    if(!wrapped_squad) {
        return StatusType::FAILURE;
    }
    try {
        auto squad = *wrapped_squad;
        int xp = squad->get_xp();
        return xp;
    } catch (const std::bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
}

output_t<int> Huntech::get_ith_collective_aura_squad(int i) {
    auto wrapped_data = squads_by_rank->get_ith_data(i);
    if (wrapped_data == nullptr){
        return StatusType::FAILURE;
    }
    try {
        auto idx_data = *wrapped_data;
        int squadId = idx_data->get_id();
        return squadId;
    } catch (const std::bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
}

output_t<NenAbility> Huntech::get_partial_nen_ability(int hunterId) {
    if(hunterId <= 0) {
        return StatusType::INVALID_INPUT;
    }
    auto wrapped_hunter = hunters->search(hunterId);
    if(!wrapped_hunter) {
        return StatusType::FAILURE;
    }
    auto hunter = *wrapped_hunter;
    if(hunter->is_dead()) {
        return StatusType::FAILURE;
    }
    try {
       auto partial_nen = hunter->get_partial_nen();
        return partial_nen;
    } catch (const std::bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
}

StatusType Huntech::force_join(int forcingSquadId, int forcedSquadId) {
    if(forcingSquadId <= 0 || forcedSquadId <= 0 || forcingSquadId == forcedSquadId) {
        return StatusType::INVALID_INPUT;
    }
    auto w_forcing = squads_by_id->find(forcingSquadId);
    auto w_forced = squads_by_id->find(forcedSquadId);
    if(!w_forcing || !w_forced) {
        return StatusType::FAILURE;
    }
    auto forcing_s = *w_forcing;
    auto forced_s = *w_forced;
    int forcing_ability = forcing_s->forcing_ability();
    int forced_ability = forced_s->forcing_ability();
    if(forcing_s->get_hunter_count() == 0 || forced_ability >= forcing_ability) {
        return StatusType::FAILURE;
    }
    try {
        Hunter* forcing_head = forcing_s->get_hunter_head();
        Hunter* forced_head = forced_s->get_hunter_head();
        if(forced_head == nullptr) {
            squads_by_id->remove(forcedSquadId);
            squads_by_rank->remove(SquadKey(forced_s->get_aura() ,forcedSquadId));
            return StatusType::SUCCESS;
        }
        squads_by_rank->remove(SquadKey(forcing_s->get_aura(), forcingSquadId));
        forcing_s->add_aura(forced_s->get_aura());
        NenAbility forcing_total_nen = forcing_s->get_nen();
        forcing_s->update_total_nen(forced_s->get_nen());
        int forcing_size = forcing_s->get_hunter_count();
        int forced_size = forced_s->get_hunter_count();
        forcing_s->add_hunter_count(forced_size);
        forced_head->add_nen_correction(forcing_total_nen);
        forcing_s->add_xp(forced_s->get_xp());
        if (forced_size <= forcing_size) {        //union by size
            forced_head->set_parent(forcing_head);
            forced_head->set_squad(nullptr);
            forced_head->apply_corrections(forcing_head);
        } else {
            forcing_head->set_parent(forced_head);
            forcing_head->set_squad(nullptr);
            forcing_head->apply_corrections(forced_head);
            forcing_s->set_hunter_head(forced_head);
            forced_head->set_squad(forcing_s.get());
        }
        forced_s->set_hunter_head(nullptr);
        squads_by_rank->remove(SquadKey(forced_s->get_aura(), forcedSquadId));
        squads_by_id->remove(forcedSquadId);
        squads_by_rank->insert(SquadKey(forcing_s->get_aura(), forcingSquadId), forcing_s);
    }catch (const std::bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
    return StatusType::SUCCESS;
}
