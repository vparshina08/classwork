CXXFLAGS += -Wall -Wextra -std=c++14

run: paint
	@./paint
SRCS := $(wildcard *.cpp)
OBJS := main.o pod_point.o pod_frame.o idraw.o idraw_pt.o idraw_rectangle.o

example:
	@echo $(SRCS)
	@echo $(OBJS)
clean:
	@$(RM) -rf paint $(OBJS)

paint: $(OBJS)
	$(CXX) $^ -o $@

main.o: paint.hpp pod_point.hpp pod_frame.hpp idraw.hpp idraw_pt.hpp idraw_rectangle.hpp
pod_point.o: pod_point.hpp
pod_frame.o: pod_frame.hpp pod_point.hpp
idraw.o: idraw.hpp pod_point.hpp
idraw_pt.o: idraw_pt.hpp idraw.hpp pod_point.hpp
idraw_rectangle.o: idraw_rectangle.hpp idraw.hpp pod_point.hpp

.PHONY: run example clean
