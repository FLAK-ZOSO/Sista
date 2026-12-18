/*
 * SPDX-FileCopyrightText: 2022-2026 FLAK-ZOSO <mattia.marchese.2006@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-only
 */

/** \file sista.cpp
 *  \brief A demo of the SwappableField class from the Sista library.
 *
 *  This demo creates a SwappableField, adds several Pawns with different
 *  characters and colors, and moves them around the field in a loop,
 *  demonstrating the swapping functionality.
 *
 *  It compiles the Sista library included with the repository as described
 *  in the Makefile, and requires a terminal that supports ANSI escape codes.
 *
 *  \author FLAK-ZOSO
 *  \date 2022-2026
 *  \version 4.0.0-alpha.1
 *  \see SwappableField
 *  \see Field
 *  \see Pawn
 *  \see Border
 *  \see Coordinates
 *  \see ANSISettings
 *  \copyright GNU General Public License v3.0
 */
#include <chrono>
#include <thread>
#include <iostream>
#include <vector>
#include "include/sista/sista.hpp"

#define TEST_SIZE 42


int main() {
    std::ios_base::sync_with_stdio(false);
    sista::resetAnsi(); // Reset the settings

    std::vector<std::shared_ptr<sista::Pawn>> pawns = {
        std::make_shared<sista::Pawn>(
            'X', sista::Coordinates(0, 0),
            sista::ANSISettings(
                sista::ForegroundColor::RED,
                sista::BackgroundColor::BLACK,
                sista::Attribute::BRIGHT
            )
        ),
        std::make_shared<sista::Pawn>(
            'O', sista::Coordinates(TEST_SIZE*0.2/2, TEST_SIZE*0.7),
            sista::ANSISettings(
                sista::ForegroundColor::BLUE,
                sista::BackgroundColor::BLACK,
                sista::Attribute::BRIGHT
            )
        ),
        std::make_shared<sista::Pawn>(
            '@', sista::Coordinates(TEST_SIZE*0.3, 0),
            sista::ANSISettings(
                sista::ForegroundColor::MAGENTA,
                sista::BackgroundColor::YELLOW,
                sista::Attribute::REVERSE
            )
        ),
        std::make_shared<sista::Pawn>(
            '%', sista::Coordinates(TEST_SIZE*0.5/2, TEST_SIZE*0.5),
            sista::ANSISettings(
                sista::ForegroundColor::YELLOW,
                sista::BackgroundColor::MAGENTA,
                sista::Attribute::REVERSE
            )
        ),
        std::make_shared<sista::Pawn>(
            '!', sista::Coordinates(TEST_SIZE*0.7/2, TEST_SIZE*0.2),
            sista::ANSISettings(
                sista::ForegroundColor::CYAN,
                sista::BackgroundColor::BLACK,
                sista::Attribute::BRIGHT
            )
        ),
        std::make_shared<sista::Pawn>(
            '#', sista::Coordinates(TEST_SIZE*0.8/2, TEST_SIZE*0.8),
            sista::ANSISettings(
                sista::ForegroundColor::GREEN,
                sista::BackgroundColor::BLACK,
                sista::Attribute::BRIGHT
            )
        )
    };
    sista::Border border(
        '@', sista::ANSISettings(
            sista::ForegroundColor::YELLOW,
            sista::BackgroundColor::BLACK,
            sista::Attribute::STRIKETHROUGH
        )
    );
    sista::SwappableField field(TEST_SIZE, TEST_SIZE/2);
    for (auto pawn : pawns) {
        field.addPawn(pawn);
    }
    std::vector<sista::Coordinates> coords(pawns.size());
    field.print(border);
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    for (int i=0; i<TEST_SIZE*TEST_SIZE/2; i++) {
        coords[0] = field.movingByCoordinates(pawns[0].get(), 1, 1, sista::Effect::PACMAN);
        coords[1] = field.movingByCoordinates(pawns[1].get(), -1, -1, sista::Effect::PACMAN);
        coords[2] = field.movingByCoordinates(pawns[2].get(), -1, 1, sista::Effect::PACMAN);
        coords[3] = field.movingByCoordinates(pawns[3].get(), 1, -1, sista::Effect::PACMAN);
        coords[4] = field.movingByCoordinates(pawns[4].get(), 1, 0, sista::Effect::PACMAN);
        coords[5] = field.movingByCoordinates(pawns[5].get(), 0, 1, sista::Effect::PACMAN);
        for (int k=0; k<(int)pawns.size(); k++) {
            field.addPawnToSwap(pawns[k].get(), coords[k]);
        }
        field.applySwaps();

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << std::flush;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    return 0;
}
