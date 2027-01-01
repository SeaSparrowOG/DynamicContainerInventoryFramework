#pragma once

#include "_Condition.hpp"

namespace Rule {
    FoundIDs process_world(const RE::TESWorldSpace *thing) {
        assert(thing);
        static std::unordered_map<RE::FormID, FoundIDs> cache{};
        const auto thingID = thing->GetFormID();
        if (const auto it = cache.find(thingID); it != cache.end()) {
            return it->second;
        }        

        std::stack<const RE::TESWorldSpace*> pending{};
        const auto* parent = thing->parentWorld;
        while (parent) {
            pending.push(parent);
            parent = parent->parentWorld;
        }

        IDSet topParents;
        IDSet topKeywords;
        while (!pending.empty()) {
            const auto* top = pending.top();
            pending.pop();
            
            const auto topID = top->GetFormID();
            if (const auto it = cache.find(topID); it != cache.end()) {
                topParents.insert_range(it->second.parents);
                topKeywords.insert_range(it->second.keywords);
                continue;
            }

            topParents.insert(topID);
            if (const auto* kwdForm = skyrim_cast<const RE::BGSKeywordForm*>(top); kwdForm) {
                for (const auto* kwd : std::span(kwdForm->keywords, kwdForm->numKeywords)) {
                    if (kwd) {
                        topKeywords.insert(kwd->GetFormID());
                    }
                }
            }
            FoundIDs entry{};
            entry.keywords = topKeywords;
            entry.parents = topParents;
            cache[topID] = std::move(entry);
        }

        topParents.insert(thingID);
        if (const auto* kwdForm = skyrim_cast<const RE::BGSKeywordForm*>(thing); kwdForm) {
            for (const auto* kwd : std::span(kwdForm->keywords, kwdForm->numKeywords)) {
                if (kwd) {
                    topKeywords.insert(kwd->GetFormID());
                }
            }
        }

        FoundIDs entry{};
        entry.keywords = topKeywords;
        entry.parents = topParents;
        cache[thingID] = std::move(entry);
    }
}