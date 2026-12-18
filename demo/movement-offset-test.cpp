/*
 * SPDX-FileCopyrightText: 2026 FLAK-ZOSO <mattia.marchese.2006@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-only
 */
#include "../include/sista/sista.hpp"
#include <cstdint>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>

int main() {
    sista::Field field(3, 2);
    auto pawn = std::make_shared<sista::Pawn>('X', sista::Coordinates(1, 1), sista::ANSISettings());
    field.addPawn(pawn);
    const auto hi = std::numeric_limits<std::int32_t>::max();
    const auto lo = std::numeric_limits<std::int32_t>::min();
    auto wrapped = field.movingByCoordinates(pawn.get(), hi, hi, sista::Effect::PACMAN);
    if (wrapped != sista::Coordinates(0, 2)) return 1;
    wrapped = field.movingByCoordinates(pawn.get(), lo, lo, sista::Effect::PACMAN);
    if (wrapped != sista::Coordinates(1, 2)) return 2;
    // Negative exact multiples must wrap to column zero and carry one row.
    if (field.movingByCoordinates(pawn.get(), 0, -4, sista::Effect::MATRIX) != sista::Coordinates(0, 0)) return 3;
    for (auto n : {lo, hi}) {
        try { field.movingByCoordinates(pawn.get(), n, 0); return 4; }
        catch (const std::out_of_range&) {}
        try { field.movingByCoordinates(pawn.get(), n, n, sista::Effect::MATRIX); return 5; }
        catch (const std::range_error&) {}
    }
    field.movePawnBy(pawn.get(), hi, hi, sista::Effect::PACMAN);
    if (pawn->getCoordinates() != sista::Coordinates(0, 2)) return 6;
    return 0;
}
