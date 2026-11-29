CXX := g++
CXXFLAGS := -O3 -std=c++17 -MMD -MP

SHARED_SOURCES := \
	AbstractOvalUtils.cpp \
	exact-cover-solvers/AlgorithmDLX_V1.cpp \
	exact-cover-solvers/AlgorithmDLX_V2.cpp \
	exact-cover-solvers/IncreasingOrderDLX.cpp \
	exact-cover-solvers/IncreasingOrderShared.cpp \
	exact-cover-solvers/IncreasingOrderHybridShared.cpp \
	exact-cover-solvers/IncreasingOrderHybridDLX.cpp \
	orderly-abstract-oval-finders/OrderlyAbstractOvalFinder_V1.cpp \
	orderly-abstract-oval-finders/OrderlyAbstractOvalFinder_V2.cpp \
	BasicAbstractOvalFinder.cpp \
	orderly/MinimalImageUtils.cpp

PROGRAM_SOURCES := \
	$(SHARED_SOURCES) \
	program.cpp

TEST_SOURCES := \
	$(SHARED_SOURCES) \
	$(wildcard tests/*.cpp)

BENCHMARK_SOURCES := \
	$(SHARED_SOURCES) \
	benchmarking/minimal-image-benchmark.cpp

PROGRAM_OBJECTS := $(PROGRAM_SOURCES:.cpp=.o)
TEST_OBJECTS := $(TEST_SOURCES:.cpp=.o)
BENCHMARK_OBJECTS := $(BENCHMARK_SOURCES:.cpp=.o)

all: program tests benchmark

tests: run-tests

program: $(PROGRAM_OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

run-tests: $(TEST_OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

benchmark: $(BENCHMARK_OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f run-tests program
	find . -name '*.o' -delete
	find . -name '*.d' -delete

-include $(PROGRAM_OBJECTS:.o=.d)
-include $(TEST_OBJECTS:.o=.d)