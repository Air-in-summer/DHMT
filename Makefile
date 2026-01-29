# Compiler
CXX = g++
CXXFLAGS = -I include -I glad/include -I core -I models -I objects -I rendering -std=c++11 -Wall

# Libraries
LIBS = -L lib -lfreeglut -lglew32 -lglfw3 -lglu32 -lopengl32 -lgdi32 -mwindows

# Source files
SOURCES = main.cpp \
          models/Mesh.cpp \
          models/Primitives.cpp \
          models/Texture.cpp \
          objects/HoangThanh.cpp \
          objects/CotCo.cpp \
          objects/Tree.cpp \
          objects/Person.cpp \
          objects/Lantern.cpp \
          rendering/Shader.cpp \
          core/InputController.cpp \
          core/SceneRenderer.cpp \
          glad/src/glad.c

# Output
TARGET = HoangThanh.exe

all:
	$(CXX) $(CXXFLAGS) $(SOURCES) $(LIBS) -o $(TARGET)
	@echo "Build thanh cong! Chay ./$(TARGET)"

clean:
	powershell -Command "Remove-Item -Force -ErrorAction SilentlyContinue $(TARGET)"

run: all
	./$(TARGET)

.PHONY: all clean run
