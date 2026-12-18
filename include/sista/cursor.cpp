/*
 * SPDX-FileCopyrightText: 2023-2026 FLAK-ZOSO <mattia.marchese.2006@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-only
 */

/** \file cursor.cpp
 *  \brief Implementation of the Cursor class for representing and manipulating the terminal cursor.
 * 
 *  This file contains the implementation of the Cursor class, which provides methods to
 *  manipulate the terminal cursor, including moving to specific coordinates, erasing parts
 *  of the screen or line, and moving the cursor in various directions. The class also
 *  handles hiding and showing the cursor upon creation and destruction.
 * 
 *  \author FLAK-ZOSO
 *  \date 2022-2026
 *  \version 4.0.0-alpha.1
 *  \see Border
 *  \copyright GNU General Public License v3.0
 */
#include "cursor.hpp"
#include <iostream>

namespace sista {
    const std::uint16_t Cursor::offset_y = 3; // Offset for the y coordinate (empyrical)
    const std::uint16_t Cursor::offset_x = 2; // Offset for the x coordinate (empyrical)

    void clearScreen(bool spaces) {
        if (spaces) {
            std::cout << CLS; // Clear screen
            std::cout << SSB; // Clear scrollback buffer
        }
        std::cout << TL; // Move cursor to top-left corner
    }

    Cursor::Cursor() {
        std::cout << HIDE_CURSOR;
    }
    Cursor::~Cursor() {
        std::cout << SHOW_CURSOR;
    }

    void Cursor::goTo(std::uint16_t y_, std::uint16_t x_) const {
        std::cout << CSI << y_ << ";" << x_ << CHA;
    }
    void Cursor::goTo(sista::Coordinates coordinates_) const {
        // Preserve the full coordinate range when adding terminal offsets.
        std::cout << CSI << (static_cast<std::uint32_t>(coordinates_.y) + offset_y)
                  << ";" << (static_cast<std::uint32_t>(coordinates_.x) + offset_x) << CHA;
    }

    void Cursor::eraseScreen(EraseScreen eraseScreen_) const {
        std::cout << CSI << static_cast<int>(eraseScreen_) << "J";
    }
    void Cursor::eraseLine(EraseLine eraseLine_, bool moveCursor) const {
        std::cout << CSI << static_cast<int>(eraseLine_) << "K";
        if (moveCursor) {
            std::cout << '\r'; // Move cursor to start of line
        }
    }

    void Cursor::move(MoveCursor moveCursor_, std::uint16_t n=1) const {
        std::cout << CSI << n << static_cast<char>(moveCursor_);
    }
    void Cursor::move(MoveCursorDEC moveCursorDEC_) const {
        std::cout << ESC << ' ' << static_cast<int>(moveCursorDEC_);
    }
    void Cursor::move(MoveCursorSCO moveCursorSCO_) const {
        std::cout << ESC << ' ' << static_cast<char>(moveCursorSCO_);
    }
};
