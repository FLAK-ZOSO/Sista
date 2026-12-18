/*
 * SPDX-FileCopyrightText: 2026 FLAK-ZOSO <mattia.marchese.2006@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-only
 */
#include "../include/sista/cursor.hpp"
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ostringstream output;
    auto* original = std::cout.rdbuf(output.rdbuf());
    {
        sista::Cursor cursor;
        cursor.goTo(sista::Coordinates(0, 0));
        cursor.goTo(sista::Coordinates(65535, 65535));
        cursor.goTo(static_cast<std::uint16_t>(65535), static_cast<std::uint16_t>(65535));
    }
    std::cout.rdbuf(original);
    if (output.str() != "\x1b[?25l\x1b[3;2H\x1b[65538;65537H\x1b[65535;65535H\x1b[?25h") {
        std::cerr << "Cursor boundary output did not match expected escape sequences\n";
        return 1;
    }
}
