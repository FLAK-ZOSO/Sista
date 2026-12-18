This documentation is kept for historical reasons, the up-to-date documentation is available at: `flak-zoso.github.io/Sista <https://flak-zoso.github.io/Sista/>`_.

``Library``
================

``Sista`` as a library is a collection of the following headers:

- ``ansi.hpp``: ANSI escape codes for terminal colors and styles
- ``border.hpp``: Border
- ``coordinates.hpp``: Coordinates manipulation
- ``cursor.hpp``: Cursor, clearScreen
- ``field.hpp``: Field
- ``pawn.hpp``: Pawn
- ``sista.hpp``: main header file, includes all the others

From this point all the elements of the library are part of the ``sista`` namespace.

``ansi.hpp``
================

This `header <https://github.com/FLAK-ZOSO/Sista/blob/main/include/sista/ansi.hpp>`_ contains the following preprocessor constants:

+-------------+-------------+-----------------------------+
| Constant    | Value       | Description                 |
+=============+=============+=============================+
| CSI         | "\x1b["     | Command Sequence Introducer |
+-------------+-------------+-----------------------------+
| ESC         | "\x1b"      | ESC                         |
+-------------+-------------+-----------------------------+
| CLS         | "\x1b[2J"   | CLean Screen                |
+-------------+-------------+-----------------------------+
| SSB         | "\x1b[3J"   | Scroll Screen Buffer        |
+-------------+-------------+-----------------------------+
| TL          | "\x1b[H"    | Top Left                    |
+-------------+-------------+-----------------------------+
| HIDE_CURSOR | "\x1b[?25l" | Hide Cursor                 |
+-------------+-------------+-----------------------------+
| SHOW_CURSOR | "\x1b[?25h" | Show Cursor                 |
+-------------+-------------+-----------------------------+

This header also contains the following functions:

.. code-block:: cpp

    void setForegroundColor(ForegroundColor);
    void setBackgroundColor(BackgroundColor);
    void setAttribute(Attribute);
    void resetAttribute(Attribute);
    void resetAnsi();
    void setForegroundColor(const RGBColor&);
    void setBackgroundColor(const RGBColor&);
    void setForegroundColor(unsigned char, unsigned char, unsigned char);
    void setBackgroundColor(unsigned char, unsigned char, unsigned char);
    void setForegroundColor(unsigned char);
    void setBackgroundColor(unsigned char);
    void setScreenMode(ScreenMode);
    void unsetScreenMode(ScreenMode);

This header also contains the following struct used to represent a color in RGB format:

.. code-block:: cpp

    struct RGBColor {
        unsigned char red;
        unsigned char green;
        unsigned char blue;

        RGBColor();
        RGBColor(unsigned char, unsigned char, unsigned char);
    };

This header also contains the following enums based on the `ANSI escape codes <https://en.wikipedia.org/wiki/ANSI_escape_code>`_

.. code-block:: cpp

    enum class ForegroundColor : int;
    enum class BackgroundColor : int;
    enum class Attribute : int;
    enum class ScreenMode : int;

This header also contains the following struct used to represent the style of a char in the terminal:

.. code-block:: cpp

    struct ANSISettings {
        std::variant<ForegroundColor, RGBColor> foregroundColor;
        std::variant<BackgroundColor, RGBColor> backgroundColor;
        std::variant<Attribute, std::bitset<10>> attribute;
    };

``border.hpp``
================

This `header <https://github.com/FLAK-ZOSO/Sista/blob/main/include/sista/border.hpp>`_ contains the following class used to represent the border of a field.

.. code-block:: cpp

    class Border {
    protected:
        char symbol; // Symbol of the Border
        ANSISettings settings; // settings of the Border style
    public:
        Border(char, ANSISettings);
        Border(char, ANSISettings&, bool);
        virtual void print(bool apply_settings=true) const;
    };

``coordinates.hpp``
================

This `header <https://github.com/FLAK-ZOSO/Sista/blob/main/include/sista/coordinates.hpp>`_ contains the following struct used to represent the coordinates of a Pawn.

.. code-block:: cpp

    struct Coordinates { // 2D coordinates
        unsigned short y; // y coordinate
        unsigned short x; // x coordinate

        Coordinates();
        Coordinates(unsigned short, unsigned short);

        static Coordinates fromPair(const std::pair<unsigned short, unsigned short>&);
        std::pair<unsigned short, unsigned short> toPair() const;

        bool operator==(const Coordinates&) const;
        bool operator!=(const Coordinates&) const;
        bool operator<(const Coordinates&) const;
        Coordinates operator+(const Coordinates&) const;
        Coordinates operator-(const Coordinates&) const;
        Coordinates operator*(const unsigned short) const;
        Coordinates operator+=(const Coordinates&);
        Coordinates operator-=(const Coordinates&);
    };

``Coordinates`` also supports hashing through a template specialization of ``std::hash``.

``cursor.hpp``
================

This `header <https://github.com/FLAK-ZOSO/Sista/blob/main/include/sista/cursor.hpp>`_ contains the following constants:

+--------------+--------------+-----------------------------+
| Constant     | Value        | Description                 |
+==============+==============+=============================+
| CHA          | 'H'          | Cursor Horizontal Absolute  |
+--------------+--------------+-----------------------------+
| VPA          | 'd'          | Vertical Position Absolute  |
+--------------+--------------+-----------------------------+

This header also contains the following function.

.. code-block:: cpp

    void clearScreen(bool spaces = true);

This header also contains the following enums based on the `ANSI escape codes <https://en.wikipedia.org/wiki/ANSI_escape_code>`_

.. code-block:: cpp

    enum class EraseScreen : int;
    enum class EraseLine : int;
    enum class MoveCursor : char;
    enum class MoveCursorDEC : int;
    enum class MoveCursorSCO : char;

This header also contains the following struct used to represent the cursor of the terminal.

.. code-block:: cpp

    struct Cursor {
        const static unsigned short offset_y;
        const static unsigned short offset_x;

        Cursor();
        ~Cursor();

        void goTo(unsigned short, unsigned short) const;
        void goTo(Coordinates) const;

        void eraseScreen(EraseScreen) const;
        void eraseLine(EraseLine, bool move_cursor = true) const;
        void move(MoveCursor, unsigned short) const;
        void move(MoveCursorDEC) const;
        void move(MoveCursorSCO) const;
    };

The ``goTo(Coordinates)`` overload adds the ``{3, 2}`` display offsets to zero-based field coordinates. The two-integer overload uses terminal coordinates directly. The offset calculation supports the full 16-bit field coordinate range.

``field.hpp``
================

This `header <https://github.com/FLAK-ZOSO/Sista/blob/main/include/sista/field.hpp>`_ contains the following enum used to represent the movement of a pawn when it tries to move out of the field boundaries.

.. code-block:: cpp

    enum class Effect { // Effect enum - effect when a coordinate overflows
        PACMAN = 0, // Pacman effect when a coordinate overflows
        MATRIX = 1 // Classic C style matrix effect when a coordinate overflows
    };

The ``Field`` constructor takes a width and height as ``int`` values. Each dimension must be between 1 and 65536 inclusive. Positions are represented by ``Coordinates`` or, for the overloads that accept separate coordinates, ``unsigned short`` values. Relative movement with an ``Effect`` accepts ``short int`` offsets. The ``movingByCoordinates`` methods also accept ``short int`` offsets.

``Path`` stores its priority as ``int`` and its static priority counter as ``long long int``. ``SwappableField`` derives from ``Field`` and supports queuing paths and resolving conflicts before applying swaps. See the public headers for the complete declarations.

``pawn.hpp``
================

This `header <https://github.com/FLAK-ZOSO/Sista/blob/main/include/sista/pawn.hpp>`_ contains the following "abstract" class used to represent a pawn.

.. code-block:: cpp

    class Pawn {
    protected:
        char symbol;
        Coordinates coordinates;
        ANSISettings settings;

    public:
        Pawn(char, const Coordinates&, const ANSISettings&);
        virtual ~Pawn();

        virtual void print();
    };

It comes with getters and setters for its attributes.

``sista.hpp``
================

This `header <https://github.com/FLAK-ZOSO/Sista/blob/main/include/sista/sista.hpp>`_ includes all the other headers.

.. code-block:: cpp

    #include "ansi.hpp" // ForegroundColor, BackgroundColor, Attribute, ANSISettings
    #include "border.hpp" // Border
    #include "coordinates.hpp" // Coordinates, <utility>
    #include "pawn.hpp" // Pawn
    #include "field.hpp" // Field, Path, SwappableField
    #include "cursor.hpp" // Cursor, clearScreen [cross-platform since v0.6.0]