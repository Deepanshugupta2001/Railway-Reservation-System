FIND := C:/msys64/usr/bin/find.exe
MKDIR := C:/msys64/usr/bin/mkdir

CXXFLAGS := -g -std=c++2a

.PHONY: all
all: main tests

.PHONY: main
main: bin/main.exe

.PHONY: run
run: bin/main.exe
	@bin/main.exe

.PHONY: test
test: bin/tests/$(file)_test.exe
	@bin/tests/$(file)_test.exe $(args)

INCLUDE_SOURCES := $(shell $(FIND) include -type f -name "*.cpp")
INCLUDE_OBJECTS := $(INCLUDE_SOURCES:include/%.cpp=lib/%.o)

bin/main.exe: lib/main.o $(INCLUDE_OBJECTS)
	@$(MKDIR) -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

TEST_SOURCES := $(shell $(FIND) tests -type f -name "*.cpp")
TEST_OBJECTS := $(addprefix lib/, $(TEST_SOURCES:.cpp=.o))
TEST_BINARIES := $(addprefix bin/, $(TEST_SOURCES:.cpp=.exe))

.PHONY: tests
tests: $(TEST_BINARIES)

$(TEST_BINARIES): bin/%.exe : lib/%.o $(INCLUDE_OBJECTS)
	@$(MKDIR) -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

lib/%.o: %.cpp
	@$(MKDIR) -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@ -I./include

$(INCLUDE_OBJECTS): lib/%.o: include/%.cpp include/%.hpp
	@$(MKDIR) -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@ -I./include