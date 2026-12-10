#pragma once
// The game's own global variables the mod reads and writes: they are not members of any class, so no bindings carry them.
// Module-base-relative, for the GD 2.2091 executable only; used only after exe_guard accepted that executable.
// android64 (2.2091, libcocos2dcpp.so): the globals the inlined LCG (x * 214013 + 2531011) reads and stores back in GameToolbox::fast_rand (the trigger
// stream, base + 0x155aa88), GameObject::resetObject (the variance index, 0x155c680) and GJBaseGameLayer::init (the variance table, 0x155d2c0);
// tools/android_offsets.py finds each one the same way.
// android32 (2.2091, armv7): the same three globals in that binary's RW segment, reached in
// each function through a GOT-style base (literal + PC) plus an offset -- fast_rand stores
// back at base+0x38 (0xd2a6d0), GameObject::resetObject at base+0x18 (0xd2b880), and
// GJBaseGameLayer::init loads and finally stores at its base (0xd2c3f8). The literals at
// 0x3ce168 / 0x44df9c / 0x5b5538 nearby hold the multiplier 214013, not the state: writing
// a seed there overwrites the multiplier (and the next GOT literal) in the RX segment.
//
// The trigger random stream (an LCG) and its variation table: cfg `rngfix` / `rngseed` fix them on every attempt, which is what
// makes a level with random triggers repeatable (the solver's determinism rests on it).
#include <cstdint>

// (inside namespace gdoff, from gd_offsets.hpp)
inline constexpr std::uintptr_t kSeedTriggerRva = GDOFF(0x6c2e90, GD209(0x906f68, 0x90bf68), 0x155aa88, 0xd2a6d0);
inline constexpr std::uintptr_t kSeedVarIndexRva = GDOFF(0x6c2ee0, GD209(0x906fd8, 0x90bfd8), 0x155c680, 0xd2b880);
inline constexpr std::uintptr_t kSeedVarTableRva = GDOFF(0x6c2ef8, GD209(0x906ff0, 0x90bff0), 0x155d2c0, 0xd2c3f8);
