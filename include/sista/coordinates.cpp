/*
 * SPDX-FileCopyrightText: 2023-2026 FLAK-ZOSO <mattia.marchese.2006@gmail.com>
 * SPDX-License-Identifier: GPL-3.0-only
 */

/** \file coordinates.cpp
 *  \brief Implementation of the Coordinates struct and its hash function.
 * 
 *  This file contains the implementation of the Coordinates struct, which represents
 *  2D coordinates with x and y values. It includes constructors, conversion methods,
 *  and overloaded operators for comparison and arithmetic operations. Additionally,
 *  it provides a specialization of std::hash for using Coordinates in hash-based containers.
 * 
 *  \author FLAK-ZOSO
 *  \date 2022-2026
 *  \version 3.2.0
 *  \see Border
 *  \copyright GNU General Public License v3.0
 */
#include "coordinates.hpp"
#include <cstdint>

namespace sista {
    Coordinates::Coordinates(): y(0), x(0) {} // Constructor
    Coordinates::Coordinates(unsigned short y_, unsigned short x_): y(y_), x(x_) {} // Constructor

    Coordinates Coordinates::fromPair(const std::pair<unsigned short, unsigned short>& p) {
        return Coordinates(p.first, p.second);
    }
    std::pair<unsigned short, unsigned short> Coordinates::toPair() const {
        return std::make_pair(y, x);
    }

    bool Coordinates::operator==(const Coordinates& other) const {
        return (y == other.y && x == other.x);
    }
    bool Coordinates::operator!=(const Coordinates& other) const {
        return (y != other.y || x != other.x);
    }
    bool Coordinates::operator<(const Coordinates& other) const {
        if (y != other.y)
            return y < other.y;
        return x < other.x;
    }
    Coordinates Coordinates::operator+(const Coordinates& other) const {
        return Coordinates(y + other.y, x + other.x);
    }
    Coordinates Coordinates::operator-(const Coordinates& other) const {
        return Coordinates(y - other.y, x - other.x);
    }
    Coordinates Coordinates::operator*(const unsigned short multiplier) const {
        return Coordinates(y*multiplier, x*multiplier);
    }
    Coordinates Coordinates::operator+=(const Coordinates& other) {
        y += other.y;
        x += other.x;
        return *this;
    }
    Coordinates Coordinates::operator-=(const Coordinates& other) {
        y -= other.y;
        x -= other.x;
        return *this;
    }
};


std::size_t std::hash<sista::Coordinates>::operator()(const sista::Coordinates& c) const noexcept {
    return (std::size_t(c.y) << 16) ^ std::size_t(c.x);
} // Simple hash function for Coordinates - combines y and x into a single size_t
