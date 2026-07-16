# Makefile for json2xml
# IMPORTANT: The indented lines below use TAB characters, not spaces.
#            If you get a "missing separator" error, check your editor settings.

CXX      = g++
CXXFLAGS = -Wall -std=c++17

.PHONY: all clean test

all: json2xml

# Step 1: Bison reads parser.y and produces parser.tab.c + parser.tab.h
#         We rename .c to .cpp so g++ compiles it as C++
parser.tab.cpp parser.tab.h: parser.y
	bison -d parser.y
	mv parser.tab.c parser.tab.cpp

# Step 2: Flex reads scanner.l and produces lex.yy.c
#         We rename it to .cpp as well
lex.yy.cpp: scanner.l parser.tab.h
	flex scanner.l
	mv lex.yy.c lex.yy.cpp

# Step 3: Compile all generated + hand-written files into one executable
json2xml: parser.tab.cpp lex.yy.cpp xml_gen.cpp ast.h xml_gen.h
	$(CXX) $(CXXFLAGS) -o json2xml parser.tab.cpp lex.yy.cpp xml_gen.cpp

# Run all test files and compare output to expected XML
test: json2xml
	@echo "Running tests..."
	@pass=0; fail=0; \
	for f in tests/*.json; do \
		base=$$(basename $$f .json); \
		expected="tests/$${base}_expected.xml"; \
		if [ ! -f "$$expected" ]; then continue; fi; \
		actual=$$(./json2xml < $$f 2>&1); \
		exp_content=$$(cat $$expected); \
		if [ "$$actual" = "$$exp_content" ]; then \
			echo "  PASS: $$f"; pass=$$((pass+1)); \
		else \
			echo "  FAIL: $$f"; \
			echo "    Expected: $$exp_content"; \
			echo "    Got:      $$actual"; \
			fail=$$((fail+1)); \
		fi; \
	done; \
	echo "Results: $$pass passed, $$fail failed"

# Remove all generated files
clean:
	rm -f json2xml parser.tab.cpp parser.tab.h lex.yy.cpp
