
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I funcs/headers -MMD -MP

BUILD_DIR = build

SOURCES = main.cpp \
          funcs/Robot.cpp \
          funcs/Cell.cpp \
          funcs/Map.cpp \
          funcs/Game.cpp \
          funcs/Render.cpp

OBJECTS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)
DEPENDENCIES = $(OBJECTS:.o=.d)

all: Game.exe

Game.exe: $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

$(BUILD_DIR)/%.o: %.cpp
	if not exist "$(dir $@)" mkdir "$(dir $@)"
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPENDENCIES)

clean:
	rm -rf $(BUILD_DIR) Game.exe Tests.exe

.PHONY: all clean
