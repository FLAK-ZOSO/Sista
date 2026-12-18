# SPDX-FileCopyrightText: 2023-2026 FLAK-ZOSO <mattia.marchese.2006@gmail.com>
# SPDX-License-Identifier: GPL-3.0-only

IMPLEMENTATIONS = ../include/sista/ansi.cpp ../include/sista/border.cpp ../include/sista/coordinates.cpp ../include/sista/cursor.cpp ../include/sista/field.cpp ../include/sista/pawn.cpp
OBJECTS = ansi.o border.o coordinates.o cursor.o field.o pawn.o
ifeq ($(OS),Windows_NT)
	PREFIX ?= C:\Program Files\Sista
	LIBDIR ?= $(PREFIX)\lib
	INCLUDE_PATH_DIRECTIVE = -I"$(PREFIX)\include"
	LD_LIBRARY_PATH_DIRECTIVE = -L"$(LIBDIR)"
else
	PREFIX ?= /usr/local
	LIBDIR ?= $(PREFIX)/lib
	INCLUDE_PATH_DIRECTIVE = -I$(PREFIX)/include
	LD_LIBRARY_PATH_DIRECTIVE = -L$(LIBDIR)
endif
ifeq "$(shell uname -s)" "Darwin"
	DYLD_LIBRARY_PATH_DIRECTIVE = -Wl,-rpath,$(LIBDIR)
endif

all: header-test hyperlink-test hyperlink-output-test api-test-hyperlink \
	color-string colors24-bit \
	colors256 conflictTest resetAttribute \
	screen-mode swapTest verticalTest pawnsCountTest \
	attributes mostlyclean

attributes.o: attributes.cpp
	g++ -std=c++17 -Wall -g -c attributes.cpp

attributes: attributes.o $(OBJECTS)
	g++ -Wall -g -o attributes attributes.o $(OBJECTS)

cursor-boundary-test: cursor-boundary-test.cpp cursor.o coordinates.o
	g++ -std=c++17 -Wall -g -o $@ $^

movement-offset-test: movement-offset-test.cpp $(OBJECTS)
	g++ -std=c++17 -Wall -g -o $@ $^

pawnsCountTest.o: pawnsCountTest.cpp
	g++ -std=c++17 -Wall -Wno-narrowing -Wno-sign-compare -g -c pawnsCountTest.cpp

pawnsCountTest: pawnsCountTest.o $(OBJECTS)
	g++ -o pawnsCountTest pawnsCountTest.o $(OBJECTS)

header-test.o:
	g++ -std=c++17 -Wall -Wno-narrowing -Wno-sign-compare -g -c header-test.cpp

header-test: header-test.o $(OBJECTS)
	g++ -o header-test header-test.o $(OBJECTS)

hyperlink-test.o: hyperlink-test.cpp
	g++ -std=c++17 -Wall -Wno-narrowing -Wno-sign-compare -g -c hyperlink-test.cpp

hyperlink-test: hyperlink-test.o $(OBJECTS)
	g++ -o hyperlink-test hyperlink-test.o $(OBJECTS)

hyperlink-output-test.o: hyperlink-output-test.cpp
	g++ -std=c++17 -Wall -g -c hyperlink-output-test.cpp

hyperlink-output-test: hyperlink-output-test.o $(OBJECTS)
	g++ -o hyperlink-output-test hyperlink-output-test.o $(OBJECTS)

shared-test.o:
	g++ -std=c++17 -Wall -Wno-narrowing -Wno-sign-compare -g $(INCLUDE_PATH_DIRECTIVE) -c shared-test.cpp

shared-test: shared-test.o
	g++ -o shared-test shared-test.o $(LD_LIBRARY_PATH_DIRECTIVE) -lSista $(DYLD_LIBRARY_PATH_DIRECTIVE)

shared-test-static.o:
	g++ -std=c++17 -Wall -Wno-narrowing -Wno-sign-compare -g $(INCLUDE_PATH_DIRECTIVE) -c shared-test-static.cpp

shared-test-static: shared-test-static.o
	g++ -o shared-test-static shared-test-static.o $(LD_LIBRARY_PATH_DIRECTIVE) "$(LIBDIR)/libSista.a"

%.o: ../include/sista/%.cpp
	g++ -std=c++17 -Wall -g -c $< -o $@

color-string: color-string.cpp $(OBJECTS)
	g++ -std=c++17 -Wall -g -c color-string.cpp
	g++ -Wall -g -o color-string color-string.o $(OBJECTS)

colors24-bit: colors24-bit.cpp $(OBJECTS)
	g++ -std=c++17 -Wall -g -c colors24-bit.cpp
	g++ -Wall -g -o colors24-bit colors24-bit.o $(OBJECTS)

colors256: colors256.cpp $(OBJECTS)
	g++ -std=c++17 -Wall -g -c colors256.cpp
	g++ -Wall -g -o colors256 colors256.o $(OBJECTS)

conflictTest: conflictTest.cpp $(OBJECTS)
	g++ -std=c++17 -Wall -g -c conflictTest.cpp
	g++ -Wall -g -o conflictTest conflictTest.o $(OBJECTS)

resetAttribute: resetAttribute.cpp $(OBJECTS)
	g++ -std=c++17 -Wall -g -c resetAttribute.cpp
	g++ -Wall -g -o resetAttribute resetAttribute.o $(OBJECTS)

screen-mode: screen-mode.cpp $(OBJECTS)
	g++ -std=c++17 -Wall -g -c screen-mode.cpp
	g++ -Wall -g -o screen-mode screen-mode.o $(OBJECTS)

swapTest: swapTest.cpp $(OBJECTS)
	g++ -std=c++17 -Wall -g -c swapTest.cpp
	g++ -Wall -g -o swapTest swapTest.o $(OBJECTS)

verticalTest: verticalTest.cpp $(OBJECTS)
	g++ -std=c++17 -Wall -g -c verticalTest.cpp
	g++ -Wall -g -o verticalTest verticalTest.o $(OBJECTS)

api-test.o: api-test.cpp
	g++ -std=c++17 -Wall -g -c api-test.cpp $(INCLUDE_PATH_DIRECTIVE)

api-test: api-test.o
	g++ -Wall -g -o api-test api-test.o -lSista_api -lSista $(LD_LIBRARY_PATH_DIRECTIVE) $(DYLD_LIBRARY_PATH_DIRECTIVE)

api-test-border.o: api-test-border.cpp
	g++ -std=c++17 -Wall -g -c api-test-border.cpp $(INCLUDE_PATH_DIRECTIVE)

api-test-border: api-test-border.o
	g++ -Wall -g -o api-test-border api-test-border.o -lSista_api -lSista $(LD_LIBRARY_PATH_DIRECTIVE) $(DYLD_LIBRARY_PATH_DIRECTIVE)

api-test-multiple-styles.o: api-test-multiple-styles.c
	gcc -std=c89 -Wall -g -c api-test-multiple-styles.c $(INCLUDE_PATH_DIRECTIVE)

api-test-multiple-styles: api-test-multiple-styles.o
	g++ -Wall -g -o api-test-multiple-styles api-test-multiple-styles.o -lSista_api -lSista $(LD_LIBRARY_PATH_DIRECTIVE) $(DYLD_LIBRARY_PATH_DIRECTIVE)

api-test-swap.o: api-test-swap.cpp
	g++ -std=c++17 -Wall -g -c api-test-swap.cpp $(INCLUDE_PATH_DIRECTIVE)

api-test-swap: api-test-swap.o
	g++ -Wall -g -o api-test-swap api-test-swap.o -lSista_api -lSista $(LD_LIBRARY_PATH_DIRECTIVE) $(DYLD_LIBRARY_PATH_DIRECTIVE)

api-test-cursor.o: api-test-cursor.c
	g++ -std=c++17 -Wall -g -c api-test-cursor.c $(INCLUDE_PATH_DIRECTIVE)

api-test-cursor: api-test-cursor.o
	g++ -Wall -g -o api-test-cursor api-test-cursor.o -lSista_api -lSista $(LD_LIBRARY_PATH_DIRECTIVE) $(DYLD_LIBRARY_PATH_DIRECTIVE)

api-test-errors.o: api-test-errors.c
	gcc -std=c89 -Wall -g -c api-test-errors.c $(INCLUDE_PATH_DIRECTIVE)

api-test-errors: api-test-errors.o
	g++ -Wall -g -o api-test-errors api-test-errors.o -lSista_api -lSista $(LD_LIBRARY_PATH_DIRECTIVE) $(DYLD_LIBRARY_PATH_DIRECTIVE)

api-test-hyperlink.o: api-test-hyperlink.c
	gcc -std=c89 -Wall -g -I../include -c api-test-hyperlink.c

api.o: ../include/sista/api.cpp ../include/sista/api.h
	g++ -std=c++17 -Wall -g -I../include -c ../include/sista/api.cpp -o api.o

api-test-hyperlink: api-test-hyperlink.o api.o $(OBJECTS)
	g++ -Wall -g -o api-test-hyperlink api-test-hyperlink.o api.o $(OBJECTS)

mostlyclean:
	rm -f *.o

clean_objects: mostlyclean

clean: mostlyclean
	rm -f hyperlink-test hyperlink-output-test api-test-hyperlink
	rm -f colors24-bit colors256 conflictTest resetAttribute screen-mode swapTest verticalTest pawnsCountTest
	rm -f header-test shared-test shared-test-static movement-offset-test cursor-boundary-test
	rm -f api-test api-test-border api-test-multiple-styles api-test-swap api-test-cursor api-test-errors attributes

distclean: clean

maintainer-clean:
	@echo 'This command is intended for maintainers to use; it'
	@echo 'deletes files that may need special tools to rebuild.'
	$(MAKE) distclean

.PHONY: all mostlyclean clean_objects clean distclean maintainer-clean
