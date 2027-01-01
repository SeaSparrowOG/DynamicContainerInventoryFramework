#pragma once

namespace Rule {
    template <typename T>
    using Set = std::unordered_set<T>;
    using IDSet = Set<RE::FormID>;
    
    struct ConditionParams {
        bool vendor = false;
        RE::FormID _ref  = 0u;
        RE::FormID _base = 0u;
        RE::FormID _cell = 0u;

        RE::LOCK_LEVEL _lock;

        IDSet _locAndParents{};
        IDSet _locAndParentKeywords{};
        IDSet _worldAndParents{};
        IDSet _worldAndParentKeywords{};

        RE::ActorValueOwner* _owner = nullptr;
    };

    struct FoundIDs {
        IDSet parents;
        IDSet keywords;
    };

    [[nodiscard]]
    FoundIDs process_world(const RE::TESWorldSpace* thing);

    [[nodiscard]]
    FoundIDs process_location(const RE::BGSLocation* location);

    [[nodiscard]]
    inline ConditionParams get_params(const RE::TESObjectREFR* ref) {
        assert(ref);
        ConditionParams res{};

        auto* player = RE::PlayerCharacter::GetSingleton();
        res._owner = player ? skyrim_cast<RE::ActorValueOwner*>(player) : nullptr;
        
        const auto* cell = ref->GetParentCell();
        const auto* world = ref->GetWorldspace();
        const auto* loc = cell ? cell->GetLocation() : nullptr;

        res._lock = ref->GetLockLevel();
        if (const auto* base = ref->GetBaseObject(); base) {
            res._base = base->GetFormID();
        }
        if (cell) {
            res._cell = cell->GetFormID();
        }
        if (world) {
            auto worldData = process_world(world);
            res._worldAndParents = std::move(worldData.parents);
            res._worldAndParentKeywords = std::move(worldData.keywords);
        }
        if (loc) {
            auto locData = process_location(loc);
            res._locAndParents = std::move(locData.parents);
            res._locAndParentKeywords = std::move(locData.keywords);
        }

        return res;
    }
}