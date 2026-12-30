#pragma once

namespace Hooks {
    constexpr bool PLUGIN_HOOKS = true;
    constexpr bool PLUGIN_USES_TRAMPOLINE = true;
    constexpr size_t ALLOC_SIZE = 28u;
    
    [[nodiscard]]
    inline bool Install() {
        return true;
    }
}